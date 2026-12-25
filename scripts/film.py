import argparse, hashlib, json, os, shutil, subprocess as sp, sys, time
from contextlib import contextmanager
from pathlib import Path
import numpy as np
from scipy.io import wavfile

os.chdir(Path(__file__).parents[1])
OUT=Path("output")
FPS, COUNT, RATE=24,4032,48000
SAMPLES=COUNT*RATE//FPS
LEAVE, REJOIN, ADDED=95,126,24
STORY_SAMPLES=SAMPLES-ADDED*RATE
LEAVE_FADE=REJOIN_FADE=2.
DEPTHS_SAMPLES=round((REJOIN-LEAVE+(LEAVE_FADE+REJOIN_FADE)/2)*RATE)
STEMS=("music","effects")
PRODUCTION="master"
CAMERA=[Path("camera")/name for name in ("path.h","film.h","depths.h")]
GRADE="build/grade.exe"
RENDER="build/meridian.exe"
STILL_LIMIT,SECTION_LIMIT,FILM_LIMIT,EXIT_LIMIT=300,1800,6*3600,60

def run(*a, **kw):
    return sp.run(list(map(str,a)),check=True,**kw)
@contextmanager
def graded(folder,width,first,last):
    with sp.Popen([GRADE,str(folder),str(width),str(first),str(last)],stdout=sp.PIPE) as grade:
        try:
            yield grade.stdout
            grade.stdout.close()
            if grade.wait(EXIT_LIMIT):raise RuntimeError("Grading failed")
        except BaseException:
            grade.kill()
            raise
def record(path,data):
    temp=path.with_suffix(".tmp")
    with temp.open("w") as f:
        json.dump(data,f,indent=2)
        f.flush()
        os.fsync(f.fileno())
    temp.replace(path)
def sources():
    return sorted([*Path("src").glob("*"),*CAMERA])
def require_build(*built):
    if min(Path(f).stat().st_mtime for f in built)<max(p.stat().st_mtime for p in sources()):
        raise RuntimeError("Run scripts/build.cmd after modifying source")
def source_hash(raw=False):
    h=hashlib.sha256()
    for path in sources():
        data=path.read_bytes()
        h.update(data if raw else data.replace(b"\r\n",b"\n"))
    return h.hexdigest()
def same_job(key,spec):
    saved=json.loads(key.read_text())
    return saved in (spec,{**spec,"src":source_hash(raw=True)})
def read_job(folder):
    spec=json.loads((folder/"spec.json").read_bytes())
    if spec.get("count")!=COUNT:
        raise ValueError(f"{folder} was made for a film of {spec.get('count','unknown')} frames. This film has {COUNT}, "
                         "and its frame numbers mean other pictures. Render it again under a new name.")
    return spec
def frames(a):
    path=OUT/a.name
    path.mkdir(exist_ok=True,parents=True)
    if a.samples<1:raise ValueError("Positive --samples required")
    require_build(RENDER,"build/light.ptx")
    spec=dict(src=source_hash(),samples=a.samples,width=a.width,count=COUNT,rate=FPS)
    key=path/"spec.json"
    if key.exists() and not same_job(key,spec):
        raise ValueError("This directory contains a different render. Choose a new name.")
    record(key,spec)
    needed=(COUNT-len(list(path.glob("*.exr"))))*a.width**2*9//16*6
    if shutil.disk_usage(path).free<needed+16*1024**3:
        raise OSError("Insufficient space for uncompressed frames plus reserve")
    if a.name==PRODUCTION:
        require_depths()
        from sections import measured_review
        print("Review 3",measured_review(OUT/"review-3"),flush=True)
    start=time.monotonic()
    from sections import render_timed
    render_timed(path,a.width,range(COUNT),a.samples,path/"render.log",progress=True)
    if len(list(path.glob("*.exr")))!=COUNT:raise ValueError("Incomplete sequence")
    from sections import measurements
    timings=measurements(path/"render.log")
    timings["last_run_wall_seconds"]=time.monotonic()-start
    record(path/"timing.json",timings)
    print(timings)
