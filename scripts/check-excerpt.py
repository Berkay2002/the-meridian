import json, sys
import numpy as np
from scipy import signal
from scipy.io import wavfile
from film import OUT, run, RATE, FPS
from sections import digest

def audit(name):
    root=OUT/name
    movie=OUT/(name+".mp4")
    spec=json.loads((root/"spec.json").read_text())
    proof=json.loads((root/"audit.json").read_text())
    if digest(movie)!=proof["sha256"]:raise ValueError("Movie changed since encoding")
    n=spec["last"]-spec["first"]+1
    start=spec["first"]*RATE//FPS
    ns=n*RATE//FPS
    rate,mix=wavfile.read(root/"mix.wav")
    if rate!=RATE:raise ValueError("Unexpected sample rate")
    ref=mix[start:start+ns].astype(np.float64)
    actual=run("ffmpeg","-v","error","-xerror","-i",movie,"-map","0:a","-f","f32le","-",
               capture_output=True).stdout
    decoded=np.frombuffer(actual,dtype="<f4").reshape(-1,2)[:ns].astype(np.float64)
    if decoded.shape!=ref.shape:raise ValueError("Incomplete audio")
    for channel in range(2):
        x,y=ref[:,channel],decoded[:,channel]
        corr=signal.correlate(y,x,mode="full",method="fft")
        shift=int(np.argmax(corr))-len(x)+1
        similarity=float(np.max(corr)/np.sqrt((x@x)*(y@y)))
        print(name,channel,"lag",shift,"samples, correlation",round(similarity,6))
        if abs(shift)>1 or similarity<.98:raise ValueError("Check AAC sync and source mix")
    raw=run("ffmpeg","-v","error","-xerror","-i",movie,"-map","0:v","-vf","scale=160:90,format=gray",
            "-f","rawvideo","-",capture_output=True).stdout
    cells=np.frombuffer(raw,dtype=np.uint8).reshape(n,-1).astype(np.int16)
    change=np.abs(np.diff(cells,axis=0)).mean(axis=1)
    levels=cells.mean(axis=1)
    print(n,"frames, largest change at",spec["first"]+1+int(change.argmax()),"mean delta",round(change.max(),2))
    if change.min()==0 or levels.min()<.3 or levels.max()>254.9:raise ValueError("Frozen or blank frame")

for name in sys.argv[1:]:audit(name)
