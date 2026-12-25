from io import BytesIO
from pathlib import Path
import subprocess as sp
import numpy as np
from scipy.interpolate import CubicSpline
from scipy import signal

RATE=48000
C=343.
ROOT=Path(__file__).absolute().parents[1]
def ramp(t,l,h):
    v=np.clip((t-l)/(h-l),0,1)
    return v*v*(3-2*v)
def sine(p):
    return np.sin(2*np.pi*p)
def band(samples,lo,hi):
    return signal.sosfilt(signal.butter(2,[lo,hi],fs=RATE,btype='bandpass',output='sos'),samples)
def unit(x):
    return x/max(1e-10,np.sqrt(np.mean(x*x)))

class Stage:
    hull_axes=('beam','up','keel')
    market=('west_pump','east_pump','west_bell','east_bell')
    port=('upper_port','upper_starboard','upper_freight')
    lifts=('west_lift','east_lift','walk','west_station','east_station')
    passes=('lower_west','lower_east','climb_cab','merge_cab','west_local','east_local')
    tracks=(('listener','right','forward','port','starboard','courier','tug','overtake','carrier')
            +hull_axes+market+('west_crank','east_crank','condenser')+port+lifts+passes+('door_leaf','vane','freight_car','permit_gate','scanner','barrow','scales','loadbed'))
    def __init__(self):
        exe=ROOT/'build/meridian.exe'
        if not exe.exists() or exe.stat().st_mtime<max((ROOT/p).stat().st_mtime for p in
           ['camera/path.h','src/main.cpp','src/world.h','src/shared.h','src/fleet.h','src/port_motion.h','src/nightliner_lines.h','src/lift_track.h','src/localfleet.h',
            'src/express.h','src/commuters.h','src/carrier.h','src/carrier_layout.h','src/carrier_wells.h','src/carrier_keel.h','src/freight_track.h','src/patrol.h','src/barrow.h','src/trading.h',
            'src/crowd.h','src/wardrobe.h','src/paving.h','src/station.h']):
            raise RuntimeError('Build the renderer before exporting the acoustic paths')
        data=np.loadtxt(BytesIO(sp.check_output([exe,'--acoustics'])),delimiter=',')
        if data.shape!=(92*120+1,1+3*len(self.tracks)) or data[0,0]!=29 or data[-1,0]!=121:
            raise ValueError('Unexpected acoustic track layout. Rebuild the renderer')
        self.impacts=np.loadtxt(BytesIO(sp.check_output([exe,'--impacts'])))
        if self.impacts.shape!=(15,) or not np.all(np.diff(self.impacts)>0):
            raise ValueError('Condenser cue order changed')
        self.time=data[:,0]
        self.data=data[:,1:].reshape(-1,len(self.tracks),3)
        if not np.all(np.isfinite(data)) or np.max(np.abs(np.diff(self.time)-1/120))>1.e-6:
            raise ValueError('Damaged acoustic tracks')
        self.splines={k:CubicSpline(self.time,self.data[:,i]) for i,k in enumerate(self.tracks)}
    def render(self,start,duration):
        return StageTime(self,start,duration)

class StageTime:
    def __init__(self,source,start,duration):
        self.start=start
        self.t=start+np.arange(round(duration*RATE))/RATE
        self.grid=np.linspace(start,start+duration,round(duration*480)+1)
        self.s=source.splines.copy()
        self.eye=self.s['listener'](self.grid)
        self.right=self.s['right'](self.grid)
        self.forward=self.s['forward'](self.grid)
    def interpolate(self,data):
        return CubicSpline(self.grid,data)(self.t)
    def wave(self,name,offset=(0,0,0),wall=None,c=C):
        source=self.s[name]
        if name=='carrier' and any(offset):
            times=source.x
            centres=source(times)
            for component,axis in zip(offset,Stage.hull_axes):
                centres+=component*self.s[axis](times)
            source=CubicSpline(times,centres)
            offset=(0,0,0)
        time=self.grid.copy()
        for _ in range(6):
            q=source(time)+offset
            v=source(time,1)
            if wall is not None:
                q[:,0]=2*wall-q[:,0]
                v[:,0]*=-1
            r=q-self.eye
            distance=np.maximum(.1,np.linalg.norm(r,axis=1))
            radial=np.sum(v*r,axis=1)/distance
            delay=(time-self.grid)*c+distance
            time-=delay/np.maximum(c+radial,45.)
        if np.max(np.abs(delay))>.002 or time.min()<source.x[0] or time.max()>source.x[-1]:
            raise ValueError(f'No valid acoustic path for {name} at {self.start} s')
        normal=r/distance[:,None]
        right=np.sum(self.right*normal,axis=1)
        ahead=np.sum(self.forward*normal,axis=1)
        return tuple(self.interpolate(x) for x in (time,distance,right,ahead))

def ferry(stage,send):
    g=np.random.default_rng(6763)
    take=stage.render(35.55,5.35)
    t=take.t
    for name,tune in [('port',1),('starboard',1.012)]:
        u,d,pan,facing=take.wave(name)
        q=u-37.9
        phi=tune*(53.81*q+.171*q*q)+.033*sine(q*3.6)
        air=unit(band(g.standard_normal(len(t)),94,715))
        grit=unit(band(g.standard_normal(len(t)),930,2940))
        rumble=unit(band(g.standard_normal(len(t)),31,88))
        core=.47*sine(phi)+.216*sine(2*phi)+.085*sine(4*phi+.18*sine(q*6))
        teeth=.067*sine(8.023*phi+.37*sine(2.26*q))+.041*sine(11.04*phi)
        env=np.minimum(1.37,(265/d)**2.12)*ramp(t,35.55,36.64)*ramp(t,40.90,39.39)
        lift=np.exp(-((q+.62)/.51)**2)
        whine=.119*sine(6.41*phi+.075*sine(q*3.1))+.066*sine(12.81*phi)
        signal=(core+teeth+.33*air+.41*rumble+.109*grit+.035*sine(13.13*phi)
                +lift*(whine+.21*air+.095*grit))*env
        send(take.start,signal,np.clip(pan*1.12,-.91,.91),.211)
        send(take.start+.221,band(signal,103,1560),-pan*.63,.024)
        send(take.start+.385,band(signal,60,650),pan*.43,.012)
    hit=unit(band(g.standard_normal(len(t)),43,176))
    hiss=unit(band(g.standard_normal(len(t)),680,2650))
    wake=np.exp(-((t-38.34)/.29)**2)
    send(take.start,(hit+.17*hiss)*wake,.31,.095)


