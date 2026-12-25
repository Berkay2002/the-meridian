import copy, os, wave
import numpy as np
from scipy import signal
from scipy.interpolate import CubicSpline
from soundstage import (C, RATE, ROOT, Stage, ascent, band, footwork, market_recording, mill_sounds, ramp, sine,
                        steel_recording, unit)
from underworld_audio import contact_recording, decay, iron, sample, shoe_leather

LEAVE,TURN,REJOIN,ADDED,TAIL=95.,110.,126.,24.,1.
FIRST,LAST=LEAVE-TAIL,REJOIN+TAIL
EFFECTS_GAIN=.869
GROUND,VAULT=-640.,-80.
EAVES=GROUND+20
MOUTH=(3.2,7.5)
STREET_WALL,DEAD_END=6.,-64.
LEDGES=(-3.,-13.4,-26.6,-40.,-51.5,-61.6,-71.7,-78.5)

CUES=dict(
    laugh=94.84, trader=97.3,
    train_creaks=100.35, lamp_stutter=101.53, lamp_fails=101.95,
    tube_tries=(106.08,106.46), tube_catches=106.92, tube_dips=107.54,
    groan=103.7, cough=107.38, runs=106.98, sheet=108.12, far_walk=108.2,
    step_back=110.35, door_shuts=110.95,
    craft_near=112.1, lamp_lowers=111.25, whisper=111.55, strike=112.35, flight=112.48,
    shutter_falls=112.78, shutter_shuts=113.12, caught=114.32, radio=115.02, breath=115.72,
    lamp_rises=116.3, beam_leaves=117.4, craft_leaves=117.25, answer=117.,
    burst_voice=122.46, burst_bell=122.5)

PLACES=dict(
    bulkhead=(3.2,-75.15,-18.6), tube=(3.7,GROUND+4.1,-50.4), barrel=(3.15,GROUND+.94,-41.3), hunched=(2.35,GROUND+1.5,-40.6),
    doorway=(-5.,GROUND+1,-30.6), slit=(-4.7,GROUND+1.3,-22.6), whisper=(-4.4,GROUND+1.25,-22.7), sheet=(-2.8,GROUND+.9,-41.),
    train=(5.2,-45.6,4.6), machine=(-112.,-262.,262.), beam_shaft=(3.6,-62.,9.), well=(0.,-79.,0.))

IRON_DRIPS=((1.9,GROUND+.6,-43.9,2.9),(1.1,GROUND+4.4,-37.2,1.33),(-1.5,GROUND+4.8,-34.9,1.71),(-3.3,GROUND+.5,-20.4,2.17),
            (-3.1,-61.6,5.5,1.31),(4.2,-51.5,-9.,1.57))
DROPS,SHAFT_DROPS=150,84

LENS=dict(
    x=((95,2.6,0),(97.2,0.1,1.6),(100.4,-0.2,1.1),(102.85,0.7,1.05),(104.2,-78,1.3),(105.75,-0.3761,0.95),
       (108.1,-1.5,1.1),(110.4,0.3,1.0),(112.5,-0.9,1.0),(114.6,-1.7,1.0),(116.6,-1.2,0.9),(118.6,0,1.0),(126,0,0)),
    y=((95,8.8,0),(98.05,8.9,1.15),(102.82,-86.9,1.1),(106.03,-638.9,1.15),(107.7,-637.95,0.5),(109.2,-638.3,1.1),
       (111.6,-637.9,1.0),(114.2,-638.45,1.0),(120.31,-638.2,1.68),(124.471,568.2,1.45),(126,1367.31,0)),
    z=((95,-25.4,0),(97.45,-1.3,1.9),(100.5,-2.2,1.1),(102.92,-39.5,1.0),(104.2,-178,1.35),(106.1,-53.6087,1.0),
       (107.9,-46.8,1.0),(109.6,-41,0.8),(112.5,-27.4,1.0),(114.9,-19.6,0.9),(117.2,-6.6,1.1),(119.1,0,1.1),(126,0,0)),
    yaw=((95,4,0),(97.5,0,1.4),(100.5,-9,1.4),(102.7,1,0.9),(104.2,-13,1.1),(106,3.2857,1.0),(108.6,21,1.2),
       (110.4,-13,1.1),(112.3,-18,0.9),(114.1,6,1.0),(115.6,18,0.9),(117.7,0,1.0),(120.2,-11,0.9),(121.7,0,0.6),
       (126,0,0)),
    pitch=((95,-4,0),(96.4,10,0.9),(99.1,-70,1.4),(101.95,-68,0.9),(103.4,-11,0.8),(104.9,1,0.8),(105.9,-10,0.8),
       (107.4,-1.5,0.9),(111.2,2,1.2),(114.2,6,0.9),(116.95,3,1.0),(118.7,44,0.9),(120.6,34,0.95),(122.35,86,0.8),
       (124.5,65,1.4),(126,63.6,0)),
    roll=((95,0,0),(98.3,0,1.2),(100.4,7,1.1),(101.9,-1,0.9),(103.1,6,1.0),(104.6,-7,1.1),(106.2,0,1.0),
       (114.0,1.4,1.2),(117.4,0,1.2),(126,0,0)))
LETS_GO,PICKS_UP=96.8,124.6

SEARCH_AIM=(((-4.2,GROUND,-14.),None,None),((3.9,GROUND+1.2,-19.),112.6,113.35),((-1.55,GROUND+1.62,-21.55),113.45,114.32),
            ((-4.6,GROUND+1.4,-27.5),114.32,115.15),((.4,GROUND,-18.5),115.3,116.3),((9.,GROUND+3,-17.),116.4,117.4))
PATROL=(dict(x=1.8,z=-11.6,pace=1.18,period=1.09,offset=.19,height=1.87),
        dict(x=2.95,z=-10.35,pace=1.14,period=1.13,offset=.41,height=1.94))
