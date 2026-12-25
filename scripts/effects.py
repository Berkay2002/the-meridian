from pathlib import Path
import os
import numpy as np
from scipy import signal
from scipy.io import wavfile

SR = 48000
N = SR*144
CLOSING_FADE = SR*4
os.chdir(Path(__file__).parents[1])
folder = Path(os.environ.get("MERIDIAN_AUDIO","output/audio"))
folder.mkdir(exist_ok=True, parents=True)
rng = np.random.default_rng(12819)
U = rng.uniform
sine = lambda cycles: np.sin(2*np.pi*cycles)
bus = np.zeros((N,2),dtype=np.float32)
def clock(seconds):
    return np.arange(round(seconds*SR))/SR
def shape(t, *keys):
    return np.interp(t, keys[::2], keys[1::2])
def unit(a):
    return a / max(1e-8,np.sqrt(np.mean(a*a)))
def band(a,lo,hi):
    filt=signal.butter(2,[lo,hi],fs=SR,btype="bandpass",output="sos")
    return signal.sosfilt(filt,a,axis=0)
def air(t,lo,hi):
    return unit(band(rng.standard_normal(len(t)),lo,hi))
def insert(start,mono,pan,level):
    a=round(start*SR)
    n=min(len(mono),N-a)
    mono=mono[:n]*level
    pan=np.clip(pan,-1,1)
    bus[a:a+n,0]+=mono*np.sqrt(.5-.5*pan)
    bus[a:a+n,1]+=mono*np.sqrt(.5+.5*pan)
def print_bus(name,tail=0):
    global bus
    if tail:
        for i in range(2):
            sig=bus[:,1-i].copy()
            wet=np.zeros(N)
            for ms,weight in [(37,.18),(91,.12),(169,.086),(227,.063)]:
                d=round((ms+U(-7,7))*.001*SR)
                wet[d:]+=sig[:-d]*weight
            t=clock(tail)
            ir=unit(rng.standard_normal(len(t))*np.exp(-5*t/tail))*np.sqrt(.061/len(t))
            ir[:900]=0
            wet+=signal.oaconvolve(sig,ir)[:N]
            bus[:,i]+=band(wet,95,5800)
    assert np.isfinite(bus).all(), name
    wavfile.write(folder/(name+".wav"),SR,bus)
    print(name, "peak",np.max(abs(bus)),flush=True)
    bus.fill(0)

def express():
    from soundstage import Stage, ferry
    ferry(Stage(),insert)

def winds():
    t=clock(144)
    a=shape(t,0,.008,12,.018,20,.022,30,.075,36,.12,37.35,.052,39,.033,46,.012,48,.007,
              49.1,.029,51.58,.068,53,.025,54.1,.02,55.8,.039,57.4,.03,59,.023,
              61.6,.01,65,.006,67.99,.007,68.51,.053,70.8,.032,72.8,.053,74.3,.037,
              76.35,.003,76.8,.006,79.18,.096,82,.086,86,.006,97,.009,102,.08,
              106,.109,113,.025,124,.012,138,.002,144,0)
    for i,pan in enumerate([-.84,.84]):
        for lo,hi,power in [(27,85,.48),(93,300,.29),(360,930,.148),(1110,6300,.071)]:
            flutter=1+.22*sine(t*.32+i)+.17*air(t,.76,2.1)
            insert(0,a*flutter*air(t,lo,hi),pan,power)
        for when in [33.6,36.1,37.5,81,101,105.6,107.2]:
            q=clock(2.4)
            puff=air(q,190,4200)*np.exp(-((q-U(.82,1.3))/U(.17,.55))**2)
            insert(when-1,puff,pan,.009)
    insert(0,air(t,24,67)*a,0,.49)
    from orbital_sound import passage
    from cloud_audio import read_air, sound
    sound(read_air(),insert)
    passage(insert)
    express()
    from soundstage import Stage
    from underworld_audio import sealed_air
    sealed_air(Stage(),bus)
    print_bus("pressure")

def lanes():
    from soundstage import Stage, canyon, ascent, traffic
    stage=Stage()
    traffic(stage,insert)
    t=clock(40)
    for pan in [-.92,.92]:
        wall=air(t,142,478)*(.9+.16*sine(t*4.8))
        insert(44,wall*shape(t,0,0,7,.015,15,.013,25,.022,40,0),pan,1)
    levels=shape(t,0,1,1.51,1.24,2.13,.34,3,.31,5,1.12,9,.67,12,.39,15,.52,16.9,.26,
                 17.68,.04,24.16,.031,24.52,.71,26,.76,28.55,.56,
                 30.1,.63,32.33,.012,32.64,.01,35,.87,40,1)
    bus[44*SR:84*SR]*=levels[:,None]
    canyon(stage,insert)
    from platform_audio import toes
    toes(stage,insert)
    ascent(stage,insert)
    print_bus("lanes",.91)

