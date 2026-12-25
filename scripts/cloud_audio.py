from io import BytesIO
import subprocess as sp
import numpy as np
from scipy import signal
from soundstage import ROOT, RATE, band, ramp, sine, unit

def read_air():
    binary=ROOT/"build/meridian.exe"
    changes=["src/main.cpp","src/cloud.h","src/cloud_track.h","src/shared.h","src/world.h",
             "src/air.h","src/air.cpp","camera/path.h"]
    if not binary.is_file() or any((ROOT/p).stat().st_mtime>binary.stat().st_mtime for p in changes):
        raise RuntimeError("Rebuild before sampling the cloud layer")
    data=sp.check_output([binary,"--weather-track"],cwd=ROOT)
    rows=np.loadtxt(BytesIO(data),delimiter=",")
    check(rows)
    return rows

def check(rows):
    if (rows.ndim!=2 or rows.shape[1]!=12 or len(rows)<2 or not np.isfinite(rows).all()
        or rows[0,0]<0 or rows[-1,0]>144 or np.max(np.abs(np.diff(rows[:,0])-1/120))>1.e-6
        or rows[:,2].min()<0 or np.min(rows[:,3:])<0 or np.max(rows[:,3:])>1):
        raise ValueError("Invalid cloud track")

def crossings(rows):
    check(rows)
    wet=np.flatnonzero(rows[:,3:].max(axis=1)>.0005)
    if not len(wet):return
    for indices in np.split(wet,np.flatnonzero(np.diff(wet)>241)+1):
        yield rows[max(0,indices[0]-56):indices[-1]+115]

def follow(x,seconds):
    rate=-np.expm1(-1/(RATE*seconds))
    return signal.lfilter([rate],[1,rate-1],x)

def spray(g,t,density,fast):
    n=len(t)
    input=g.random(n)
    impulses=np.where(input<density*(.086+.094*fast),g.standard_normal(n),0)
    clicks=band(impulses,2410,11200)
    motion=g.standard_normal(n)
    wash=unit(band(motion,1360,5760))
    hiss=unit(band(motion,5680,11700))
    return (3.17*clicks+(.453*wash+.212*hiss)*np.sqrt(density))*(.63+.37*fast)

def sound(rows,send):
    for i,portion in enumerate(crossings(rows)):
        first=round(portion[0,0]*RATE)
        final=round(portion[-1,0]*RATE)
        t=np.arange(first,final)/RATE
        if not len(t):continue
        g=np.random.default_rng(41193+i)
        def control(x):
            return np.interp(t,portion[:,0],x)
        wet=portion[:,3:].reshape(-1,3,3)
        speed=control(portion[:,2])
        fast=ramp(speed,275,640)
        fade=ramp(t,t[0],t[0]+.095)*ramp(t,t[-1],t[-1]-.19)
        front=control(wet[:,:,1].mean(axis=1))
        water=control(wet[:,:,0].mean(axis=1))
        charge=follow(front,.024)
        rear=follow(charge,.133)
        edge=charge-rear
        load=np.minimum(1,1.08*rear+.51*follow(water,.037))
        flutter=unit(band(g.standard_normal(len(t)),3.31,13.41))
        cabin=unit(band(g.standard_normal(len(t)),34,115))
        flex=np.cumsum(49.57+15.93*fast+6.78*load+1.53*flutter)/RATE
        rattle=sine(flex)+.41*sine(2.059*flex+.28*flutter)+.14*sine(5.1*flex)
        swash=unit(band(g.standard_normal(len(t)),97,306))
        pressure=.65*cabin*load+.37*swash*charge+rattle*edge*.82
        send(first/RATE,pressure*fade,0,.082)
        for k,pan in [(0,-.84),(2,.84)]:
            room=control(wet[:,k,0]*.63+wet[:,k,2]*.37)
            flow=follow(room,.018)
            slow=follow(flow,.127)
            drops=spray(g,t,flow,fast)
            veil=unit(band(g.standard_normal(len(t)),423,2050))
            agitation=unit(band(g.standard_normal(len(t)),8,25))
            shed=unit(band(g.standard_normal(len(t)),113,596))
            film=(.24*flow+.76*slow)**.62
            sheet=film*(.33*(1+.173*agitation)*veil+.41*shed)
            release=unit(band(g.standard_normal(len(t)),1920,7840))*np.maximum(0,slow-flow)
            lateral=pan+.093*sine(1.7*t+.073*agitation)
            send(first/RATE,(.37*drops+sheet+.314*release)*fade,lateral,.054)
            send(first/RATE+.016,(.32*shed*film+band(drops,773,2310))*fade,-pan,.0125)