def readwav(path,samples=SAMPLES):
    sr,x=wavfile.read(path)
    if sr!=RATE or x.shape!=(samples,2):
        raise ValueError(f"{path} is {x.shape} at {sr} Hz, expected {samples} stereo samples at {RATE} Hz")
    if np.issubdtype(x.dtype,np.integer):x=x/float(-np.iinfo(x.dtype).min)
    if not np.isfinite(x).all():raise ValueError(path)
    return x.astype(np.float32)
def loudness(path):
    p=run("ffmpeg","-hide_banner","-nostats","-i",path,"-af","loudnorm=I=-18:TP=-1.5:LRA=14:print_format=json","-f","null","-",capture_output=True,text=True)
    return json.JSONDecoder().raw_decode(p.stderr[p.stderr.rfind("{"):])[0]
def audio_folder():
    return Path(os.environ.get("MERIDIAN_AUDIO",OUT/"audio"))
def missing_depths():
    return [name for name in STEMS if not (audio_folder()/f"depths-{name}.wav").is_file()]
def require_depths():
    if missing:=missing_depths():
        raise FileNotFoundError(f"A production print needs the finished underworld sound. Missing in {audio_folder()}: "
                                +", ".join(f"depths-{name}.wav" for name in missing))
def depths_stem(name):
    if name in missing_depths():
        print(f"\n*** PLACEHOLDER SOUND *** {audio_folder()/f'depths-{name}.wav'} is missing. "
              f"From {LEAVE} to {REJOIN} s the {name} stem is quiet noise. Do not deliver this mix.\n",file=sys.stderr,flush=True)
        noise=np.random.default_rng(STEMS.index(name)).standard_normal((DEPTHS_SAMPLES,2),dtype=np.float32)
        return noise*np.float32(.001)
    return readwav(audio_folder()/f"depths-{name}.wav",DEPTHS_SAMPLES)
def equal_power(seconds):
    angle=(np.arange(round(seconds*RATE),dtype=np.float32)[:,None]+.5)*np.float32(np.pi/2/round(seconds*RATE))
    return np.cos(angle),np.sin(angle)
def equal_gain(seconds):
    rising=(np.arange(round(seconds*RATE),dtype=np.float32)[:,None]+.5)/np.float32(round(seconds*RATE))
    return 1-rising,rising
def splice(story,depths,crossfade):
    start=round((LEAVE-LEAVE_FADE/2)*RATE)
    stop=start+DEPTHS_SAMPLES
    resume=stop-ADDED*RATE
    passage=depths.copy()
    falling,rising=crossfade(LEAVE_FADE)
    n=len(falling)
    passage[:n]=story[start:start+n]*falling+passage[:n]*rising
    falling,rising=crossfade(REJOIN_FADE)
    n=len(falling)
    passage[-n:]=passage[-n:]*falling+story[resume-n:resume]*rising
    film=np.concatenate([story[:start],passage,story[resume:]])
    if film.shape!=(SAMPLES,2):raise ValueError(f"Spliced {film.shape}, expected {SAMPLES} stereo samples")
    return film
def bridge(levels):
    t=np.arange(DEPTHS_SAMPLES)/RATE+LEAVE-LEAVE_FADE/2
    return np.interp(t,[LEAVE,REJOIN],[levels[LEAVE*RATE],levels[(REJOIN-ADDED)*RATE]])[:,None].astype(np.float32)