PATROL_EPOCH=115.
RUNNER_LANDS,RUNNER_STEP=1.093,1.532

def follow(keys,t):
    slope=(keys[1][1]-keys[0][1])/(keys[1][0]-keys[0][0])
    value=keys[0][1]+slope*(t-keys[0][0])
    for (_,_,_),(at,here,width),(after,there,_) in zip(keys,keys[1:],keys[2:]):
        turned=(there-here)/(after-at)
        u=t-at
        p=np.clip((u+width)/(2*width),0,1)
        corner=np.where(u<width,2*width*p**5*(7+p*(-14+p*(10-2.5*p))),u)
        value=value+(turned-slope)*corner
        slope=turned
    return value

def held(t,start,stop):
    u=np.clip((t-start)/(stop-start),0,1)
    return 1-u**5*(126+u*(-420+u*(540+u*(-315+70*u))))

def lens(stage):
    t=np.arange(78*120,131*120+1)/120
    story=np.where(t<TURN,t,t-ADDED)
    present=np.stack([stage.splines[k](story) for k in ('listener','right','forward')])
    x,y,z,yaw,pitch,roll=(follow(LENS[k],t) for k in ('x','y','z','yaw','pitch','roll'))
    sy,cy,sp,cp,sr,cr=(f(np.radians(a)) for a in (yaw,pitch,roll) for f in (np.sin,np.cos))
    level=np.stack([cy,0*t,-sy],axis=1)
    up=np.stack([-sy*sp,cp,-cy*sp],axis=1)
    ahead=np.stack([sy*cp,sp,cy*cp],axis=1)
    below=np.stack([np.stack([x,y,z],axis=1),level*cr[:,None]+up*sr[:,None],ahead])
    share=(1-held(t,LEAVE,LETS_GO)-held(-t,-REJOIN,-PICKS_UP))[None,:,None]
    path=present*(1-share)+below*share
    path[1:]/=np.linalg.norm(path[1:],axis=2,keepdims=True)
    return t,path

def seen_from(stage,t,path,shift):
    view=copy.copy(stage)
    view.splines={**stage.splines,**{k:CubicSpline(t-shift,path[i]) for i,k in enumerate(('listener','right','forward'))}}
    return view

def crossings(listener,first,last):
    t=np.arange(round(first*480),round(last*480))/480
    y=listener(t)[:,1]
    order=np.argsort(y)
    levels=np.array([h for h in LEDGES if y.min()<h<y.max()])
    return levels,np.interp(levels,y[order],t[order])

class Bus:
    def __init__(self):
        self.sound=np.zeros((round((LAST-FIRST)*RATE),2))
    def add(self,start,mono,pan,level):
        i=round((start-FIRST)*RATE)
        a,b=max(0,-i),min(len(mono),len(self.sound)-i)
        if b<=a:return
        pan=np.clip(np.broadcast_to(pan,mono.shape)[a:b],-1,1)
        part=(mono*level)[a:b]
        self.sound[i+a:i+b,0]+=part*np.sqrt(.5-.5*pan)
        self.sound[i+a:i+b,1]+=part*np.sqrt(.5+.5*pan)

def lowpass(x,hz):
    return signal.sosfilt(signal.butter(2,hz,fs=RATE,btype='lowpass',output='sos'),x)

def noise(g,n,lo,hi):
    return unit(band(g.standard_normal(n),lo,hi))

def resonate(x,modes):
    return sum(gain*signal.lfilter(*signal.iirpeak(hz,q,fs=RATE),x) for hz,q,gain in modes)

def seconds(length):
    return np.arange(round(length*RATE))/RATE

def reflections(g,first_echo,decays,length):
    t=seconds(length)
    tail=np.zeros((len(t),2))
    for lo,hi,rt60 in decays:
        for side in range(2):
            tail[:,side]+=noise(g,len(t),lo,hi)*10**(-3*t/rt60)*np.sqrt(hi-lo)**.38
    tail*=ramp(t,first_echo,first_echo*2.4)[:,None]
    return tail/np.sqrt(np.sum(tail**2,axis=0))

def dead_room():
    return reflections(np.random.default_rng(130313),.052,
        ((40,120,5.6),(120,300,5.1),(300,750,4.3),(750,1800,3.2),(1800,4200,2.),(4200,9000,.9)),6.2)

def brick_well():
    tail=reflections(np.random.default_rng(51515),.018,((60,240,2.3),(240,900,1.9),(900,2600,1.3),(2600,7000,.6)),2.6)
    for gap,strength in ((.0408,.34),(.0641,.25),(.0816,.18),(.1282,.12)):
        tail[round(gap*RATE)]+=strength*np.array([1,-.8])
    return tail/np.sqrt(np.sum(tail**2,axis=0))

def far_pillars():
    g=np.random.default_rng(64064)
    tail=reflections(g,.62,((28,90,11.),(90,260,9.),(260,700,6.),(700,1900,3.2)),9.)
    for distance,strength in ((214,.5),(281,.42),(397,.3),(553,.21),(760,.14)):
        slap=noise(g,round(.09*RATE),60,900)*np.hanning(round(.09*RATE))
        at=round(2*distance/C*RATE)
        side=np.array([1,.55]) if strength in (.5,.3,.14) else np.array([.55,1])
        tail[at:at+len(slap)]+=strength*.02*slap[:,None]*side
    return tail/np.sqrt(np.sum(tail**2,axis=0))

def vastness(height):
    return ramp(height,GROUND+4,GROUND+90)*ramp(height,VAULT+10,VAULT-30)

def convolve(bus,response):
    return np.stack([signal.oaconvolve(bus[:,i],response[:,i])[:len(bus)] for i in range(2)],axis=1)

