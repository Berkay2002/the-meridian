from io import BytesIO
import subprocess as sp
import numpy as np
from soundstage import C, RATE, ROOT, band, ramp, sine, unit

def contacts():
    exe=ROOT/'build/meridian.exe'
    inputs=('platform_motion.h','main.cpp','wardrobe.h','travellers.h')
    if not exe.exists() or any((ROOT/'src'/n).stat().st_mtime>exe.stat().st_mtime for n in inputs):
        raise RuntimeError('Rebuild before exporting platform contacts')
    poses=np.loadtxt(BytesIO(sp.check_output([exe,'--platform-steps'])),delimiter=',')
    if poses.ndim!=2 or poses.shape[1]!=8 or not np.isfinite(poses).all():
        raise ValueError('Malformed gallery steps')
    t,id_,side,x,y,z,speed,h=poses.T
    valid=(abs(side)==1)&(speed>0)&(h>1.5)&(h<2.1)&(t>=44)&(t<=50)
    if not np.all(valid) or np.ptp(y)>.001:
        raise ValueError('Gallery contact outside floor or time bounds')
    for who in np.unique(id_):
        step=poses[id_==who]
        step=step[step[:,0].argsort()]
        if np.any(np.diff(step[:,0])<.3) or np.any(np.diff(step[:,2])==0):
            raise ValueError('Broken walking cycle')
    return poses[t.argsort()]

def arrivals(stage,events,wall=None):
    struck=events[:,0]
    position=events[:,3:6].copy()
    if wall is not None:
        position[:,0]=2*wall-position[:,0]
    eye=stage.splines['listener']
    heard=struck.copy()
    for _ in range(6):
        delta=position-eye(heard)
        distance=np.linalg.norm(delta,axis=1)
        rate=C+np.sum(delta*eye(heard,1),axis=1)/np.maximum(.001,distance)
        heard-=(C*(heard-struck)-distance)/np.maximum(rate,.1*C)
    delta=position-eye(heard)
    distance=np.linalg.norm(delta,axis=1)
    if np.max(abs(distance-C*(heard-struck)))>.0001:
        raise ValueError('Platform arrival failed to converge')
    pan=np.sum(stage.splines['right'](heard)*delta,axis=1)/np.maximum(.001,distance)
    return np.column_stack((heard,distance,np.clip(pan,-1,1),eye(heard)[:,1]))

def boot(who,side,speed,height,noise):
    shoe=np.random.default_rng(int(who)+1534)
    t=np.arange(round(RATE*.48))/RATE
    hard=shoe.uniform(.35,.97)
    f=shoe.uniform(98,143)*1.78/height
    heel=ramp(t,0,.0013)*np.exp(-t*(62+12*hard))
    leather=unit(band(noise.normal(size=len(t)),290,1350+2250*hard))
    body=unit(band(noise.normal(size=len(t)),44,209))
    weight=t-shoe.uniform(.025,.051)/speed
    flat=ramp(weight,0,.008)*np.exp(-36*np.maximum(0,weight))
    click=(.44*leather+.69*body)*heel
    sole=(.48*body+.31*leather+.33*sine(f*weight))*flat
    plate=np.zeros_like(t)
    pitch=1+.016*side
    for frequency,gain,decay in ((163,.37,12.4),(407,.22,14.6),(623,.11,19),(996,.084,29),(1928,.041,31)):
        plate+=gain*sine(t*frequency*pitch)*np.exp(-decay*t)
    return ((click+sole+.71*plate*ramp(t,0,.002))*(.74+.44*hard)
            *ramp(t,.48,.405)*noise.uniform(.83,1.12))

def toes(stage,send):
    g=np.random.default_rng(51429)
    poses=contacts()
    paths=arrivals(stage,poses)
    echoes=arrivals(stage,poses,49.48)
    for event,path,echo in zip(poses,paths,echoes):
        _,ident,side,_,deck,_,speed,height=event
        heard,d,pan,y=path
        if d>27:
            continue
        direct=boot(ident,side,speed,height,g)
        level=.031*(height/1.76)**2*(9/max(6,d))**1.36*ramp(d,27,17)
        level*=ramp(heard,44.31,46.13)*ramp(heard,48.86,47.82)
        level*=.074+.926*ramp(y,deck-1.42,deck+.48)
        send(heard,direct,pan,level)
        when,distance,bearing,_=echo
        send(when,band(direct,134,2680),bearing,.41*level*d/distance)