def local_motors():
    raw=sp.check_output([ROOT/'build/meridian.exe','--commuters'])
    table=np.loadtxt(BytesIO(raw),delimiter=',',ndmin=2)
    if table.shape[1]!=7+541*3 or not np.isfinite(table).all():
        raise ValueError('Bad vehicle path export')
    paths=table[:,7:].reshape(-1,541,3)
    if np.max(np.linalg.norm(np.diff(paths,axis=1),axis=2))*120>=C:
        raise ValueError('Discontinuous or supersonic vehicle')
    if len(np.unique(table[:,:3],axis=0))!=len(table):
        raise ValueError('Duplicate vehicle sound')
    for row,p in zip(table,paths):
        level,lane,ident,tick,model=map(int,row[:5])
        key=((level+10)*4+lane)*146+ident
        curve=CubicSpline((tick+np.arange(-360,181))/120,p)
        yield key,tick/120,model,row[5],row[6],curve

def traffic(stage,send):
    for key,beat,model,trim,scale,path in local_motors():
        heavy=model in (1,5)
        g=np.random.default_rng(key+45119)
        velocity=path(beat,1)
        speed=np.linalg.norm(velocity-stage.splines['listener'](beat,1))
        half=np.clip((143 if heavy else 106)/max(speed,1),.29,1.31)
        take=stage.render(beat-half,2*half)
        take.s['local']=path
        t=take.t
        fade=ramp(np.abs(t-beat)/half,1,.54)
        root=(143,79,181,96,124,62)[model]*(.83+.28*trim)*(1.23/scale)**.62
        level=(.088,.087,.07,.084,.062,.083)[model]*(.81+.35*trim)
        samples=np.arange(round((2*half+1.54)*RATE))/RATE+take.start-1.54
        n=len(samples)
        def noise(lo,hi):
            return unit(band(g.standard_normal(n),lo,hi))
        a=samples-beat
        flutter=.017*sine((1.68+trim)*a+.51*trim)+.005*noise(4,17)
        shaft=np.cumsum(1+flutter)*root/RATE+trim
        flywheel=.23*sine(shaft)+.15*sine(shaft*2.013)+.088*sine(shaft*3.94)
        vanes=.097*sine(shaft*(6.01 if heavy else 4.093)+flutter*4)
        vent=noise(68 if heavy else 192,419 if heavy else 1040)
        thin=noise(710 if heavy else 1260,2290 if heavy else 4340)
        rotor=noise(root*3.8,root*4.3)
        tone=flywheel+vanes+.078*rotor+.127*vent
        if heavy:
            tone+=.155*sine(.503*shaft)+.073*noise(41,104)+.104*sine(2.84*shaft)
        elif model==0:
            tone+=.098*sine(shaft*6.37+.047*sine(a*8.01))+.074*sine(shaft*6.41)
        elif model==3:
            tone+=.127*sine(shaft*.514)+.091*sine(shaft*1.092)+.065*noise(310,335)
        else:
            tone+=.059*sine(shaft*(8.1+.73*trim)+.11*sine(a*12.3))
        wash=(.25*vent+.131*thin)*(.84+.16*sine(shaft*.12+trim))
        for wall in (None,-48.5,50.5):
            u,d,pan,front=take.wave('local',wall=wall)
            if u.min()<samples[0]:
                raise ValueError('Missing commuter sound preroll')
            colour=ramp(front,-.77,.67)
            near=ramp(d,41,5)
            body=np.interp(u,samples,tone)
            body+=np.interp(u,samples,wash)*(.26+.53*colour+.48*near)
            if wall is None:
                washby=unit(band(g.standard_normal(len(t)),42,196))
                body+=near*.237*washby
                stop=band(body,48,743)
                body=.62*(1-colour)*stop+(.5+.5*colour)*body
            else:
                body=band(body,112,1850)*.53
            gain=((152 if heavy else 88)/(d*d+30))**.595
            send(take.start,body*fade*gain,np.clip(pan*1.12,-.97,.97),level)


