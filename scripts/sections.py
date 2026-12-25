import argparse, json, os, re, shutil, subprocess as sp, time, hashlib
from pathlib import Path
import numpy as np
from film import OUT, COUNT, RENDER, GRADE, PRODUCTION, STILL_LIMIT, SECTION_LIMIT, graded, run, record, source_hash, same_job, read_job, require_build, require_depths, mix, verify
from delivery import GALLERY, capture_path, captured, verify_still

BLOCK=96
def publish(tmp,dest):
    with tmp.open("r+b") as f:
        os.fsync(f.fileno())
    tmp.replace(dest)

def valid_section(dest,proof,first=None,last=None):
    if not dest.is_file() or not proof.is_file():return False
    try:
        saved=json.loads(proof.read_bytes())
    except (ValueError,UnicodeError):
        return False
    if not isinstance(saved,dict):return False
    if first is not None and (saved.get("first"),saved.get("last"))!=(first,last):return False
    return digest(dest)==saved.get("sha256")

GIB=1024**3
HD_SECTION_LIMIT=48*1024**2
PICTURE_RESERVE={3840:20*GIB,1920:7*GIB//2}

def render_reserve(width,sections,compact_hd=False):
    total=COUNT//BLOCK
    if width not in PICTURE_RESERVE or len(sections)>total or any(size<=0 for size in sections):
        raise ValueError("Invalid completed section sizes")
    published=sum(sections)
    pending=total-len(sections)
    remaining=(PICTURE_RESERVE[width]*pending+total-1)//total
    if compact_hd:
        if width!=1920 or max(sections,default=0)>HD_SECTION_LIMIT:raise ValueError("Invalid compact screening")
        remaining=HD_SECTION_LIMIT*pending
    elif width==1920:
        remaining=max(remaining,max(sections,default=0)*pending)
    scratch=BLOCK*width*(width*9//16)*8+GIB if pending else 0
    return max(remaining+scratch,published+2*remaining+2*GIB)

def require_room(path,needed):
    free=shutil.disk_usage(path).free
    if free<needed:
        raise OSError(f"{path} has {free/GIB:.2f} GiB free, {needed/GIB:.2f} GiB needed for remaining picture and assembly")

def verified_sizes(folder):
    sizes={}
    for first in range(0,COUNT,BLOCK):
        part=folder/f"clip-{first:05d}.mov"
        if part.is_symlink() or part.with_suffix(".json").is_symlink():raise ValueError(f"Linked section at {part}")
        if valid_section(part,part.with_suffix(".json"),first,first+BLOCK-1):
            size=part.stat().st_size
            if size:sizes[first]=size
    return sizes

def frame_timings(log,allow_empty=False):
    data=log.read_bytes().replace(b"\x00",b"\n")
    rows=re.findall(rb"^frame (\d+) gpu\+queue (\d+\.\d+)s usedMiB (\d+)\r?\n",data,re.M)
    if not rows and not allow_empty:raise ValueError("Missing frame timing data")
    frames={}
    for n,t,m in rows:
        index=int(n)
        peak=max(int(m),frames.get(index,(0,0))[1])
        frames[index]=(float(t) if int(m)>0 else 0.,peak)
    return frames

def missing_timings(log,frames):
    data=frame_timings(log,allow_empty=True) if log.is_file() else {}
    return [n for n in frames if n not in data or not all(v>0 and np.isfinite(v) for v in data[n])]

def reuse_frame(spool,n,next_frame):
    frame=spool/f"{n:05d}.exr"
    if frame.is_symlink():raise ValueError(f"Linked scratch frame {frame}")
    if not frame.is_file():return
    if frame.stat().st_nlink!=1:raise ValueError(f"Shared scratch frame {frame}")
    if next_frame is not None:
        slot=spool/f"{next_frame:05d}.exr.part"
        if slot.is_symlink():raise ValueError(f"Linked scratch slot {slot}")
        if not slot.exists() and not slot.with_suffix("").exists():
            frame.rename(slot)
            return
    frame.unlink()

def roll_scratch(spool,first,completed):
    if first not in completed or first%BLOCK or first<0 or first>=COUNT:
        raise ValueError("Section is not verified")
    next_first=first+BLOCK
    reuse=next_first<COUNT and next_first not in completed
    for n in range(first,next_first):
        reuse_frame(spool,n,n+BLOCK if reuse else None)

def render_timed(spool,width,frames,samples,log,progress=False,scratch=False):
    frames=list(frames)
    if not frames:return
    if frames!=sorted(set(frames)) or frames[0]<0 or frames[-1]>=COUNT:raise ValueError("Invalid frame list")
    for n in missing_timings(log,frames):
        item=spool/f"{n:05d}.exr"
        if item.is_symlink():raise ValueError(f"Unexpected link at {item}")
        if item.is_file():
            backup=item.with_suffix(f".exr.unmeasured-{time.time_ns()}")
            item.rename(backup)
            print(f"Remeasuring {n}. Preserved original at {backup}",flush=True)
    args=[RENDER,str(spool),str(width),str(frames[0]),str(frames[-1]),"1",str(samples)]
    if scratch:args.append("--scratch")
    if frames[-1]-frames[0]+1!=len(frames):args+=["--frames",*map(str,frames)]
    with log.open("a") as out:
        out.write(" start render\n")
        out.flush()
        with sp.Popen(args,stdout=sp.PIPE,text=True) as proc:
            for line in proc.stdout:
                out.write(line)
                out.flush()
                if line.startswith("frame "):
                    os.fsync(out.fileno())
                    if progress and int(line.split()[1])%BLOCK==0:print(line,end="",flush=True)
            if proc.wait():raise RuntimeError(f"Render failed, see {log}")
        os.fsync(out.fileno())
    missing=missing_timings(log,frames)
    if missing:raise ValueError(f"Missing timing samples for frames {missing[:8]}. Preserved EXRs for resume.")

def measurements(log):
    rows=frame_timings(log)
    times=np.array([t for t,_ in rows.values()])
    return dict(frame_count=COUNT,timed_frames=len(times),mean_seconds=times.mean(),
           p95_seconds=np.percentile(times,95),max_seconds=times.max(),device_peak_mib=max(m for _,m in rows.values()))

def measured_review(folder):
    spec=read_job(folder)
    if (spec["width"],spec["rate"])!=(1920,24):
        raise ValueError("Expected complete 1080p24 screening")
    log=folder/"render.log"
    records=frame_timings(log)
    if set(records)!=set(range(COUNT)) or any(t<=0 or m<=0 for t,m in records.values()):
        raise ValueError("Missing or invalid frame measurements")
    result=measurements(log)
    saved=json.loads((folder/"timing.json").read_bytes())
    if any(saved.get(key)!=value for key,value in result.items()):
        raise ValueError("Timing record does not match the frame log")
    return result

def digest(path):
    with path.open("rb") as f:return hashlib.file_digest(f,"sha256").hexdigest()
def check_section(path,width,frames):
    v=json.loads(run("ffprobe","-v","error","-select_streams","v:0","-show_streams","-of","json",path,
                     capture_output=True,text=True).stdout)["streams"][0]
    if (v["width"],v["height"],v["r_frame_rate"],int(v["nb_frames"]))!=(width,width*9//16,"24/1",frames):
        raise ValueError(f"Bad section format or duration {path}")
    run("ffmpeg","-v","error","-xerror","-i",path,"-f","null","-")
def encode_frames(folder,width,first,last,tmp,limited=False):
    enc=(["-c:v","prores_ks","-profile:v","3","-pix_fmt","yuv422p10le"] if width==3840
        else ["-c:v","libx264","-preset","fast","-crf","15","-pix_fmt","yuv420p"])
    if limited:enc+=["-maxrate","76M","-bufsize","78M"]
    with graded(folder,width,first,last) as pictures:
        run("ffmpeg","-y","-v","error","-f","rawvideo","-pix_fmt","rgb48le","-s",f"{width}x{width*9//16}",
            "-framerate","24","-i","pipe:0","-vf","scale=out_color_matrix=bt709:out_range=tv",
            "-colorspace","bt709","-color_primaries","bt709","-color_trc","bt709",*enc,
            "-video_track_timescale","24000","-an",tmp,stdin=pictures,timeout=SECTION_LIMIT)

def grade_still(spool,width,frame,dest,pixels="rgb24"):
    tmp=dest.with_suffix(".part.png")
    if tmp.is_symlink() or (tmp.exists() and (not tmp.is_file() or tmp.stat().st_nlink!=1)):
        raise ValueError(f"Unexpected staging path at {tmp}")
    with graded(spool,width,frame,frame) as pictures:
        run("ffmpeg","-v","error","-y","-f","rawvideo","-pix_fmt","rgb48le","-s",f"{width}x{width*9//16}",
            "-i","pipe:0","-frames:v","1","-pix_fmt",pixels,tmp,stdin=pictures,timeout=STILL_LIMIT)
    verify_still(tmp,width,pixels)
    publish(tmp,dest)
    print(dest,flush=True)

def capture_stills(path,spec,first,resumed=False):
    frames=[k for k in spec.get("stills",[]) if first<=k<first+BLOCK]
    if not frames:return
    spool=path/"scratch"
    pending=[]
    for frame in frames:
        dest=capture_path(path,frame)
        if not captured(dest,spec,frame):
            pending.append(frame)
    if not pending:return
    width=spec["width"]
    directory=path/"stills"
    directory.mkdir(exist_ok=True)
    check=[]
    for k in pending:
        source=spool/f"{k:05d}.exr"
        if source.is_symlink() or (source.exists() and (not source.is_file() or source.stat().st_nlink!=1)):
            raise ValueError(f"Unexpected scratch still at {source}")
        if resumed or not source.is_file():check.append(k)
    require_room(path,GIB+(len(pending)*7+len(check)*8)*width*(width*9//16))
    if check:render_timed(spool,width,check,spec["samples"],path/"render.log",scratch=True)
    for k in pending:
        dest=capture_path(path,k)
        if dest.exists():
            dest.rename(dest.with_suffix(f".unverified-{time.time_ns()}.png"))
        grade_still(spool,width,k,dest,"rgb48be")
        record(dest.with_suffix(".json"),dict(frame=k,src=spec["src"],width=width,samples=spec["samples"],sha256=digest(dest)))
        if not captured(dest,spec,k):raise ValueError(f"Failed to verify {dest}")

def grade_frames(folder,width,first,last,dest,compact_hd=False):
    if compact_hd and (width!=1920 or last-first+1!=BLOCK):raise ValueError("Compact mode needs full HD sections")
    tmp=dest.with_suffix(".part.mov")
    encode_frames(folder,width,first,last,tmp)
    if compact_hd and tmp.stat().st_size>HD_SECTION_LIMIT:
        print(f"Limiting section {first} to fit the preview budget",flush=True)
        encode_frames(folder,width,first,last,tmp,limited=True)
        if tmp.stat().st_size>HD_SECTION_LIMIT:raise ValueError(f"Section {first} exceeds HD budget")
    check_section(tmp,width,last-first+1)
    publish(tmp,dest)
def assemble(path,target,names,width):
    listing=path/"clips.txt"
    listing.write_text("".join(f"file '{n.name}'\n" for n in names),encoding="ascii")
    tmp=target.with_suffix(".part"+target.suffix)
    enc=["-c:a","pcm_s24le"] if width==3840 else ["-c:a","aac","-b:a","320k"]
    run("ffmpeg","-v","error","-y","-f","concat","-safe","1","-i",listing,"-i",path/"mix.wav","-map","0:v:0",
        "-map","1:a:0","-c:v","copy",*enc,"-movflags","+faststart",tmp)
    verify(tmp)
    publish(tmp,target)
    tmp.with_suffix(".verified.json").replace(target.with_suffix(".verified.json"))
def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("name")
    parser.add_argument("--width",type=int,choices=[1920,3840],default=1920)
    parser.add_argument("--samples",type=int,default=16)
    parser.add_argument("--blocks",type=int,default=COUNT//BLOCK)
    parser.add_argument("--remix",action="store_true")
    parser.add_argument("--compact-hd",action="store_true")
    parser.add_argument("--stills",action="store_true",help="Save 16-bit RGB gallery frames before video compression")
    args=parser.parse_args()
    w=args.width
    if args.compact_hd and w!=1920:raise ValueError("Compact mode is only for HD")
    if not 1<=args.blocks<=COUNT//BLOCK or args.samples<1:raise ValueError("Invalid request")
    if not args.name.replace("-","").isalnum():raise ValueError("Use a simple job name")
    path=OUT/args.name
    path.mkdir(exist_ok=True,parents=True)
    spec=dict(src=source_hash(),samples=args.samples,width=w,count=COUNT,rate=24,block=BLOCK)
    if args.stills:spec["stills"]=[frame for _,frame in GALLERY]
    if args.compact_hd:spec["max_section_bytes"]=HD_SECTION_LIMIT
    key=path/"spec.json"
    if key.exists() and not same_job(key,spec):raise ValueError("Different job in this folder")
    if not key.exists() and any(path.iterdir()):raise ValueError("Choose an empty job directory")
    if not key.exists():record(key,spec)
    if args.name==PRODUCTION:
        require_depths()
        review=measured_review(OUT/"review-3")
        print("Review 3",review,flush=True)
    require_build(RENDER,GRADE,"build/light.ptx")
    spool=path/"scratch"
    spool.mkdir(exist_ok=True)
    if spool.resolve().parent!=path.resolve() or path.resolve().parent!=OUT.resolve():raise ValueError("Invalid job path")
    clips=[]
    completed=verified_sizes(path)
    for first in range(0,BLOCK*args.blocks,BLOCK):
        last=first+BLOCK-1
        dest=path/f"clip-{first:05d}.mov"
        proof=dest.with_suffix(".json")
        clips.append(dest)
        resumed=first in completed
        if not resumed:
            if args.remix:raise ValueError(f"Missing or damaged {dest}")
            require_room(path,render_reserve(w,completed.values(),args.compact_hd))
            start=time.monotonic()
            render_timed(spool,w,range(first,last+1),args.samples,path/"render.log",scratch=True)
            wall=time.monotonic()-start
            grade_start=time.monotonic()
            grade_frames(spool,w,first,last,dest,args.compact_hd)
            record(proof,dict(first=first,last=last,sha256=digest(dest),render_wall=wall,
                              grade_wall=time.monotonic()-grade_start))
            completed[first]=dest.stat().st_size
            print(f"Verified frames {first} through {last}",flush=True)
        elif not args.remix:
            missing=missing_timings(path/"render.log",range(first,last+1))
            if missing:
                require_room(path,len(missing)*w*(w*9//16)*8+GIB)
                render_timed(spool,w,missing,args.samples,path/"render.log",scratch=True)
        if not args.remix:
            capture_stills(path,spec,first,resumed)
            roll_scratch(spool,first,completed)
    if args.blocks*BLOCK<COUNT:return
    record(path/"timing.json",measurements(path/"render.log"))
    final=verified_sizes(path)
    if final!=completed or len(final)!=COUNT//BLOCK:raise ValueError("Sections changed during render")
    require_room(path,render_reserve(w,final.values(),args.compact_hd))
    mix(path)
    target=OUT/(args.name+(".mov" if w==3840 else ".mp4"))
    assemble(path,target,clips,w)
    print(target.resolve())
if __name__=="__main__":
    main()
