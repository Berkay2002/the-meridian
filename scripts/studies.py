import argparse, shutil, time
from film import OUT, COUNT, RENDER, GRADE, record, source_hash, same_job, require_build
from sections import GIB, digest, missing_timings, grade_still, render_timed, require_room, reuse_frame, valid_section

SLOTS=8

def study_space(width,count):
    pixels=width*(width*9//16)
    return 2*GIB+pixels*(min(count,SLOTS)*8+count*4)

def png_only(folder,width,frames,samples):
    log=folder/"render.log"
    spool=folder/"scratch"
    if spool.is_symlink() or spool.is_junction():raise ValueError(f"Unexpected scratch path at {spool}")
    spool.mkdir(exist_ok=True)
    untimed=set(missing_timings(log,frames))
    pending=[]
    for n in frames:
        dest=folder/f"{n:05d}.png"
        proof=dest.with_suffix(".json")
        if dest.is_symlink() or proof.is_symlink():raise ValueError(f"Linked study at {dest}")
        if n in untimed or not valid_section(dest,proof,n,n):
            pending.append(n)
        else:
            reuse_frame(spool,n,None)
    for start in range(0,len(pending),SLOTS):
        batch=pending[start:start+SLOTS]
        require_room(folder,study_space(width,len(pending)-start))
        render_timed(spool,width,batch,samples,log,scratch=True)
        for i,n in enumerate(batch,start):
            dest=folder/f"{n:05d}.png"
            proof=dest.with_suffix(".json")
            if dest.exists():
                dest.rename(dest.with_suffix(f".unverified-{time.time_ns()}.png"))
            grade_still(spool,width,n,dest)
            record(proof,dict(first=n,last=n,sha256=digest(dest)))
            if not valid_section(dest,proof,n,n):raise ValueError(f"Failed to verify {dest}")
            reuse_frame(spool,n,pending[i+SLOTS] if i+SLOTS<len(pending) else None)

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("name")
    parser.add_argument("frames",nargs="+",type=int)
    parser.add_argument("--width",type=int,default=1280)
    parser.add_argument("--samples",type=int,default=12)
    parser.add_argument("--png-only",action="store_true",help="Verify PNGs and reuse temporary EXRs in groups of eight")
    args=parser.parse_args()
    w=args.width
    if not args.name.replace("-","").isalnum() or w not in (960,1280,1920,3840):
        raise ValueError("Check study name and width")
    if args.samples<1 or min(args.frames)<0 or max(args.frames)>=COUNT:
        raise ValueError("Invalid samples or frame numbers")
    require_build(RENDER,GRADE,"build/light.ptx")
    folder=OUT/"studies"/args.name
    if folder.is_symlink() or folder.is_junction():raise ValueError(f"Unexpected study path at {folder}")
    folder.mkdir(exist_ok=True,parents=True)
    key=folder/"spec.json"
    spec=dict(src=source_hash(),samples=args.samples,width=w,count=COUNT)
    if args.png_only:spec["png_only"]=True
    if key.exists():
        if not same_job(key,spec):raise ValueError("Choose a new study name")
    elif any(folder.iterdir()):raise ValueError("Use an empty folder")
    else:record(key,spec)
    frames=sorted(set(args.frames))
    if args.png_only:
        png_only(folder,w,frames,args.samples)
        return
    for start in range(0,len(frames),96):
        batch=frames[start:start+96]
        if shutil.disk_usage(folder).free<8*GIB+len(batch)*w*(w*9//16)*6:
            raise OSError("Low disk space")
        render_timed(folder,w,batch,args.samples,folder/"render.log")
    for frame in frames:
        grade_still(folder,w,frame,folder/f"{frame:05d}.png")
if __name__=="__main__":main()
