import numpy as np
from io import BytesIO
from scipy import signal
from scipy.interpolate import CubicSpline
from subprocess import check_output
from soundstage import ROOT, RATE, ramp, sine, band, unit, steel_recording

def positions():
    data=np.loadtxt(BytesIO(check_output([ROOT/'build/meridian.exe','--passage'])),delimiter=',')
    if data.shape!=(2401,34) or not np.isfinite(data).all():
        raise ValueError('Incomplete orbital recording')
    if not np.allclose(data[:,0],np.arange(len(data))/120,rtol=0,atol=.000001):
        raise ValueError('Invalid orbital sample times')
    body=data[:,1:].reshape(-1,11,3)
    if body[:,:,0].min()<=0 or (np.abs(body[:,:,1:])>1.00001).any():
        raise ValueError('Invalid orbital distances or cosines')
    return data[:,0],body

def bracing(times,body):
    rail,plate,hinge,latch=steel_recording()
    t=np.arange(12*RATE)/RATE
    deck=np.zeros((len(t),2))
    def follow(index):
        data=body[:,index]
        center=times[data[:,0].argmin()]
        d,pan,face=CubicSpline(times,data)(t).T
        return t-center,data[:,0].min()/d,np.clip(pan,-1,1),face
    def read(raw,clock):
        return np.interp(clock*RATE,np.arange(len(raw)),raw,left=0,right=0)
    def feed(s,pan,amount):
        deck[:,0]+=s*amount*np.sqrt(.5-.5*pan)
        deck[:,1]+=s*amount*np.sqrt(.5+.5*pan)
    def temper(x):
        return np.tanh(.53*unit(x))/.53
    dt,near,p,face=follow(1)
    speed=.536+.063*np.tanh(-dt*1.14)+.008*sine(.39*t)
    head=np.cumsum(speed)/RATE
    for i,side in enumerate((-1,1)):
        drive=read(rail[:,i],head+.192+side*.013)
        motor=temper(band(drive,115,391))
        hiss=temper(band(drive,477,2057))
        contact=near**1.72*(.79+.31*ramp(face,-.72,.8))
        feed(.58*motor+.66*hiss,.47*p+side*.49,contact*.069)
    steel=plate[:,0].astype(float)
    modes=signal.resample_poly(steel[:round(.32*RATE)],11,3)
    modes=band(modes,142,1630)*np.exp(-5.3*np.arange(len(modes))/RATE)
    joints=((hinge,.378,.42,.019),(latch,.251,.59,.018),(hinge,.295,1.26,.012))
    for i,(piece,ratio,age,level) in enumerate(joints):
        dt,near,p,face=follow(5+i)
        head=age+dt*ratio-.048*np.log(np.cosh(1.48*dt))
        flex=read(piece[:,0],head)
        flex=band(flex,184,1841)
        ring=signal.oaconvolve(flex,modes)[:len(t)]
        attack=ramp(face,1.01,.68)*ramp(face,-.94,.08)
        force=near**3.61*(.29+.71*attack)
        feed(temper(flex),p*.86,force*level)
        feed(temper(ring),p*-.34,force*level*.72)
    dt,near,p,face=follow(8)
    entering=np.flatnonzero((dt<0)&(face>.903))
    if not len(entering):
        raise ValueError("The rotunda never reaches the forward view")
    cursor_start=entering[-1]
    entry=t[cursor_start]
    leading=t-entry
    rate=.188+.119*ramp(leading,.63,-.44)
    cursor=np.cumsum(rate)/RATE
    pressure=read(rail.mean(axis=1),3.7+4*(cursor-cursor[cursor_start]))
    bow=read(steel,(1.25-leading)*.335)*ramp(leading,1.23,.52)
    strike=read(steel,(leading+.071)*.17)*ramp(leading,-.07,.06)
    shimmer=signal.oaconvolve(band(pressure,105,2600),modes)[:len(t)]
    flare=ramp(leading,-1.84,.041)*ramp(leading,1.81,.08)
    shell=.57*temper(band(strike,125,1243))+.43*temper(band(bow,232,1930))
    feed(.69*temper(shimmer)+.59*temper(band(pressure,290,2370)),p*.71,.057*flare)
    feed(shell,p*.64,.029*flare)
    release=band(read(steel,(dt+.31)*.216),117,831)
    feed(temper(release),p*.36,.013*near**3*ramp(dt,-.26,-.04))
    deck*=(ramp(t,0,.39)*ramp(t,11.94,9.46))[:,None]
    return deck