def moving_engine(stage,send,identity,start,span,hz,level,radius,seed):
    g=np.random.default_rng(seed)
    take=stage.render(start,span)
    t=take.t
    shape=ramp(t,start,start+.52)*ramp(t,start+span,start+span-.69)
    muted=identity=='tug'
    overtaking=identity=='overtake'
    rough=.36 if muted else .19
    origin=start-2.25
    n=round((span+4.5)*RATE)
    samples=np.arange(n)/RATE+origin
    duct=unit(band(g.standard_normal(n),64 if muted else 154,541 if muted else 993))
    wind=unit(band(g.standard_normal(n),771 if muted else 1350,2700 if muted else 5000))
    blade=unit(band(g.standard_normal(n),hz*3.86,hz*4.34))
    weave=unit(band(g.standard_normal(n),3.7,13.4))
    throttle=1+.012*weave+.043*sine((samples-start)*.423)
    if overtaking:
        throttle+=.29*ramp(samples,57.02,58.95)-.19*ramp(samples,59.15,59.85)
    if muted:
        throttle-=.17*ramp(samples,72.3,73.8)
    key=np.cumsum(throttle)*hz/RATE
    core=.32*sine(key)+.17*sine(key*2.013)+.113*sine(key*3.98)
    drive=.063*sine(key*6.015+.086*sine(13*samples))+.047*sine(key*11.01+.047*weave)
    machine=core+drive+.087*blade+rough*duct
    air=(.13*wind+.19*duct)*(.77+.085*sine(.093*key))
    if muted:
        for beat in (72.249,72.418,72.673,72.78,72.928,73.053,73.312):
            elapsed=np.maximum(0,samples-beat)
            excitation=ramp(elapsed,0,.0013)*g.uniform(.64,1.3)
            clank=sum(sine(elapsed*h*(1+g.uniform(-.01,.01)))*np.exp(-decay*elapsed)
                      for h,decay in [(352,17),(572,24),(1181,17),(2168,43)])
            machine+=excitation*(.124*clank+.27*wind*np.exp(-78*elapsed))
        machine+=.16*sine(.502*key+.04*sine(2.71*samples))
        air*=.75
    elif overtaking:
        position=stage.splines['vane'](samples)[:,:2]
        travel=np.clip((position-position.min(axis=0))/np.ptp(position,axis=0),0,1)
        change=travel.mean(axis=1)
        rotor=np.cumsum(throttle*(1-.054*change))*hz/RATE
        machine=.69*machine+.153*sine(rotor*1.98)+.083*sine(rotor*3.1)
        machine+=change*(.13*sine(rotor*4.07)+.052*sine(key*7.31+.041*weave))
        air*=.51+.64*change
        for j,opening in enumerate(travel.T):
            flow=unit(band(g.standard_normal(n),1278+j*426,2041+j*490))
            air+=.092*flow*opening**2
            q=samples-samples[np.argmax(opening)]
            seat=sine((426+64*j)*q)+.35*sine((902+121*j)*q)+.34*wind
            machine+=.144*seat*ramp(q,0,.0016)*np.exp(-np.maximum(q,0)*26)
    else:
        valve=ramp(samples,55.55,55.72)*ramp(samples,56.31,55.84)
        rotor=np.cumsum(throttle*(1-.21*ramp(samples,55.8,56.19)))*hz/RATE
        machine+=.18*sine(rotor*1.57)+.049*sine(rotor*9.15+.035*weave)
        air+=.183*valve*wind
    for wall in [None,-48.5,50.5]:
        u,d,pan,ahead=take.wave(identity,wall=wall)
        direct=np.interp(u,samples,machine)
        spray=np.interp(u,samples,air)
        directional=.29+.71*ramp(ahead,-.86,.42)
        attenuation=((radius**2+20)/(d*d+20))**.506
        pulse=direct+spray*(.61+directional)
        if wall is None:
            load=unit(band(g.standard_normal(len(t)),35 if muted else 47,178))
            pulse+=load*.39*ramp(d,31,5)
            tone=band(pulse,26,681)
            pulse=tone*(1-directional)*.58+pulse*(.47+.53*directional)
            stereo=np.clip(pan*1.14,-.94,.94)
            send(start,pulse*shape*attenuation,stereo,level)
        else:
            reflected=band(pulse,94,2490)
            send(start,reflected*shape*attenuation,pan*.89,level*.74)

def gallery(stage,send):
    g=np.random.default_rng(945)
    take=stage.render(44.2,6)
    t=take.t
    ledge=take.interpolate(take.eye[:,1])
    u,d,pan,facing=take.wave('door_leaf')
    target=stage.splines['door_leaf']
    at=target(u)[:,2]
    open_fraction=np.clip((at-target(45)[2])/(target(48)[2]-target(45)[2]),0,1)
    rate=np.clip(target(u,1)[:,2]/3.24,0,1)
    floor=ramp(ledge,1680.6,1682.2)
    room=ramp(t,44.2,46.25)*floor*ramp(t,48.69,47.61)
    close=room*(10/np.maximum(d,7))**.81
    door=unit(band(g.standard_normal(len(t)),364,2190))
    rail=unit(band(g.standard_normal(len(t)),78,326))
    high=unit(band(g.standard_normal(len(t)),1960,5650))
    roomtone=rail+.41*door
    send(take.start,roomtone*room,pan*.88,.009)
    for j,f in enumerate((657.26,493.88)):
        q=np.maximum(u-(46.39+j*.215),0)
        bell=(sine(f*q)+.228*sine(2.004*f*q)+.116*sine(3.21*f*q))*np.exp(-5*q)*ramp(q,0,.005)
        send(take.start,bell*close,pan,.057 if j==0 else .071)
        send(take.start+.088,bell*room,-.51,.007)
    motor_phase=np.cumsum(109+79*rate)/RATE
    servo=(sine(motor_phase)+.27*sine(2.02*motor_phase)+.11*sine(4.99*motor_phase))
    glide=(.418*servo+.214*door+.35*rail+.065*high)*rate
    motion=np.flatnonzero(rate>.027)
    if not len(motion):raise ValueError('Gallery lift did not open')
    for index,force in [(motion[0],.83),(motion[-1],1.28)]:
        q=t-t[index]
        tail=ramp(q,0,.002)*np.exp(-np.maximum(q,0)*26)
        glide+=(rail+.27*door+.58*sine(188*q)+.46*sine(510*q))*tail*force
    send(take.start,glide*close,pan,.023)
    source=field_recording('concourse','2624abcaa11b01c859ab818fa53134f4e11e5bc674cebf9dd6b565405f56be35')
    sound=unit(band(source.mean(axis=1),147,5120))*signal.windows.tukey(len(source),.28)
    voices=np.interp((u-44.51)*RATE,np.arange(len(sound)),sound,left=0,right=0)
    occluded=band(voices,138,915)
    mix=.29+.71*open_fraction
    send(take.start,(voices*mix+.87*occluded*(1-mix))*close,.73*pan+.21,.032)
    launch=ramp(t,47.61,48.46)*ramp(t,50.2,48.96)
    joint=np.exp(-((ledge-1681.66)/.804)**2)
    send(take.start,(door+.4*roomtone)*launch+(.29*high+.74*rail)*joint,.82,.016)