def opening(height):
    a,b=MOUTH
    deep=np.maximum(-height,1e-6)
    return np.where(height>=0,1.,2/np.pi*np.arctan2(a*b,deep*np.sqrt(a*a+b*b+deep*deep)))

def chance(key):
    x=np.asarray(key,np.uint32)
    for shift,factor in ((16,0x7feb352d),(15,0x846ca68b)):
        x=(x^(x>>np.uint32(shift)))*np.uint32(factor)
    return ((x^(x>>np.uint32(16)))>>np.uint32(8))/16777216

def falling_drops(first,last):
    i=np.arange(DROPS)
    draw=lambda key:chance(i+key)
    shaft=i<SHAFT_DROPS
    x=(draw(1000)-.5)*np.where(shaft,7.4,9.4)
    z=np.where(shaft,(draw(1200)-.5)*17,-60+45*draw(1300))
    top=np.where(shaft,EAVES-2-5*draw(1400),GROUND+6+11*draw(1500))
    x+=np.where(shaft&(abs(x)<1)&(abs(z)<1.6),np.copysign(1.6,x),0)
    fall=np.sqrt((top-GROUND)/4.9)
    period=fall+.9+2.4*draw(1600)
    for k in i:
        for turn in range(int(first/period[k]),int(last/period[k])+2):
            lands=(turn-draw(1700)[k])*period[k]+fall[k]
            if first<=lands<last:yield lands,k,(x[k],GROUND,z[k]),top[k]-GROUND

def drip(kind,g):
    t=seconds(.42)
    tick=noise(g,len(t),2100,9000)*np.exp(-t*820)*ramp(t,0,.0004)
    if kind=='iron':
        pitch=g.uniform(.86,1.19)
        return .5*tick+iron(t,[(613*pitch,.31,34),(1487*pitch,.43,29),(2790*pitch,.27,41),(4310*pitch,.12,60)])
    out=.16*tick
    for delay,size in ((g.uniform(.011,.026),1.),(g.uniform(.05,.12),g.uniform(.12,.45))):
        q=np.maximum(t-delay,0)
        hz=g.uniform(640,1750)/size**.4
        out+=size*sine(hz*(q+g.uniform(1.4,3.7)*q*q))*np.exp(-q*g.uniform(24,46))*ramp(q,0,.0016)
    return out

def splash(g,length=.68):
    t=seconds(length)
    out=.62*noise(g,len(t),900,6800)*ramp(t,.002,.017)*np.exp(-15*t)
    out+=.71*noise(g,len(t),170,720)*ramp(t,.01,.075)*np.exp(-10*t)
    for at in g.uniform(.05,.36,7):
        bubble=drip('pool',g)
        i=round(at*RATE)
        n=min(len(bubble),len(t)-i)
        out[i:i+n]+=g.uniform(.07,.3)*bubble[:n]
    return out*ramp(t,length,.8*length)

def wet_step(shoes,person,step,side,g,water=.56):
    return contact_recording(shoes,person,step,side,g,plate=.045)+water*splash(g)

def throat(source,formants):
    return resonate(source,[(hz,hz/width,gain) for hz,width,gain in formants])+.07*band(source,900,5200)

def cough(g):
    t=seconds(1.05)
    out=np.zeros_like(t)
    for start,force,pitch in ((0,1.,131),(.34,.74,118),(.6,.3,104)):
        q=t-start
        breath=noise(g,len(t),180,6400)*(decay(q,.005,21)+.42*decay(q-.052,.021,14))
        clock=np.maximum(q-.031,0)
        folds=signal.sawtooth(2*np.pi*(pitch*clock-41*clock*clock))*decay(q-.031,.017,15)
        out+=force*unit(throat(breath+.72*folds,((610,95,1.),(1130,130,.71),(2380,210,.37),(3420,330,.21))))*decay(q,.004,8)
    return .3*out

def whispered_word(g):
    t=seconds(.66)
    parts=((0,.15,((5300,1500,1.),(7400,2100,.7)),.62),(.12,.3,((510,120,.7),(1830,190,1.),(2620,260,.62)),.8),
           (.285,.32,((3600,1500,1.),(5200,1900,.6)),.95),(.315,.63,((790,140,1.),(1270,170,.86),(2570,260,.47)),1.))
    out=np.zeros_like(t)
    for a,b,formants,force in parts:
        rise=min(.045,.35*(b-a))
        out+=force*unit(throat(noise(g,len(t),250,9000),formants))*ramp(t,a,a+rise)*ramp(t,b,b-1.8*rise)
    return .3*out

def radio_burst(voices,g):
    t=seconds(1.62)
    talk=voices.mean(axis=1)[round(.4*RATE):]
    chunk=round(.085*RATE)
    talk=np.concatenate([talk[i:i+chunk][::-1]*signal.windows.tukey(chunk,.2) for i in range(0,14*chunk,chunk)])
    talk=unit(band(sample(talk,t*.88),420,2500))
    held=np.repeat(talk[::7],7)[:len(t)]
    speech=np.tanh(1.7*held)*ramp(t,.07,.1)*ramp(t,1.21,1.17)
    hiss=noise(g,len(t),700,3900)
    out=speech+.16*hiss*ramp(t,0,.004)*ramp(t,1.32,1.3)
    out+=.9*hiss*(decay(t,.001,55)+decay(t-1.3,.002,17))+.55*sine(1318*t)*ramp(t,1.21,1.214)*ramp(t,1.296,1.29)
    return .36*band(out,380,3300)