def mix(path):
    if path.name==PRODUCTION:require_depths()
    if (path/"spec.json").exists():read_job(path)
    folder=audio_folder()
    placeholders=missing_depths()
    fx=readwav(folder/"effects.wav",STORY_SAMPLES)
    score=readwav(folder/"music.wav",STORY_SAMPLES)
    music_lu=float(loudness(folder/"music.wav")["input_i"])
    trim=10**((-20.5-music_lu)/20)
    score*=trim
    t=np.arange(len(score))/RATE
    levels=np.interp(t,[0,35,37.33,38.94,40.5,45,51,54,55.86,57.36,59,61.63,64,67.21,
                       68.2,70,72.81,74.68,76.4,77.13,79.52,144],
        [1,1,.48,.56,1,1,.95,.94,.71,.67,.91,.76,.78,.67,.68,1,.69,.97,.45,.56,1,1])
    levels*=np.interp(t,[0,45.21,46.3,47.51,48.72,144],[1,1,.757,.727,1,1])
    levels*=np.interp(t,[0,98.23,99.03,99.46,100.16,100.61,101,102.44,103.15,104.6,144],
                        [1,1,.76,.93,.8,1,.86,.81,.81,1,1])
    score*=levels[:,None]
    score=splice(score,depths_stem("music")*(bridge(levels)*trim),equal_gain)
    levels=np.interp(t,[0,47,55,72,81,86,96,104,108,119,135,144],
                        [.78,.86,.92,.96,1,1.22,1.15,.85,.82,.77,1.12,1.0])
    fx*=levels[:,None]
    fx=splice(fx,depths_stem("effects")*bridge(levels),equal_power)
    gain=.81/max(np.max(abs(score+fx)),np.max(abs(score)),np.max(abs(fx)))
    for label,x in [("music",score),("effects",fx),("mix",score+fx)]:
        wavfile.write(path/(label+".wav"),RATE,x*float(gain))
    info=loudness(path/"mix.wav")
    print(info)
    record(path/"audio.json",{**info,"placeholders":placeholders})
def verify(movie):
    meta=json.loads(run("ffprobe","-v","error","-show_streams","-of","json",movie,capture_output=True,text=True).stdout)
    v,a=meta["streams"][:2]
    if int(v["nb_frames"])!=COUNT:
        raise ValueError(f"{movie} has {v['nb_frames']} frames. The film has {COUNT}.")
    if (v["width"],v["height"]) not in [(1920,1080),(3840,2160)] or v["r_frame_rate"]!="24/1":
        raise ValueError("Picture check failed")
    if int(a["sample_rate"])!=RATE or int(a["channels"])!=2 or abs(float(a["duration"])-COUNT/FPS)>.045:
        raise ValueError("Sound check failed")
    run("ffmpeg","-v","error","-xerror","-i",movie,"-map","0:v","-map","0:a","-f","null","-")
    record(movie.with_suffix(".verified.json"),meta)
def encode(a):
    path=OUT/a.name
    w=read_job(path)["width"]
    mix(path)
    target=OUT/(a.name+(".mov" if w==3840 else ".mp4"))
    tmp=target.with_suffix(".part"+target.suffix)
    enc=(["-c:v","prores_ks","-profile:v","3","-pix_fmt","yuv422p10le","-c:a","pcm_s24le"] if w==3840
         else ["-c:v","libx264","-preset","fast","-crf","15","-pix_fmt","yuv420p","-c:a","aac","-b:a","320k"])
    with graded(path,w,0,COUNT-1) as pictures:
        run("ffmpeg","-y","-v","warning","-f","rawvideo","-pix_fmt","rgb48le","-s",f"{w}x{w*9//16}",
            "-framerate","24","-i","pipe:0","-i",path/"mix.wav","-vf","scale=out_color_matrix=bt709:out_range=tv",
            "-colorspace","bt709","-color_primaries","bt709","-color_trc","bt709",*enc,
            "-movflags","+faststart",tmp,stdin=pictures,timeout=FILM_LIMIT)
    verify(tmp)
    tmp.replace(target)
    tmp.with_suffix(".verified.json").replace(target.with_suffix(".verified.json"))
    print(target.resolve())
if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("op",choices=["frames","encode","all","mix","verify"])
    p.add_argument("name")
    p.add_argument("--width",type=int,choices=[1920,3840],default=1920)
    p.add_argument("--samples",type=int,default=16)
    a=p.parse_args()
    if a.op in ("frames","all"):frames(a)
    if a.op in ("encode","all"):encode(a)
    if a.op=="mix":mix(OUT/a.name)
    if a.op=="verify":verify(Path(a.name))



