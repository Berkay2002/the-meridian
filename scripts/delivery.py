from pathlib import Path
import argparse, hashlib, json, shutil, zipfile
import numpy as np
from film import OUT, COUNT, RATE, FPS, read_job, readwav, verify, loudness, run

def checksum(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f,"sha256").hexdigest()

def verify_still(path,width=3840,pixels="rgb48be"):
    p=run("ffprobe","-v","error","-select_streams","v:0","-show_entries",
          "stream=codec_name,width,height,pix_fmt","-of","json",path,capture_output=True,text=True)
    streams=json.loads(p.stdout).get("streams",[])
    info=streams[0] if streams else {}
    if tuple(info.get(k) for k in ("codec_name","width","height","pix_fmt"))!=("png",width,width*9//16,pixels):
        raise ValueError(f"Expected a {width} by {width*9//16} {pixels} PNG at {path}")
    run("ffmpeg","-v","error","-xerror","-i",path,"-f","null","-")

GALLERY=(
    ("First-light",0),("Orbit",156),("Districts",612),("Diving",731),("Airship",895),
    ("Cloudbreak",926),("Gallery",1127),("Courier",1436),("Keel",1564),("Freight",1974),
    ("Patrol",2084),("Porter",2112),("Market",2150),("Underworld",2510),
    ("Flooded-street",2744),("Opening",2870),("Meridian",3312),("Nightfall",3960)
)

def capture_path(folder,frame):
    directory=folder/"stills"
    if directory.is_symlink() or directory.is_junction():
        raise ValueError(f"Unexpected stills folder at {directory}")
    dest=directory/f"{frame:05d}.png"
    for p in (dest,dest.with_suffix(".json"),dest.with_suffix(".tmp")):
        if p.is_symlink() or (p.exists() and (not p.is_file() or p.stat().st_nlink!=1)):
            raise ValueError(f"Unexpected still path at {p}")
    return dest

def captured(path,spec,frame):
    proof=path.with_suffix(".json")
    if not proof.is_file() or not path.is_file():
        return False
    try:
        info=json.loads(proof.read_bytes())
    except ValueError:
        return False
    return info==dict(frame=frame,src=spec["src"],width=spec["width"],samples=spec["samples"],sha256=checksum(path))

def deliver_still(folder,spec,film,frame,target):
    tmp=target.with_suffix(".part.png")
    if tmp.is_symlink() or (tmp.exists() and (not tmp.is_file() or tmp.stat().st_nlink!=1)):
        raise ValueError(f"Unexpected still staging file at {tmp}")
    if frame in spec.get("stills",[]):
        source=capture_path(folder,frame)
        if not captured(source,spec,frame):
            raise ValueError(f"Resume the section render to recover {source}")
        shutil.copyfile(source,tmp)
        if not captured(source,spec,frame) or checksum(source)!=checksum(tmp):
            raise ValueError(f"Still changed during copy at {target}")
    else:
        run("ffmpeg","-y","-v","error","-ss",str(frame/FPS),"-i",film,"-frames:v","1","-pix_fmt","rgb48be",tmp)
    verify_still(tmp)
    tmp.replace(target)

def verify_archive(path,members):
    with zipfile.ZipFile(path) as archive:
        missing=set(members)-set(archive.namelist())
        if missing or archive.testzip() is not None:
            raise ValueError(f"Check contents of {path}, missing {missing}")
def audit_audio(folder):
    music,effects,mix=(readwav(folder/(label+".wav")) for label in ["music","effects","mix"])
    error=float(np.max(abs(music+effects-mix)))
    if error>1e-5 or np.max(abs(mix))>.99:raise ValueError("Check summation and sample peaks")
    levels=np.sqrt(np.mean(mix.reshape(-1,RATE*2,2)**2,axis=1))
    if np.min(levels)<.00001:raise ValueError("Unexpected silence")
    return dict(max_sum_error=error,quietest_two_seconds_db=float(20*np.log10(np.min(levels))),mix=loudness(folder/"mix.wav"))
def check_sync(path,source):
    from scipy.signal import correlate
    expected=readwav(source)
    samples=run("ffmpeg","-v","error","-xerror","-i",path,"-map","0:a:0",
                "-f","f32le","-",capture_output=True).stdout
    actual=np.frombuffer(samples,dtype="<f4").reshape(-1,2)
    padding=len(actual)-len(expected)
    if not 0<=padding<RATE//FPS or not np.isfinite(actual).all():
        raise ValueError(f"Bad decoded audio length or values in {path}")
    lags=[]
    scores=[]
    for offset in range(0,len(expected),4*RATE):
        for ch in range(2):
            x=expected[offset:offset+4*RATE,ch].astype(np.float64)
            y=actual[offset:offset+len(x),ch].astype(np.float64)
            corr=correlate(y,x,method="fft")
            peak=int(np.argmax(corr))
            lag=peak-len(x)+1
            score=float(corr[peak]/max(1e-20,np.sqrt(np.sum(x*x)*np.sum(y*y))))
            if abs(lag)>1 or score<.98:
                raise ValueError(f"Audio mismatch at {offset/RATE:g}s channel {ch}, lag {lag}, correlation {score}")
            lags.append(abs(lag))
            scores.append(score)
    return dict(max_abs_lag_samples=max(lags),min_correlation=min(scores),
                windows_per_channel=len(lags)//2,tail_padding_samples=padding)

def local_jumps(changes):
    padded=np.pad(changes.astype(float),12,mode="reflect")
    windows=np.lib.stride_tricks.sliding_window_view(padded,25)
    baseline=np.median(np.delete(windows,12,axis=1),axis=1)
    ratio=changes/np.maximum(baseline,1.)
    return [dict(frame=int(i)+1,ratio=round(float(ratio[i]),3))
            for i in np.flatnonzero(ratio>2.2)]

def audit_movie(path,source=None):
    verify(path)
    metadata=json.loads(path.with_suffix(".verified.json").read_text())
    video=metadata["streams"][0]
    packets=json.loads(run("ffprobe","-v","error","-select_streams","v:0","-show_entries",
                           "packet=pts_time","-of","json",path,capture_output=True,text=True).stdout)
    times=np.sort([float(p["pts_time"]) for p in packets["packets"]])
    if len(times)!=COUNT or np.max(np.abs(times-np.arange(COUNT)/FPS))>1.e-5:
        raise ValueError("Non-contiguous picture timestamps")
    if abs(float(metadata["streams"][1]["start_time"]))>1/RATE:
        raise ValueError("Audio does not start with the picture")
    sound=check_sync(path,source) if source is not None else None
    raw=run("ffmpeg","-v","error","-i",path,"-map","0:v","-vf","scale=160:90,format=gray",
            "-f","rawvideo","-",capture_output=True).stdout
    cells=np.frombuffer(raw,dtype=np.uint8).reshape(COUNT,90,160)
    frame_levels=np.mean(cells,axis=(1,2))
    changes=np.mean(np.abs(np.diff(cells.astype(np.int16),axis=0)),axis=(1,2))
    if np.any(frame_levels<.3) or np.any(frame_levels>254.9):raise ValueError("Blank picture")
    return dict(width=video["width"],height=video["height"],codec=video["codec_name"],
       audio=loudness(path),sync=sound,darkest_frame=int(frame_levels.argmin()),brightest_frame=int(frame_levels.argmax()),
       largest_deltas=[int(i)+1 for i in np.argsort(changes)[-12:]],
       motion_outliers=local_jumps(changes),
       suspect_frozen=[int(i)+1 for i in np.flatnonzero(changes==0)][:32])
def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--master",default="master")
    parser.add_argument("--audit",type=Path)
    args=parser.parse_args()
    if args.audit:
        reference=args.audit.with_suffix("")/"mix.wav"
        data=audit_movie(args.audit,reference if reference.is_file() else None)
        print(json.dumps(data,indent=2))
        args.audit.with_suffix(".audit.json").write_text(json.dumps(data,indent=2))
        return
    folder=OUT/args.master
    spec=read_job(folder)
    if (notes:=json.loads((folder/"audio.json").read_bytes()).get("placeholders","unknown"))!=[]:
        raise ValueError(f"The sound of {folder} holds placeholders: {notes}. Mix the finished underworld stems first")
    film=OUT/(args.master+".mov")
    result=dict(stems=audit_audio(folder),master=audit_movie(film,folder/"mix.wav"))
    if result["master"]["width"]!=3840:raise ValueError("Native UHD master required")
    hd=OUT/"The-Meridian-1080p.mp4"
    tmp=hd.with_suffix(".part.mp4")
    run("ffmpeg","-v","error","-y","-i",film,"-vf","scale=1920:1080:flags=lanczos",
        "-c:v","libx264","-preset","slow","-crf","15","-pix_fmt","yuv420p","-color_primaries","bt709",
        "-color_trc","bt709","-colorspace","bt709","-c:a","aac","-b:a","320k","-movflags","+faststart",tmp)
    result["viewing_copy"]=audit_movie(tmp,folder/"mix.wav")
    tmp.replace(hd)
    tmp.with_suffix(".verified.json").replace(hd.with_suffix(".verified.json"))
    stills=OUT/"stills"
    stills.mkdir(exist_ok=True)
    files=[film,hd]
    for label,frame in GALLERY:
        path=stills/f"{frame:04d}-{label}.png"
        deliver_still(folder,spec,film,frame,path)
        files.append(path)
    for name in ["music","effects","mix"]:
        target=OUT/("The-Meridian-"+name+".wav")
        shutil.copyfile(folder/(name+".wav"),target)
        if checksum(target)!=checksum(folder/(name+".wav")):
            raise ValueError(f"Track changed during copy: {target}")
        files.append(target)
    source=OUT/"The-Meridian-source.zip"
    run("git","archive","--format=zip","--prefix=meridian/","-o",source,"HEAD")
    verify_archive(source,["meridian/"+x for x in ("README.md","docs/dependencies.md","src/light.cu",
        "src/main.cpp","src/air.cpp","src/air.h","src/skyfield.cuh","scripts/atmosphere.py",
        "camera/path.h","camera/film.h","camera/depths.h","score/meridian.py","scripts/effects.py","scripts/sections.py",
        "src/paving.h","scripts/soundstage.py","assets/field/arcade.flac","assets/field/concourse.flac",
        "scripts/orbital_sound.py","assets/field/ship-steel.flac","assets/field/patrol.flac",
          "docs/building.md","LICENSE","src/depths.cuh","src/depths_street.h","src/cavern.cuh","src/cavern.h",
        "score/depths.py","scripts/depths_audio.py","scripts/underworld_audio.py","src/shaft.h","src/barrow.h","src/officer.h","src/underworld.cuh")])
    files.append(source)
    instruments=OUT/"VSCO-2-CE-Meridian.zip"
    if not instruments.exists() or not instruments.with_suffix(".sha256").exists():
        import sys
        run(sys.executable,"scripts/archive-samples.py")
    verify_archive(instruments,["VSCO-2-CE/LICENSE","REVISION.txt"])
    if checksum(instruments)!=instruments.with_suffix(".sha256").read_text().split()[0]:
        raise ValueError("Check orchestra archive checksum")
    files.extend([instruments,instruments.with_suffix(".sha256")])
    for label in ("spec","timing","audio"):
        result[label]=json.loads((folder/(label+".json")).read_bytes())
    result["revision"]=run("git","rev-parse","HEAD",capture_output=True,text=True).stdout.strip()
    result["sha256"]={str(p.relative_to(OUT)):checksum(p) for p in files}
    (OUT/"delivery.json").write_text(json.dumps(result,indent=2))
    print("Delivery checks complete")
if __name__=="__main__":
    main()