def groan(parts,g,length,root):
    t=seconds(length)
    grip=noise(g,len(t),.4,2.2)
    cursor=.12+np.cumsum(np.clip(.105+.05*grip,.012,.3))/RATE
    slip=band(sample(parts[2][:,0],cursor),34,900)
    slip=unit(slip/np.sqrt(lowpass(slip*slip,1.6).clip(1e-9)+.03*np.mean(slip*slip)))
    body=resonate(slip,[(root*ratio,q,gain) for ratio,q,gain in
                        ((1,24,1.),(1.58,31,.9),(2.24,36,.78),(2.92,38,.52),(4.17,41,.37),(6.13,44,.23))])
    return (unit(body)+.16*slip)*ramp(t,0,.34*length)*ramp(t,length,.55*length)

def loose_sheet(parts,g,length=1.7):
    t=seconds(length)
    fall=unit(band(sample(parts[1][:,0],.02+t*.57),150,4300))
    flap=sum(force*decay(t-at,.002,11) for at,force in ((0,1.),(.17,.52),(.29,.35),(.385,.2),(.455,.11)))
    thunder=noise(g,len(t),61,240)*(1+.7*sine(9.3*t))
    return (.62*np.tanh(.8*fall)+.24*thunder)*flap*ramp(t,length,.6*length)

def rail_shutter(parts,g,fall):
    t=seconds(fall+1.2)
    travel=np.clip(t/fall,0,1)
    slats=np.maximum(0,sine(3.2*travel+8.4*travel**2.3))**5
    rattle=unit(band(sample(parts[3][:,0],.2+.8*travel),420,5200))+.6*noise(g,len(t),700,3600)
    run=(.24+slats)*rattle*ramp(t,0,.05)*(t<fall)
    q=t-fall
    slam=iron(q,((73,1.,11),(151,.72,15),(317,.51,17),(688,.37,24),(1420,.21,33)))
    slam+=.8*noise(g,len(t),300,4600)*decay(q,.001,42)
    return .23*run+.82*slam

def door(parts,g,close):
    t=seconds(close+1.1)
    creak=np.tanh(.8*unit(band(sample(parts[2][:,0],.31+t*.83),260,3400)))*ramp(t,0,.09)*ramp(t,close,.86*close)
    q=t-close
    thud=iron(q,((58,1.,15),(97,.83,19),(204,.42,26)))+.62*noise(g,len(t),110,900)*decay(q,.002,31)
    latch=iron(q-.043,((940,.31,38),(2210,.22,52)))
    return .19*creak+.86*thud+latch

def lamp_strike(g):
    t=seconds(1.9)
    relay=iron(t,((212,.8,38),(731,.5,46),(1960,.37,63)))
    choke=.95*sine(49*t+3.1*np.exp(-9*t))*decay(t-.02,.006,6.5)
    arc=noise(g,len(t),1500,8200)*(decay(t-.024,.002,10)*(.55+.45*np.sign(sine(100*t)))+.17*decay(t-.16,.05,3.2))
    whine=.13*sine(1750*t+720*t*t*np.exp(-1.4*t))*ramp(t,.03,.2)*ramp(t,1.85,.6)
    return relay+choke+.62*arc+whine

def mains(t,hz=100.):
    pulse=np.abs(sine(.5*hz*t))
    return unit(band(np.sign(sine(hz*t))*pulse**.35+.7*signal.sawtooth(2*np.pi*(hz*t+.13*sine(.7*t))),85,6500))

def tube_level(t):
    first,second=CUES['tube_tries']
    catch,dip=CUES['tube_catches'],CUES['tube_dips']
    tries=.52*ramp(t,first,first+.03)*ramp(t,first+.16,first+.09)+.7*ramp(t,second,second+.02)*ramp(t,second+.16,second+.07)
    return tries+ramp(t,catch,catch+.08)*(1-.86*ramp(t,dip,dip+.04)*ramp(t,dip+.18,dip+.12))

def search_lamp(t):
    lower=ramp(t,CUES['lamp_lowers'],CUES['caught']-.4)*(1-ramp(t,CUES['lamp_rises'],CUES['lamp_rises']+2.3))
    return np.stack([2.35+.09*np.sin(1.9*t),(EAVES+.6)*(1-lower)+(GROUND+7.1)*lower,-12.4+.07*np.cos(2.3*t)],axis=1)

def beam_on_lens(t,eye):
    aim=np.broadcast_to(np.array(SEARCH_AIM[0][0]),(len(t),3))
    for target,start,stop in SEARCH_AIM[1:]:
        share=ramp(t,start,stop)[:,None]
        aim=aim*(1-share)+np.array(target)*share
    lamp=search_lamp(t)
    a,b=aim-lamp,eye-lamp
    cosine=np.sum(a*b,axis=1)/np.linalg.norm(a,axis=1)/np.linalg.norm(b,axis=1)
    return np.exp(-(np.arccos(np.clip(cosine,-1,1))/.17)**2)

def walk_aside(t):
    return 6.3*(1-ramp(t,108.6,113.3))

def patrol_steps(first,last):
    for who,officer in enumerate(PATROL):
        for side in (-1,1):
            for k in range(-4,8):
                at=PATROL_EPOCH+(k-officer['offset']-(.5 if side<0 else 0))*officer['period']
                if first<at<last:
                    ahead=officer['pace']*(at-PATROL_EPOCH)+.2*officer['period']*officer['pace']
                    yield at,who,side,(officer['x']+walk_aside(at)-side*.06*officer['height'],GROUND+.02,officer['z']-ahead)

def flight_steps():
    t=np.arange(0,2.4,1/960)
    run=np.minimum(5.1*t*ramp(t,-.2,.5),8.8)
    way=np.array([-9.1,0,2.7])/np.hypot(9.1,2.7)
    for k in range(6):
        along=RUNNER_LANDS+RUNNER_STEP*k
        yield CUES['flight']+np.interp(along,run,t),np.array([2.5,GROUND+.02,-18.3])+way*along,1 if k%2 else -1