def carrier(stage,send):
    g=np.random.default_rng(9177)
    a=stage.render(58.75,12.5)
    t=a.t
    centres=a.s['carrier'](a.grid)
    dx,dy,dz=(np.sum((a.eye-centres)*a.s[axis](a.grid),axis=1) for axis in Stage.hull_axes)
    long=a.interpolate(dz)
    gap=a.interpolate(-dy)
    across=a.interpolate(dx)
    body=ramp(long,-406,-351)*ramp(long,437,399)
    swell=ramp(t,58.75,61.64)*ramp(t,68.58,68.06)
    env=(.31*swell+.69*body)*np.clip(35/gap,.72,1.36)
    air=unit(band(g.standard_normal(len(t)),24,47))
    flutter=unit(band(g.standard_normal(len(t)),.97,5.1))
    motor=31.58*(t-61.63)+.113*sine(.73*t)+.019*flutter
    pulse=.62*sine(motor)+.27*sine(1.988*motor)+.31*sine(1.065*motor+.33)+.49*air
    send(a.start,pulse*env,0,.109)
    for j,(freq,when,side) in enumerate([(78,61.97,-.36),(103,64.62,.47),(158,66.84,-.64)]):
        x=np.maximum(t-when,0)
        load=ramp(x,0,.15)*ramp(x,1.98,.65)
        cycle=freq*(x+.021*x*x+.057*sine(.67*x))+.015*flutter
        scrape=unit(band(g.standard_normal(len(t)),freq*3.14,freq*3.25))
        steel=.55*sine(cycle)+.26*sine(2.391*cycle+.17*sine(2.16*x))+.17*scrape
        steel+=.11*sine(5.045*cycle+.17*sine(1.69*x))+.071*sine(7.5*cycle)
        send(a.start,load*steel,side,.049+j*.009)
    for sign in (-1,1):
        p=np.clip((sign*11-across)/np.maximum(9,gap-17),-.87,.87)
        panel=unit(band(g.standard_normal(len(t)),44,175))
        comb=unit(band(g.standard_normal(len(t)),207,491))
        shaft=unit(band(g.standard_normal(len(t)),621,2210))
        vents=.36+.64*np.cos(np.pi*(long/34+.15*sign))**8
        detail=panel*.57+.39*comb*vents+.17*shaft*vents*ramp(gap,43,20)
        send(a.start,detail*env,p,.091)
        send(a.start+.175,band(detail*env,112,1060),-p,.015)
    for i,local in enumerate((-365,-301,-187,-81,-47,39,113,179,248,292,327,381)):
        direction=(-1 if i%2 else 1)
        u,d,p,yaw=a.wave('carrier',offset=(9*direction,-13,local))
        f=g.uniform(65,118)
        dist=(18/np.maximum(d,12))**1.46
        distance=dist*ramp(t,59.,61.)*ramp(t,69.27,68.11)
        phase=f*(u-65)+.037*sine(6.6*u)
        coupling=(sine(phase)+.61*sine(phase*3.98)+.39*sine(phase*7.016))
        hiss=unit(band(g.standard_normal(len(t)),380+i*32,1960))
        box=unit(band(g.standard_normal(len(t)),f*.77,f*1.28))
        vane=.7+.3*sine(9.71*u+.016*sine(5*u))
        send(a.start,(.51*coupling+.68*box+.37*vane*hiss)*distance,p*.93,.039)
    for sign in (-1,1):
        u,d,p,yaw=a.wave('carrier',offset=(sign*17,1,359))
        fan=(u-65)*(49.41+.97*sign)+.14*sine(.57*u)
        core=.47*sine(fan)+.32*sine(2.06*fan)+.17*sine(5.96*fan)
        rush=unit(band(g.standard_normal(len(t)),76,471))
        teeth=unit(band(g.standard_normal(len(t)),864,1630))
        rise=ramp(t,64.56,67.43)*ramp(t,70.99,68.33)
        drive=rise*(37/np.maximum(d,31))**.79*(core+.47*rush+.165*teeth)
        send(a.start,drive,p,.104)
        send(a.start+.273,band(drive,78,1741),-sign*.87,.039)

def mill_sounds(stage,side,t,g):
    motion=stage.splines[side+'_crank'](t)
    theta=motion[:,0]
    blades=int(round(motion[0,1]))
    pin=theta/np.pi
    passage=.5*pin*blades
    wind=unit(band(g.standard_normal(len(t)),49,271))
    suction=unit(band(g.standard_normal(len(t)),361,1211))
    reed=unit(band(g.standard_normal(len(t)),1640,5940))
    tick=unit(band(g.standard_normal(len(t)),185,2380))
    pressure=(.8+.21*np.cos(theta)+.104*sine(.5*pin*3))
    air=(.434*wind+.101*suction)*pressure*(1+.143*sine(passage))
    motor=.26*sine(6*passage)+.14*sine(12*passage)+.056*sine(17*passage)
    audio=air+motor*(.73+.16*np.cos(theta))
    modes=([(86,9),(209.6,13),(515,17),(1421,25),(1607,69)] if side=='west'
           else [(64,12),(147,17),(249,10),(561,21),(1230,42)])
    for i in np.flatnonzero(np.diff(np.floor(pin)))+1:
        end=min(len(t),i+int(.78*RATE))
        u=t[i:end]-t[i]
        odd=int(round(pin[i]))%2
        duty=(.74 if odd else 1.21)*g.uniform(.81,1.14)
        modesum=sum(sine(hz*u)*np.exp(-decay*u) for hz,decay in modes)
        metal=(modesum+1.91*tick[i:end]*np.exp(-63*u))*ramp(u,0,.0013)
        valve=u-(.063 if odd else .039)
        relief=reed[i:end]*ramp(valve,0,.036)*np.exp(-9*np.maximum(0,valve))
        audio[i:end]+=duty*(.773*metal+.31*relief)
    return audio