def passage(send):
    times,body=positions()
    gen=np.random.default_rng(43517)
    t=np.arange(20*RATE)/RATE
    opening=ramp(t,0,.128)*ramp(t,14.7,11.43)
    shell=np.zeros((len(t),2))
    def path(index):
        data=body[:,index]
        d,p,f=CubicSpline(times,data)(t).T
        speed=CubicSpline(times,np.gradient(data[:,0],1/120))(t)
        return d,np.clip(p,-1.,1.),np.clip(f,-1.,1.),speed
    def room(mono,az,gain):
        shell[:,0]+=gain*mono*np.sqrt(.5-.5*az)
        shell[:,1]+=gain*mono*np.sqrt(.5+.5*az)
    def noise(lo,hi):
        return unit(band(gen.standard_normal(len(t)),lo,hi))
    def phase(frequency):
        return np.cumsum(frequency)/RATE
    for j,key in enumerate((36.78,36.61,36.91,55.15,54.86)):
        d,pan,face,speed=path(j)
        load=opening*(.41+.59*ramp(face,-.88,.91))*(13200/d)**1.72
        rate=key*(1-.154*np.tanh(speed/5100))
        ph=phase(rate)+j*.1763+.005*sine(t*(2+j*.371))
        turbine=(sine(ph)+.49*sine(2.013*ph)+.23*sine(3.018*ph+j*.08)
                 +.18*sine(5.034*ph+.08*sine(ph*.33)))
        rumble=noise(29,105)+.25*noise(116,202)
        whine=band(sine(ph*(9.53+.071*j))+.47*sine(ph*14.12),290,651)
        pulse=.92+.113*sine(.106*ph+.07*j)
        room(load*(turbine+rumble*pulse*.64),.59*pan,.049 if j==1 else .029)
        room(load*(whine+.3*noise(312,816)),pan,.0107)
        if j in (1,2):
            metal=noise(187,342)+.32*noise(469,627)
            grind=noise(28,66)
            depth=np.tanh(1.41*turbine+1.23*grind)
            rasp=metal*(.69+.22*sine(ph*.792)+.15*depth)
            room(load*(.63*rasp+.42*depth),pan,.034)
    d,pan,face,speed=path(1)
    tension=opening*ramp(d,26900,12300)
    room(sine(36.71*t+.041*sine(t*.38))*tension,pan*.23,.051)
    for j,(fund,level) in enumerate(((45.98,.037),(54.94,.049),(41.32,.032))):
        d,pan,face,speed=path(j+5)
        crossing=times[body[:,j+5,0].argmin()]
        load=opening*(7650/d)**3.2
        strain=phase(fund*(1-.21*np.tanh(speed/5600)))
        pitch=sine(strain)+.4*sine(2.01*strain)+.09*sine(6.32*strain)
        rattle=noise(59,134)*.84+noise(185,333)*.27+noise(703,920)*.061
        room(load*(pitch+rattle),pan*.68,level)
        jitter=phase(14.1+4.57*j+3.46*sine(.617*t)+.96*sine(3.164*t))
        clatter=np.maximum(0,sine(jitter))**3
        catch=clatter*(.62*noise(311,736)+.26*noise(1200,2113))
        room(load**1.8*catch*ramp(face,-.37,.124),pan,(.013,.018,.012)[j])
        for k,ratio in enumerate((1.53,2.964,5.235,13.43)):
            age=t-crossing+.131-.036*k
            env=ramp(age,0,.119)*np.exp(-np.maximum(age,0)*(.97+.62*k))
            room(sine(fund*ratio*age)*env*(1+.14*sine(3.4*t)),.39*pan,.009/(1+.24*k))
    d,pan,face,speed=path(8)
    motion=phase(36.708*(1-.074*np.tanh(speed/6100)))
    dome=opening*(7840/d)**1.71
    room(dome*(.8*noise(34,107)+sine(motion)+.5*sine(3.02*motion)),.68*pan,.047)
    room(dome*(sine(220.04*t)+.47*sine(330.08*t+.17)+.18*sine(735.3*t)),pan,.0087)
    d,pan,face,speed=path(9)
    bow=opening*(14390/d)**3
    room(bow*(noise(33,75)+.32*noise(126,337)),pan*.72,.034)
    d,pan,face,speed=path(10)
    wash=ramp(t,11.53,12.88)*ramp(t,17.41,15.16)*(193230/d)**2
    tiny=phase(71.51*(1-.167*np.tanh(speed/41000)))
    room(wash*(sine(tiny)+.24*sine(2.027*tiny)+.44*noise(66,163)),pan,.013)
    shell*=1.38
    shell+=.063*np.tanh(shell*8.21)
    flex=bracing(times,body)
    for i,side in enumerate((-1,1)):
        source=shell[:,i]
        tail=band(shell[:,1-i],79,935)
        wet=np.zeros_like(source)
        for delay,level in ((.00241,.134),(.00557,.093),(.01197,.062),(.02021,.045)):
            lag=round((delay+side*.00038)*RATE)
            wet[lag:]+=level*tail[:-lag]
        body_tone=signal.sosfilt(signal.butter(2,176,fs=RATE,btype='lowpass',output='sos'),source)
        pressure=source+.23*body_tone+wet
        pressure[:len(flex)]+=flex[:,i]
        send(0,pressure*ramp(t,19.92,18.75),side,1.)