def far_steps():
    t=np.arange(0,8,1/480)
    walked=np.minimum(1.02*t*ramp(t,-.2,.9),5.6)
    for k in range(1,8):
        along=.714*k
        yield CUES['far_walk']+np.interp(along,walked,t),(-.55-along,GROUND+.02,-3.1-.1*along),1 if k%2 else -1

def hose_breath(g):
    t=seconds(1.75)
    pull=noise(g,len(t),260,5200)*ramp(t,0,.16)*ramp(t,.74,.5)
    push=noise(g,len(t),130,2400)*ramp(t,.86,.94)*np.exp(-2.6*np.maximum(t-.9,0))*ramp(t,1.75,1.4)
    hose=throat(pull,((690,90,1.),(1340,150,.9),(2260,240,.6)))+throat(push,((340,60,1.),(710,110,.7),(1390,190,.4)))
    valve=iron(t-.79,((1660,.5,70),(2890,.4,90)))+.6*iron(t-.02,((1240,.4,80),(2310,.3,95)))
    return .3*unit(hose)*(ramp(t,0,.1))+.25*valve

class Depths:
    def __init__(self,stage):
        self.stage=stage
        t,path=lens(stage)
        self.film=seen_from(stage,t,path,0)
        self.present=seen_from(stage,t,path,ADDED)
        self.film.splines['set']=CubicSpline([60.,100.,140.],np.zeros((3,3)))
        self.eye=self.film.splines['listener']
        self.t=FIRST+np.arange(round((LAST-FIRST)*RATE))/RATE
        grid=np.arange(round(FIRST*480),round(LAST*480)+1)/480
        self.height=np.interp(self.t,grid,self.eye(grid)[:,1])
        self.speed=np.interp(self.t,grid,np.linalg.norm(self.eye(grid,1),axis=1))
        self.dry,self.room,self.well,self.street,self.beam=(Bus() for _ in range(5))
        self.parts=steel_recording()
        self.shoes=shoe_leather()
        self.crowd=market_recording()

    def put(self,sound,at,place,level,reach=3.,wet=.4,track='set',echoes=True,bus=None):
        place=np.asarray(place,float)
        take=self.film.render(at,len(sound)/RATE+.6)
        end=place*(1,1,-1)+(0,0,2*DEAD_END)
        images=[(place,None,1.)]
        if echoes:images+=[(place,-STREET_WALL,.31),(place,STREET_WALL,.31),(end,None,.2)]
        for where,wall,strength in images:
            u,d,pan,front=take.wave(track,where,wall)
            heard=sample(sound,u-at)
            if strength<1:heard=band(heard,150,2700)
            clear=(.42+.58*ramp(front,-.8,.45))/(1+d/80)
            tone=clear*heard+(1-clear)*lowpass(heard,1100)
            gain=level*strength*reach/np.maximum(d,.6*reach)
            (bus or self.dry).add(take.start,tone*gain,pan,1.)
            if strength==1:
                near=.45*pan
                (self.room if place[1]<VAULT or track!='set' else self.well).add(
                    take.start,band(heard,70,6500)*level*wet*(reach/(d+reach))**.42,near,1.)

    def market_bed(self,view,shift,first,last,cursor,g):
        t=first+seconds(last-first)
        y=view.splines['listener'](t)[:,1]
        clock=t-first-(abs(y-3)-abs(y[0]-3))/C
        hall=self.crowd[0]
        for side,pan in ((1,-.87),(0,.87)):
            source=unit(band(hall[:,side],130,6200))
            self.street.add(first+shift,sample(source,cursor+clock),pan,.0138)
            for lo,hi,level in ((51,170,.014),(430,3500,.0052)):
                self.street.add(first+shift,noise(g,len(t),lo,hi),pan,level)
        take=view.render(first,last-first)
        early=first-2.2+seconds(last-first+2.4)
        for side,wall,level in (('west',24.5,.031),('east',-24.5,.025)):
            source=mill_sounds(self.stage,side,early,g)
            for mirror in (None,wall):
                u,d,pan,front=take.wave(side+'_pump',wall=mirror)
                heard=np.interp(u,early,source,left=0,right=0)
                if mirror:heard=.65*band(heard,107,2257)
                else:heard*=.51+.49*ramp(front,-.78,.74)
                self.street.add(first+shift,heard*(260/(d*d+49))**.595,pan,level)

    def street_voice(self,view,shift,cut,at,ref,offset,rate,level):
        source=unit(band(cut.mean(axis=1),154,6320))*signal.windows.tukey(len(cut),.31)
        take=view.render(at,len(cut)/(RATE*rate)+.4)
        u,d,pan,front=take.wave(ref,offset)
        self.street.add(at+shift,sample(source,(u-at)*rate)*(11/np.maximum(d,7))**.87,pan,level)

    def upper_street(self):
        hall,silver,aisle,traders,laugh,cloth=self.crowd
        g=np.random.default_rng(95098)
        self.market_bed(self.film,0,FIRST,104.6,0,g)
        self.street_voice(self.film,0,laugh,CUES['laugh'],'west_bell',(3.7,-.85,62.),1.013,.018)
        self.street_voice(self.film,0,traders,CUES['trader'],'east_bell',(-3.4,-.6,14.),.93,.021)
        footwork(self.film,lambda at,x,pan,level:self.street.add(at,x,pan,level*EFFECTS_GAIN))
        def life(start,x,pan,level):self.street.add(start+ADDED,x,pan,level)
        self.market_bed(self.present,ADDED,97.1,100.3,7.4,g)
        self.street_voice(self.present,ADDED,laugh,CUES['burst_voice']-ADDED,'west_bell',(6.,-1.,34.),1.05,.05)
        self.street_voice(self.present,ADDED,aisle,CUES['burst_voice']-ADDED-.5,'east_bell',(-5.,-1.,33.),1.04,.043)
        q=seconds(1.5)
        ring=sum(a*sine(hz*q)*np.exp(-q*fall) for hz,a,fall in ((703,1.,3.1),(1104,.5,4.3),(1877,.33,6.2)))*ramp(q,0,.0012)
        life(CUES['burst_bell']-ADDED,ring,-.6,.024)

    def through_the_hole(self):
        t,y,bed=self.t,self.height,self.street.sound
        share=opening(y+.4)
        climbing=t>TURN
        above=np.maximum(y-9,0)
        burst=1+1.9*climbing*ramp(y,-62,-1)
        left=np.where(climbing,(160/(above+160))**1.5*ramp(t,124.2,123.5),1.)
        lost=np.where(climbing,ramp(y,-76,-55),ramp(t,104.4,102.3))
        wide=np.where(y<0,ramp(-y,13,0),1.)
        hole=self.film.render(FIRST,LAST-FIRST).wave('set',(0,-.4,0))[2]
        out=np.zeros_like(bed)
        low,middle=(np.stack([lowpass(bed[:,i],hz) for i in range(2)],axis=1) for hz in (300,3300))
        for part,power in ((low,.62),(middle-low,.32),(bed-middle,.45)):
            part=part*(share**power*burst*left*lost)[:,None]
            centre=part.mean(axis=1)*np.sqrt(2)
            aimed=np.stack([centre*np.sqrt(.5-.5*hole),centre*np.sqrt(.5+.5*hole)],axis=1)
            out+=part*wide[:,None]+aimed*(1-wide)[:,None]
        self.dry.sound+=out
        self.well.sound+=.17*out*ramp(y,1,-9)[:,None]

    def falling_and_rising(self):
        t,g=self.t,np.random.default_rng(4141)
        rush=self.speed/522.
        gust=.073*EFFECTS_GAIN*rush*np.where(t<TURN,1.3,1.)*(1+.18*ramp(t,REJOIN,LAST))
        for i,pan in enumerate((-.84,.84)):
            for lo,hi,power in ((27,85,.48),(93,300,.29),(360,930,.148),(1110,6300,.071)):
                flutter=1+.22*sine(t*.32+i)+.17*noise(g,len(t),.76,2.1)
                self.dry.add(FIRST,gust*flutter*noise(g,len(t),lo,hi),pan,power)
        self.dry.add(FIRST,gust*noise(g,len(t),24,67),0,.49)
        for first,last,level in ((97.6,104.4,.008),(120.4,122.52,.024)):
            heights,times=crossings(self.eye,first,last)
            for i,(at,here) in enumerate(zip(times,heights)):
                pace=abs(self.eye(at,1)[1])
                gap=3.4 if here>-41 else 6.2
                q=seconds(1.5)-.5
                width=np.clip(gap/max(pace,8),.035,.26)
                body=.8*noise(g,len(q),46,210)+.52*noise(g,len(q),240,1500)
                swell=np.exp(-(q/width)**2)+.24*np.exp(-np.maximum(q,0)*9)*ramp(q,-.02,.03)
                steel=iron(q-gap/C,((87+7*i,.5,10),(231+13*i,.34,14),(577+31*i,.19,21)))
                side=.7 if i%2 else -.7
                strength=level*np.clip(pace/20,.5,2.6)**.55
                self.dry.add(at-.5,body*swell+.45*steel,side,strength)
                self.dry.add(at-.5+.031,band(body*swell,130,1300),-side,.42*strength)
                self.well.add(at-.5,body*swell+steel,.3*side,.6*strength)
        draught=noise(g,round(9*RATE),72,330)+.55*resonate(g.standard_normal(round(9*RATE)),((61,9,9.),(122,12,6.)))
        q=seconds(9)
        self.put(draught*ramp(q,0,2.3)*ramp(q,9,6.4),95.3,(0,-7,0),.015,reach=6.,wet=.5,echoes=False)

    def far_above(self):
        t,g=self.t,np.random.default_rng(80808)
        here=ramp(t,100.4,104.)*ramp(t,121.7,120.2)
        for pan in (-.8,.8):
            self.dry.add(FIRST,noise(g,len(t),70,260)*here,pan,.0017)
            self.dry.add(FIRST,noise(g,len(t),900,5200)*here,pan,.00042)
        hollow=vastness(self.height)
        slow=.7+.3*noise(g,len(t),.08,.4)
        deep=resonate(noise(g,len(t),22,140),((31,11,1.),(46.3,14,.8),(61.6,17,.5),(92.7,19,.22)))
        self.dry.add(FIRST,unit(deep)*hollow*slow,0,.02)
        for pan in (-.9,.9):self.dry.add(FIRST,noise(g,len(t),45,210)*hollow*slow,pan,.0065)
        for at,span,pan,sweep,hz in ((102.6,2.1,-.5,.32,37.1),(106.7,2.6,.6,-.3,33.4),(109.6,1.9,-.2,.42,41.2),(119.6,1.7,.4,-.5,36.1)):
            q=t-at
            swell=np.exp(-(q/span)**2)*here
            tone=.7*sine(hz*(q-.004*q*q))+.38*sine(2.02*hz*q)+.8*noise(g,len(t),24,62)
            self.dry.add(FIRST,tone*swell,np.clip(pan+sweep*q,-.9,.9),.0105)

    def water(self):
        g=np.random.default_rng(777)
        for x,y,z,period in IRON_DRIPS:
            at=101.5+g.uniform(0,period)
            while at<121.4:
                if self.eye(at)[1]<y+14 or y>VAULT:
                    self.put(drip('iron',g)*g.uniform(.72,1.),at,(x,y,z),.034,reach=3.,wet=.33)
                at+=period*g.uniform(.86,1.17)
        voices=[drip('pool',g)*force for force in .06+.94*chance(np.arange(DROPS)+4100)**3.5]
        for at,k,place,height in falling_drops(102.6,121.4):
            away=np.linalg.norm(self.eye(at)-place)
            if away<26:self.put(voices[k],at,place,.085*np.sqrt(height/12)*ramp(away,26,9),reach=3.,wet=.24,echoes=away<13)

    def lamps(self):
        g=np.random.default_rng(5050)
        fail,stutter=CUES['lamp_fails'],CUES['lamp_stutter']
        t=99.6+seconds(3.4)
        lit=ramp(t,99.6,100.5)*ramp(t,fail+.02,fail)*(1-.8*ramp(t,stutter,stutter+.04)*ramp(t,stutter+.18,stutter+.12))
        end=t-fail
        sound=.55*mains(t)*lit*(1+.5*ramp(t,stutter,stutter+.02))
        sound+=iron(end,((1870,.6,24),(3120,.42,31),(790,.3,19)))+.42*noise(g,len(t),1800,8000)*decay(end,.001,60)
        self.put(sound,99.6,PLACES['bulkhead'],.034,reach=5.,wet=.4)
        t=105.9+seconds(4.6)
        level=tube_level(t)
        starts=np.array([*CUES['tube_tries'],CUES['tube_catches']])
        ticks=sum(iron(t-at,((2350,.5,46),(4100,.33,61),(1210,.3,40))) for at in starts)
        restless=1+.16*np.sign(noise(g,len(t),4,29))
        self.put(.5*mains(t)*level*restless+4.2*ticks,105.9,PLACES['tube'],.0155,reach=3.,wet=.34)

    def fire(self):
        g=np.random.default_rng(451)
        t=seconds(13.5)
        gusts=np.clip(1+.55*noise(g,len(t),.7,5.5)+.3*noise(g,len(t),7,16),.12,3)
        roar=(.8*noise(g,len(t),48,190)+.46*noise(g,len(t),210,760))*gusts+.1*noise(g,len(t),1400,5200)*gusts**2
        drum=resonate(noise(g,len(t),60,1500),((183,14,2.4),(411,18,1.7)))*gusts
        snaps=np.zeros_like(t)
        for at in np.cumsum(g.exponential(.15,86)):
            i=round(at*RATE)
            q=seconds(.05)[:max(0,len(t)-i)]
            snaps[i:i+len(q)]+=g.exponential(.55)*g.standard_normal(len(q))*np.exp(-q*g.uniform(260,900))
        sound=.34*roar+.2*drum+.9*band(snaps,900,9000)
        self.put(sound*ramp(t,0,1.4)*ramp(t,13.5,11.),102.4,PLACES['barrel'],.044,reach=3.,wet=.17)

    def steel(self):
        g=np.random.default_rng(1927)
        self.put(groan(self.parts,g,1.9,71.),CUES['train_creaks'],PLACES['train'],.011,reach=8.,wet=.6)
        self.put(groan(self.parts,g,3.6,46.),CUES['groan'],PLACES['machine'],.0055,reach=280.,wet=1.3)
        self.put(groan(self.parts,g,3.1,39.),CUES['answer'],PLACES['beam_shaft'],.0085,reach=220.,wet=1.2)
        t=seconds(18.6)
        breath=.55+.45*noise(g,len(t),.09,.5)
        source=noise(g,len(t),40,900)
        moan=resonate(source,((49,13,4.6),(97.5,16,3.4),(147,19,2.2),(233,21,1.2)))+.2*noise(g,len(t),130,620)
        self.put(moan*breath*ramp(t,0,4)*ramp(t,18.6,17.),103.,PLACES['well'],.024,reach=230.,wet=.7,echoes=False)

    def small_life(self):
        g=np.random.default_rng(626)
        start,struck=CUES['runs'],CUES['sheet']
        a,b=np.array([3.3,GROUND+.07,-44.3]),np.array([-2.6,GROUND+.07,-41.25])
        for first,last,here,there in ((start,start+.42,0,.42),(start+.66,struck,.42,1.)):
            for at in np.arange(first,last,.054):
                along=here+(there-here)*(at-first)/(last-first)
                claw=drip('iron',g)*.3+.7*drip('pool',g)*g.uniform(.2,.7)
                claw+=.6*noise(g,len(claw),1700,7600)*np.exp(-seconds(.42)*170)
                self.put(claw,at+g.uniform(-.008,.008),a+(b-a)*along,.042*g.uniform(.6,1.),reach=3.,wet=.24,echoes=False)
        self.put(loose_sheet(self.parts,g),struck,PLACES['sheet'],.19,reach=3.,wet=.42)

    def people(self):
        g=np.random.default_rng(313)
        self.put(cough(g),CUES['cough'],PLACES['hunched'],.15,reach=3.,wet=.13)
        x,y,z=PLACES['doorway']
        for i in range(2):
            self.put(wet_step(self.shoes,1,i,1-2*i,g,.3),CUES['step_back']+.04+.27*i,(x-.3*i,GROUND+.1,z),.036,reach=3.,wet=.3)
        shut=CUES['door_shuts']
        self.put(door(self.parts,g,.48),shut-.48,PLACES['doorway'],.13,reach=3.,wet=.42)
        self.put(whispered_word(g),CUES['whisper'],PLACES['whisper'],.13,reach=3.,wet=.34)
        fall=CUES['shutter_shuts']-CUES['shutter_falls']
        self.put(rail_shutter(self.parts,g,fall),CUES['shutter_falls'],PLACES['slit'],.115,reach=3.,wet=.4)
        for k,(at,place,side) in enumerate(far_steps()):
            self.put(wet_step(self.shoes,1,k,side,g,.4),at,place,.075,reach=3.,wet=.4)
        for k,(at,place,side) in enumerate(flight_steps()):
            self.put(wet_step(self.shoes,1,k,side,g,.85),at,place,.046,reach=3.,wet=.33)

    def searchlight(self):
        g=np.random.default_rng(1313)
        near,leaves=CUES['craft_near'],CUES['craft_leaves']
        t=np.arange(107*120,125*120)/120
        track=np.stack([2.35+0*t,GROUND+27+38*ramp(t,leaves,leaves+4),
                        -12.4+58*ramp(t,near,near-3.2)+46*ramp(t,leaves,leaves+4.6)],axis=1)
        self.film.splines['craft']=CubicSpline(t,track)
        self.film.splines['search']=CubicSpline(t,search_lamp(t))
        q=seconds(9.9)
        at=109.4+q
        throb=1+.34*sine(6.1*q+.2*sine(.31*q))
        rotor=36.71*q+.05*sine(.53*q)
        drive=sine(rotor)+.72*sine(1.985*rotor)+.47*sine(3.02*rotor)+.27*sine(4.96*rotor+.2*sine(6.1*q))+.13*sine(7.1*rotor)
        ground=.8*noise(g,len(q),27,110)
        loose=noise(g,len(q),170,760)*(.35+.65*ramp(at,CUES['lamp_lowers'],CUES['strike']))
        here=ramp(at,109.4,near)*ramp(at,leaves+1.4,leaves)
        self.put((drive+ground)*throb*here+.2*loose*throb*here,109.4,(0,0,0),.046,reach=21.,wet=.22,track='craft',echoes=False)
        for first,last,pitch in ((CUES['lamp_lowers'],CUES['caught']-.4,214),(CUES['lamp_rises'],CUES['lamp_rises']+2.1,247)):
            q=seconds(last-first)
            motor=.6*sine(pitch*q)+.4*sine(2.02*pitch*q)+.21*sine(5.1*pitch*q+.3*sine(3*q))
            pawl=np.maximum(0,sine(13.7*q))**24*noise(g,len(q),900,5200)
            self.put((.5*motor+1.3*pawl)*ramp(q,0,.16)*ramp(q,q[-1],q[-1]-.12),first,(0,0,0),.0165,reach=6.,wet=.4,track='search',echoes=False)
        strike=CUES['strike']
        self.put(lamp_strike(g),strike,search_lamp(np.array([strike]))[0],.24,reach=6.,wet=.5)
        q=seconds(CUES['beam_leaves']+.5-strike)
        at=strike+q
        grid=strike+np.arange(round(480*q[-1])+2)/480
        glare=np.interp(at,grid,beam_on_lens(grid,self.eye(grid)))
        self.glare=np.interp(self.t,at,glare,left=0,right=0)
        sizzle=noise(g,len(q),2300,8800)*np.maximum(0,sine(100*q))
        burning=ramp(q,.05,.4)*ramp(q,q[-1],q[-1]-.5)
        self.put(((.17+2.3*glare)*mains(at)+(.05+1.7*glare)*sizzle)*burning,strike,(0,0,0),.036,reach=9.,wet=.22,track='search',echoes=False,bus=self.beam)

    def patrol(self):
        g=np.random.default_rng(9090)
        count=[0,0]
        for at,who,side,place in sorted(patrol_steps(112.4,119.6),key=lambda step:step[0]):
            step=wet_step(self.shoes,who,count[who],side,g,.62)
            count[who]+=1
            self.put(step,at,place,.138 if who==0 else .118,reach=3.,wet=.36)
        for sound,cue,officer,height,middle,level in ((radio_burst(self.crowd[2],g),'radio',PATROL[0],1.45,.6,.082),
                                                      (hose_breath(g),'breath',PATROL[0],1.62,.8,.075)):
            ahead=officer['pace']*(CUES[cue]+middle-PATROL_EPOCH)
            self.put(sound,CUES[cue],(officer['x'],GROUND+height,officer['z']-ahead),level,reach=3.,wet=.3)

    def onward(self):
        def send(start,x,pan,level):self.dry.add(start+ADDED,x,pan,level*EFFECTS_GAIN)
        ascent(self.present,send)

    def render(self):
        for layer in (self.upper_street,self.through_the_hole,self.falling_and_rising,self.far_above,self.water,
                      self.lamps,self.fire,self.steel,self.small_life,self.people,self.searchlight,self.patrol,self.onward):
            layer()
        depth=ramp(self.height,-62,-90)[:,None]
        wet=.9*convolve(self.room.sound,dead_room())*(.1+.9*depth)+.8*convolve(self.well.sound,brick_well())
        wet+=.6*convolve(self.room.sound,far_pillars())*(.3+.7*vastness(self.height))[:,None]*depth
        out=(self.dry.sound+wet)*(1-.55*self.glare)[:,None]+self.beam.sound
        return np.stack([band(out[:,i],23,16300) for i in range(2)],axis=1)

def save(path,x):
    if not np.isfinite(x).all() or np.max(abs(x))>=1:raise ValueError('The underworld stem clips')
    packed=np.round(x*8388607).astype('<i4').reshape(-1,1).view('u1')[:,:3]
    temporary=path.with_suffix('.part')
    with wave.open(str(temporary),'wb') as out:
        out.setnchannels(2)
        out.setsampwidth(3)
        out.setframerate(RATE)
        out.writeframes(packed.tobytes())
    temporary.replace(path)

if __name__=='__main__':
    folder=ROOT/os.environ.get('MERIDIAN_AUDIO','output/audio')
    folder.mkdir(exist_ok=True,parents=True)
    stem=Depths(Stage()).render()
    save(folder/'depths-effects.wav',stem)
    print(folder/'depths-effects.wav',f'{FIRST:g} to {LAST:g} s','peak',np.max(abs(stem)))