def close_steps(stage):
    contacts=np.loadtxt(BytesIO(sp.check_output([ROOT/'build/meridian.exe','--footfalls'])),delimiter=',')
    if contacts.ndim!=2 or contacts.shape[1]!=8 or not np.isfinite(contacts).all():
        raise ValueError('Malformed foot contact events')
    start,ident,side,x,z,speed,h,wet=contacts.T
    if np.any((wet<0)|(wet>1)|(start<82)|(start>=99)|(speed<=0)|(abs(side)!=1)):
        raise ValueError('Unexpected market footfall')
    foot=np.stack([x,np.zeros_like(x),z],axis=1)
    eye=stage.splines['listener']
    close=np.linalg.norm(foot-eye(start),axis=1)<25
    foot=foot[close]
    start=start[close]
    heard=start.copy()
    for _ in range(7):
        delta=foot-eye(heard)
        d=np.linalg.norm(delta,axis=1)
        heard=start+d/C
    if np.max(abs(np.linalg.norm(foot-eye(heard),axis=1)-d))>.001:
        raise ValueError('Heel-strike arrival did not converge')
    pan=np.sum(stage.splines['right'](heard)*delta,axis=1)/d
    return np.column_stack((contacts[close],heard,d,pan))[d<19]

def footwork(stage,send):
    g=np.random.default_rng(5916)
    q=np.arange(int(.29*RATE))/RATE
    for start,ident,side,x,z,speed,height,wet,heard,d,pan in close_steps(stage):
        shoe=np.random.default_rng(int(ident)+394)
        hard=shoe.uniform(.13,1.)
        mass=(height/1.76)**2*shoe.uniform(.63,1.31)
        pitch=shoe.uniform(.9,1.16)*(1+.024*side)*g.uniform(.97,1.03)
        tap=g.standard_normal(len(q))
        grit=unit(band(tap,950,6130))
        mid=unit(band(tap,245,1560))
        low=unit(band(tap,78,294))
        ring=sum(a*sine(hz*pitch*q)*np.exp(-q*r) for hz,a,r in
                 [(113,.67,28),(249,.46,61),(514,.33,71),(912,.13,103)])
        tick=(mid*.84+grit*(1-.46*wet)*hard)*np.exp(-q*112)
        heel=(tick+ring+.49*low*np.exp(-q*46))*ramp(q,0,.0013)
        delay=g.uniform(.038,.073)*np.clip(1.13/speed,.75,1.16)
        p=q-delay
        sole=ramp(p,0,.006)*np.exp(-np.maximum(p,0)*45)
        heel+=sole*(.37*low+.28*mid+.199*grit*hard)
        heel+=wet*(.21*grit+.18*mid)*ramp(p,-.014,.016)*ramp(p,.163,.019)
        heel*=ramp(q,.29,.221)
        falloff=ramp(d,19.,10.1)*(9./d)**1.64
        send(heard,heel,pan,.0119*mass*falloff*ramp(speed,.06,1.08))

