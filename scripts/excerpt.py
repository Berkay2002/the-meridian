import argparse, json, shutil
from film import OUT, COUNT, RENDER, GRADE, RATE, FPS, run, record, source_hash, same_job, require_build, mix
from sections import grade_frames, check_section, publish, digest, render_timed

def main():
    p=argparse.ArgumentParser()
    p.add_argument("name")
    p.add_argument("first",type=int)
    p.add_argument("last",type=int)
    p.add_argument("--samples",type=int,default=12)
    p.add_argument("--remix",action="store_true")
    a=p.parse_args()
    if not a.name.replace("-","").isalnum() or not 0<=a.first<=a.last<COUNT or a.samples<1:
        raise ValueError("Check job name and frame range")
    folder=OUT/a.name
    folder.mkdir(exist_ok=True)
    if folder.resolve().parent!=OUT.resolve():raise ValueError("Invalid job folder")
    key=folder/"spec.json"
    spec=dict(src=source_hash(),first=a.first,last=a.last,width=1920,samples=a.samples,count=COUNT)
    if key.exists():
        if not same_job(key,spec):raise ValueError("Choose a new job name")
    elif any(folder.iterdir()):raise ValueError("Choose an empty directory")
    else:record(key,spec)
    require_build(RENDER,GRADE,"build/light.ptx")
    missing=sum(not (folder/f"{n:05d}.exr").exists() for n in range(a.first,a.last+1))
    if shutil.disk_usage(folder).free<missing*13_000_000+8*1024**3:raise OSError("Insufficient disk space")
    render_timed(folder,1920,range(a.first,a.last+1),a.samples,folder/"render.log")
    if a.remix or not (folder/"mix.wav").exists():mix(folder)
    video=folder/"picture.mov"
    grade_frames(folder,1920,a.first,a.last,video)
    mux(a.name,video,folder,a.first,a.last)

def picture_hash(movie):
    return run("ffmpeg","-v","error","-i",movie,"-map","0:v:0","-c","copy",
               "-f","hash","-hash","sha256","-",capture_output=True).stdout.strip()

def mux(name,video,folder,first,last):
    frames=last-first+1
    dest=OUT/(name+".mp4")
    tmp=dest.with_suffix(".part.mp4")
    start=first*RATE//FPS
    end=(last+1)*RATE//FPS
    run("ffmpeg","-v","error","-y","-i",video,"-i",folder/"mix.wav","-map","0:v","-map","1:a",
        "-af",f"atrim=start_sample={start}:end_sample={end},asetpts=PTS-STARTPTS",
        "-c:v","copy","-c:a","aac","-b:a","320k","-movflags","+faststart",tmp)
    check_section(tmp,1920,frames)
    streams=json.loads(run("ffprobe","-v","error","-show_streams","-of","json",tmp,
                           capture_output=True,text=True).stdout)["streams"]
    v,s=streams
    if (s["channels"]!=2 or int(s["sample_rate"])!=RATE or
        any(abs(float(t["start_time"]))>.001 or abs(float(t["duration"])-frames/FPS)>.002 for t in (v,s))):
        raise ValueError("Stream timing or format mismatch")
    if picture_hash(tmp)!=picture_hash(video):raise ValueError("Video was altered in mux")
    publish(tmp,dest)
    record(folder/"audit.json",dict(streams=streams,sha256=digest(dest),start_sample=start,end_sample=end))
    print(dest.resolve(),frames,"frames",frames/FPS,"seconds")

if __name__=="__main__":main()