def stalls():
    g=np.random.default_rng(81507)
    for when,pan in [(86.29,.75),(91.06,-.66),(94.12,.52)]:
        for jitter,amp in [(0,.018),(.064,.009),(.143,.004)]:
            t=clock(.6)
            struck=sum(sine(t*f)*np.exp(-t*(16+j*11)) for j,f in
                       enumerate([372,807,1451,2512,3862]))
            tap=unit(band(g.standard_normal(len(t)),440,4800))*np.exp(-t*95)
            insert(when+jitter,(struck+.7*tap)*np.minimum(1100*t,1),pan,amp)

def markets():
    t=clock(25)
    gain=shape(t,0,0,4,.65,8,1,18,1,20,.48,22,0,25,0)
    for pan in [-.68,.74]:
        insert(78,gain*air(t,51,170),pan,.013)
        insert(78,gain*air(t,430,3500),pan,.0032)
        machine=sine(48.9*t+.15*sine(.46*t))+.29*sine(98.13*t)+.18*sine(294.2*t)
        insert(78,gain*machine,pan,.011)
    from soundstage import Stage, market, arcade, footwork
    stage=Stage()
    market(stage,insert)
    for k in range(93):
        q=clock(.38)
        f=U(850,3160)
        pop=(sine(f*q+8000*q*q)+.27*air(q,1900,7600))*np.exp(-q*104)*np.minimum(1600*q,1)
        insert(U(83,99),pop,U(-.94,.94),U(.005,.03))
    for k in range(19):
        q=clock(2.3)
        steam=air(q,1220,6170)*np.exp(-2.6*q)*np.minimum(6*q,1)
        insert(U(82,99),steam,U(-1,1),U(.004,.016))
    arcade(stage,insert)
    footwork(stage,insert)
    stalls()
    from underworld_audio import passage
    passage(stage,bus,insert)
    print_bus("market",2.4)

def resonance():
    t=clock(144)
    env=shape(t,0,0,2,.014,18,.021,33,0,102,0,114,.006,126,.014,137,.019,141,.01,143.84,0)
    for i,f in enumerate([36.708,73.416,110.0,146.83,220,293.66]):
        carrier=sine(f*t+.037*sine(t*.37+i))*env
        insert(0,carrier,np.sin(i*2.2)*.71,(1+.23*sine(t*.23+i))/(1+i*.7))
    for i,f in enumerate((293.665,440,329.628,587.33,440,293.665)):
        start=123+i*2.35
        q=clock(143.92-start)
        pan=(-1)**i*.83
        ring=(1-np.exp(-q*.8))*np.exp(-.16*q)*shape(q,0,1,q[-1]-2,1,q[-1],0)
        detune=.09*sine(.28*q+i)
        grid=sine(q*f+detune)+.32*sine(q*f*1.002)+.31*air(q,f-3,f+4)
        insert(start,grid*ring,pan,.0054)
    for side in (-1,1):
        q=clock(21)
        gust=air(q,550,3400)*shape(q,0,0,3,.18,7,1,10,.23,18,.09,21,0)
        insert(106,gust,side,.006)
        orbital=air(q,38,116)*shape(q,0,0,4,.7,7,.2,13,.83,19,.3,21,0)
        insert(0,orbital,side,.006)
    from soundstage import Stage, terminal, return_field
    terminal(Stage(),insert)
    return_field(folder,insert)
    print_bus("resonance",3.9)
def assemble():
    stems=sum(wavfile.read(folder/(k+".wav"))[1] for k in ["pressure","lanes","market","resonance"])
    stems=band(stems,23,16300)
    stems[-CLOSING_FADE:]*=np.linspace(1,0,CLOSING_FADE)[:,None]
    wavfile.write(folder/"effects.wav",SR,(stems*.82/np.max(abs(stems))).astype("float32"))

if __name__=="__main__":
    winds()
    lanes()
    rng=np.random.default_rng(815472)
    U=rng.uniform
    markets()
    rng=np.random.default_rng(83031)
    U=rng.uniform
    resonance()
    assemble()