def field_recording(name,pcm_hash):
    from hashlib import sha256
    file=ROOT/'assets/field'/(name+'.flac')
    pcm=sp.check_output(['ffmpeg','-v','error','-xerror','-i',file,'-f','s24le','-'])
    if sha256(pcm).hexdigest()!=pcm_hash:
        raise ValueError(f'Unexpected stereo field samples in {file}')
    packed=np.zeros((len(pcm)//3,4),dtype='u1')
    packed[:,1:]=np.frombuffer(pcm,'u1').reshape(-1,3)
    samples=packed.view('<i4').reshape(-1,2).astype('float32')*(1/2147483648.)
    return samples

def steel_recording():
    source=field_recording('ship-steel','9352a52ef22565ea03a6f042a5bc123b69744d1e6a6b98ef4c3663d3054631a0')
    return np.split(source,[round(s*RATE) for s in (8.6,11.5,13.52)])

def market_recording():
    samples=field_recording('arcade','081324dbc99e461c6a32db178402ec7dc7c9bef8753273fbc34063f0145530d3')
    lengths=np.array([22,3.25,5.125,3.5,2,4])
    return np.split(samples,np.rint(RATE*np.cumsum(lengths[:-1])).astype(int))

def weigh_in(stage,send,silver):
    height=stage.splines['scales'](stage.time)[:,1]
    if np.ptp(height)<.044:
        raise ValueError('Scale has no travel')
    strike=stage.time[height.argmin()]
    rate=.927
    start=strike-2.445/rate
    raw=silver.mean(axis=1)
    tap=unit(band(raw,1273,7300))
    cloth=unit(band(raw,118,2730))
    time=start+np.arange(len(raw))/(RATE*rate)
    reach=ramp(time,strike-.461,strike-.133)*ramp(time,strike+.401,strike+.034)
    cut=(.41*cloth+tap*(.08+.641*reach))*signal.windows.tukey(len(raw),.31)
    take=stage.render(start,len(raw)/(RATE*rate)+1.13)
    for wall in (None,-24.5):
        u,d,pan,facing=take.wave('scales',wall=wall)
        position=np.interp(u,time,cut,left=0,right=0)
        q=u-strike
        pan_ring=sum(gain*sine(q*hz)*np.exp(-np.maximum(q,0)*fall)
                     for hz,gain,fall in ((394,.82,5.2),(841,.93,3.4),(1224,.47,4.3),(2543,.23,8)))
        pan_ring*=1.32*ramp(q,0,.0013)*ramp(q,1.92,1.1)
        sound=.378*position+pan_ring
        gain=(13/np.maximum(d,7))**1.16*(.82+.18*facing)
        if wall is not None:sound=band(sound,192,2260)*.47
        send(take.start,sound*gain,pan,.088)

def arcade(stage,send):
    hall,silver,aisle,traders,laugh,cloth=market_recording()
    weigh_in(stage,send,silver)
    take=stage.render(79.4,21.6)
    y=take.interpolate(take.eye[:,1])
    distance=np.maximum(y-9.,0.)
    clear=(24/(distance+24))**1.54
    clear*=1-.85*ramp(take.t,92.19,92.83)*ramp(take.t,94.47,93.72)
    clear*=ramp(take.t,98.,96.15)
    floor=(43/(distance+43))**.81*ramp(take.t,79.4,83.5)*ramp(take.t,101,97.25)
    for channel,pan in [(0,-.87),(1,.87)]:
        source=hall[:len(y),channel]
        room=unit(band(source,138,3150))
        below=unit(band(source,120,565))
        send(take.start,(room*clear+.72*below*(1-clear))*floor,pan,.0125)
    for cut,start,ref,offset,rate,gain in [
        (aisle,86.44,'west_bell',(2.4,-.78,-8.6),1.032,.0105),
        (traders,89.07,'east_bell',(-1.3,-.24,-39.8),.916,.013),
        (cloth,90.68,'east_bell',(-.9,-.41,-18.3),1.04,.0138),
        (laugh,94.84,'west_bell',(3.7,-.85,62.),1.013,.018)]:
        src=unit(band(cut.mean(axis=1),154,6320))
        src*=signal.windows.tukey(len(src),.31)
        take=stage.render(start,len(src)/(RATE*rate)+.34)
        for wall in (None,24.5 if ref=='west_bell' else -24.5):
            u,d,pan,facing=take.wave(ref,offset,wall)
            at=(u-start)*(RATE*rate)
            direct=np.interp(at,np.arange(len(src)),src,left=0,right=0)
            open_air=ramp(facing,-.6,.65)*ramp(d,37,8)
            shaded=band(direct,128,1930 if wall is None else 1340)
            wave=(direct*open_air+shaded*(1-open_air)) if wall is None else .49*shaded
            send(take.start,wave*(11/np.maximum(d,7))**.87,pan,gain)

def market(stage,send):
    g=np.random.default_rng(7464)
    take=stage.render(81.25,18.75)
    t=take.t
    sample=78+np.arange(round(22.5*RATE))/RATE
    opening=ramp(t,81.25,84.67)*ramp(t,100,96.24)
    for side,wall,level in [('west',24.5,.034),('east',-24.5,.027)]:
        src=mill_sounds(stage,side,sample,g)
        for reflective in (False,True):
            u,d,pan,facing=take.wave(side+'_pump',wall=wall if reflective else None)
            wave=np.interp(u,sample,src,left=0,right=0)
            cone=.51+.49*ramp(facing,-.78,.74)
            gain=(260/(d*d+49))**.595
            if reflective:
                wave=band(wave,107,2257)*.65
            else:
                wave=wave*cone+band(wave,61,804)*(.78*(1-cone))
            send(take.start,wave*opening*gain,pan*.95,level)
        start,hz=(88.342,703.) if side=='west' else (93.76,559.)
        src=np.zeros_like(sample)
        for delay,strength in [(0,1),(.083,.32),(.366,.65)]:
            i=round((start+delay-sample[0])*RATE)
            at=slice(i,i+int(2.2*RATE))
            q=sample[at]-sample[i]
            tones=sum(loud*sine(hz*ratio*q+.009*sine(q*13))*np.exp(-q*decay)
                      for ratio,decay,loud in [(1,5,1),(1.57,8,.56),(2.67,9,.44),(4.17,26,.17)])
            strike=unit(band(g.standard_normal(len(q)),1160,3820))*np.exp(-137*q)
            src[at]+=(tones+strike)*strength*ramp(q,0,.0011)
        for reflector in (None,wall):
            u,d,pan,_=take.wave(side+'_bell',wall=reflector)
            audio=np.interp(u,sample,src,left=0,right=0)
            send(take.start,audio*opening*(12/d)**.81,pan,.035 if reflector is None else .018)


    take=stage.render(92.7,2.38)
    start=stage.impacts[0]
    for wall in (None,-24.5):
        u,d,pan,facing=take.wave('condenser',wall=wall)
        valve=u-start
        spray=unit(band(g.standard_normal(len(u)),780,4720))
        puff=ramp(valve,.14,.67)*ramp(valve,1.56,.76)
        wave=spray*.208*puff
        for j,when in enumerate(stage.impacts):
            q=u-when
            onset=np.maximum(0,q)
            impact=(.53*sine(247*onset)+.24*sine(831*onset)+.27*sine(1497*onset)+
                    .57*spray)*np.exp(-onset*34)*ramp(q,0,.0013)
            wave+=impact*(.75+.17*(j%3))
        if wall is not None:wave=band(wave,170,2350)*.56
        send(take.start,wave*(14/d)**.91,pan,.032)


def canyon(stage,send):
    gallery(stage,send)
    moving_engine(stage,send,'courier',51.66,6.42,119.7,.34,5.8,6116)
    moving_engine(stage,send,'overtake',55.11,5.71,183.7,.273,5.5,7315)
    moving_engine(stage,send,'tug',69.32,6.53,68.7,.351,8.4,8111)
    carrier(stage,send)
    from keel_audio import underbody
    underbody(stage,send)
    g=np.random.default_rng(8939)
    for t0,side,radius,level in [(51.31,-.42,.51,.025),(55.85,.89,.075,.113),
            (57.36,-.87,.174,.071),(61.63,.19,.31,.033),(67.21,-.57,.114,.049),
            (68.22,.43,.207,.066),(72.81,-.87,.094,.117),(78.08,-.24,.19,.043)]:
        t=np.arange(2*RATE)/RATE-1
        wind=unit(band(g.standard_normal(len(t)),52,262))
        leaf=unit(band(g.standard_normal(len(t)),840,4300))
        env=np.exp(-(t/radius)**2)
        send(t0-1,env*(.81*wind+.24*leaf),side,level)

def ascent(stage,send):
    g=np.random.default_rng(79500)
    take=stage.render(97.25,7.625)
    t=take.t
    fade=ramp(t,97.25,98.33)*ramp(t,104.875,103.68)
    noise=lambda lo,hi: unit(band(g.standard_normal(len(t)),lo,hi))
    def audible(u):
        return ramp(np.gradient(u)*RATE,.055,.47)
    for i,name in enumerate(stage.lifts[:2]):
        side=i*2-1
        for wall,level in [(None,.102),(-side*50,.031)]:
            u,d,pan,facing=take.wave(name,wall=wall)
            pitch=(u-99.5)*(49.6+7.13*i)+.029*sine(.38*u)
            hoist=.66*sine(pitch)+.26*sine(3.018*pitch)+.105*sine(pitch*7.26)
            gear=.36*sine(2*pitch)*(.7+.3*sine(.19*pitch))
            whine=.117*sine(pitch*12.23+.6*sine(.11*pitch))
            spring=np.abs(sine(.046*pitch))**14
            rollers=(.136*noise(84,311)+.086*noise(931,2400))*(.41+1.9*spring)
            cycle=(u-97.36)*(1.12+.295*i)
            for onset in (.062,.175,.427):
                a=np.remainder(cycle-onset,1)
                note=(.51*sine(721*a)+.34*sine(1274*a)+noise(830,3680)*.32)
                rollers+=ramp(a,0,.0021)*np.exp(-22*a)*note*audible(u)
            track=(55/d)**1.39*(.73+.27*ramp(facing,-.46,.36))
            send(take.start,((hoist+gear+whine)*audible(u)+rollers)*track*fade,pan,level)

    for i,name in enumerate(stage.lifts[2:]):
        u,d,pan,facing=take.wave(name)
        radius=d.min()
        gate=t[d.argmin()]
        delta=t-gate
        fundamental=(u-gate)*(138.59 if not i else 72.6+.41*i)
        pipe=(sine(fundamental)+.43*sine(fundamental*2.016)+
              .24*sine(fundamental*3.93)+.13*sine(fundamental*4.932))
        horn=pipe*audible(u)*(.36+.51*ramp(facing,-.21,.66))*(radius/d)**2
        send(take.start,horn*fade,pan,.075 if not i else .021)
        if i==0:
            for side in (-1,1):
                q=delta+.104+side*.012
                shell=.46*noise(38,109)+.19*noise(380,1550)+.051*noise(2850,6200)
                shape=np.exp(-(q/.212)**2)+.32*np.exp(-((q-.125)/.091)**2)
                coil=.73*sine(52*q-.78*sine(q*1.73))+.15*sine(141*q)
                send(take.start,(shell+coil)*shape,side*.73,.091)
            steel=np.maximum(0,delta+.031)
            ring=sum(a*sine(steel*f)*np.exp(-steel*speed) for f,a,speed in
                     [(293.7,.37,4.2),(592,.18,7.21),(1407,.083,10.38),(118.4,.51,5.4)])
            send(take.start,ring*ramp(steel,0,.011)*fade,.17,.083)
        else:
            q=delta+.105+(i-1)*.063
            body=.35*noise(35,128)+.2*noise(210,730)
            tear=noise(853,4100)*ramp(q,.23,-.047)
            tension=sine(1190*u+.072*sine(326*u))+.58*sine(831*u)
            grille=np.exp(-(q/.166)**2)*(.18*tension*audible(u)+.38*tear)
            wave=np.exp(-(q/.053)**2)*body+grille
            send(take.start,wave*(.66+.34*ramp(facing,-.9,.41)),pan*1.6,.049)

    for i,name in enumerate(stage.passes):
        u,d,pan,facing=take.wave(name)
        close=int(np.argmin(d))
        x=t-t[close]
        hz=(137.1,62.2,98.9,190.4,113.1,89.43)[i]
        shaft=hz*(u-u[close])+.082*sine((u-u[close])*4.74+i*.763)
        pressure=(d[close]/d)**(.79 if i in (0,1,3) else 1.06)
        approach=audible(u)*pressure*fade
        rotor=.68*sine(shaft)+.42*sine(2.011*shaft)+.36*sine(3.022*shaft)
        port=.31*sine(5.36*shaft+.18*sine(shaft*.49))+.204*sine(8.44*shaft)
        if i==1:
            timbre=1.13*rotor+.21*port+.41*sine(shaft*1.072)
            wake=.61*noise(33,102)*np.exp(-((x-.044)/.183)**2)
        elif i in (0,3,5):
            timbre=.41*rotor+port+.28*sine(shaft*4.82+.19*sine(.11*shaft))
            wake=noise(920,5630)*np.exp(-((x+.035)/(.169 if i==5 else .084))**2)*.24
        else:
            timbre=.78*rotor+.66*port
            attack=np.exp(-((x+.023)/(.033+.0018*d[close]))**2)
            wake=.42*(noise(185,952)+.32*noise(1280,3950))*attack
            wake+=noise(42,149)*np.exp(-((x-.024)/.107)**2)*.52
        direct=timbre*approach+wake
        strength=(.067,.109,.063,.071,.168,.104)[i]
        bearing=pan[close]*ramp(x,-.43,-.11)*ramp(x,.32,.151)
        send(take.start,direct*fade,.25*pan+.75*bearing,strength)
        bounce=band(direct,84,1510)
        send(take.start+.096+.014*i,bounce*fade,-.66*pan[close],strength*.296)

def terminal(stage,send):
    take=stage.render(106.5,11.375)
    t=take.t
    fade=ramp(t,106.5,109.66)*ramp(t,117.875,115.66)
    source=np.arange(round(44*RATE))/RATE+74
    g=np.random.default_rng(76300)
    for i,name in enumerate(stage.port):
        u,d,pan,facing=take.wave(name,c=323.)
        tail=u-113.4
        thrust=.086*sine(.37*tail)+.022*sine(1.49*tail+.11)
        phase=tail*(61.31+i*.286)+thrust
        rumble=unit(band(g.standard_normal(len(source)),41,169))
        eddies=unit(band(g.standard_normal(len(source)),247,697))
        grains=np.interp(u,source,.69*rumble+.23*eddies)
        if i<2:
            drive=(.57*sine(phase)+.269*sine(phase*2.013)+.123*sine(phase*4.01)+
                   .128*sine(phase*6.79+.14*sine(.41*tail)))
            spill=ramp(t,110.81,113.78)*ramp(t,116.7,115.95)
            tone=drive+grains*(.56+.51*spill)
            path=(324/d)**1.39*(.48+.52*ramp(facing,.12,.87))
            send(take.start,tone*fade*path,pan,.063)
        else:
            wash=band(grains,63,251)
            motor=.79*sine(phase*.602)+.21*sine(phase*1.202)
            send(take.start,(wash+motor)*fade*(3900/d)**1.48,pan,.009)

def electrical_load():
    exe=ROOT/'build/meridian.exe'
    if not exe.exists() or any((ROOT/'src'/p).stat().st_mtime>exe.stat().st_mtime
                               for p in ('power.h','circuits.h','survey.h','world.h','main.cpp')):
        raise RuntimeError('Rebuild before sampling district switchovers')
    rows=np.loadtxt(BytesIO(sp.check_output([exe,'--circuits'])),delimiter=',')
    time=np.arange(119*24,144*24+1)/24
    if (rows.shape!=(len(time),11) or np.max(np.abs(time-rows[:,0]))>1.e-7 or
            not np.isfinite(rows).all() or np.any(rows[:,1:]<0)):
        raise ValueError('Invalid visible load measurements')
    return time,rows[:,1:].reshape(-1,5,2)

CITY_CHORD=(293.66,369.99,440.,493.88,587.33)

def lit_load(activity):
    load=np.cumsum(activity.sum(axis=2),axis=0)
    return load/load[-1].sum()

def city_hum(time,activity,send,start=123.,end=144.):
    load=lit_load(activity)
    hall=market_recording()[0][:round((end-start)*RATE)]
    crowds=(hall[:,0],hall[::-1,1],hall.mean(axis=1),hall[::-1,0],hall[:,1])
    t=start+np.arange(len(hall))/RATE
    takeover=.3+.46*ramp(time,128.,136.)+.24*ramp(time,137.5,141.5)
    for i,(pan,crowd) in enumerate(zip((-.98,-.74,0,.74,.98),crowds)):
        voices=np.tanh(.7*unit(band(crowd,240,720)))
        hum=.34*unit(voices)
        for j,hz in enumerate(CITY_CHORD):
            b,a=signal.iirpeak(hz*(1+.0011*(i-2)),34,fs=RATE)
            weight=.45+.55*((i+2*j)%5)/4
            breath=1+.21*sine((.083+.017*j)*t+.2*i)
            hum+=weight*breath*unit(signal.lfilter(b,a,voices))
        level=np.sqrt(load[:,i])*takeover
        send(start,unit(hum)*np.interp(t,time,level)*ramp(t,end,end-.04),pan,.027)

def return_field(folder,send):
    from scipy.io import wavfile
    time,activity=electrical_load()
    g=np.random.default_rng(41309)
    def memory(name,start,duration,lo,hi,up,down):
        rate,source=wavfile.read(folder/(name+'.wav'),mmap=True)
        if rate!=RATE:raise ValueError('Unexpected bus sample rate')
        x=source[round(start*RATE):round((start+duration)*RATE)].mean(axis=1)
        x=signal.resample_poly(band(x,lo,hi),up,down)
        return unit(x*signal.windows.tukey(len(x),.31))
    mill=memory('market',88.367,.59,595,2150,6,5)
    lift=memory('lanes',99.085,.408,119,839,1,1)
    for i,pan in enumerate((-.91,-.48,0,.48,.91)):
        t=np.arange(25*RATE)/RATE
        side=activity[:,i]
        delay=np.arange(4*24)/24
        for category,impulse in enumerate((lift,mill)):
            shape=side[:,category]
            impulse_drive=np.sqrt(shape)*(.81+.56*ramp(time,131,137))
            echo=(1-np.exp(-delay*7))*np.exp(-delay*(1.17-.53*category))
            load=np.convolve(impulse_drive,echo/echo.sum())[:len(time)]
            env=np.interp(t+119,time,load)*ramp(t,24.83,21.7)
            grains=g.standard_normal(len(t))
            cloud=unit(signal.oaconvolve(grains,impulse)[:len(t)])
            if category==0:
                cloud=band(cloud,102,571)
                level=.0196
            else:
                cloud=band(cloud,464,1870)
                level=.0135
            send(119,cloud*env,pan,level)

    peak=activity[:,:,1].sum(axis=1)
    def event(mask):
        candidates=np.flatnonzero(mask & (peak>0))
        if not len(candidates):raise ValueError("No illuminated districts in range")
        return time[candidates[np.argmax(peak[candidates])]]
    q=np.arange(4*RATE)/RATE
    for start,side,gain in ((event(time<132),.58,.013),(event(time>137.5),-.73,.0085)):
        for delay,weight in ((0,1),(.083,.32),(.366,.65)):
            u=np.maximum(0,q-delay)
            bell=sum(amp*sine(u*703*(5/6)*ratio+.009*sine(u*13))*
                     np.exp(-u*decay) for ratio,decay,amp in
                     ((1,1.3,1),(1.57,2.1,.38),(2.67,2.3,.21)))
            note=bell*weight*ramp(u,0,.043)*ramp(q,4,3.55)
            send(start,note,side,gain)
            send(start+.264,note,-side*.82,gain*.32)
    city_hum(time,activity,send)
