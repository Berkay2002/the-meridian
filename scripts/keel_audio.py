from io import BytesIO
from subprocess import check_output
import numpy as np
from scipy import signal
from soundstage import ROOT, RATE, band, ramp, sine, steel_recording, unit

def layout():
    rows=np.loadtxt(BytesIO(check_output([ROOT/'build/meridian.exe','--keel'])),delimiter=',')
    if rows.shape!=(17,5) or not np.isfinite(rows).all():
        raise ValueError('Incomplete carrier layout')
    wells=rows[rows[:,3]>0]
    locks=rows[rows[:,3]==0,:3]
    if len(wells)!=12 or len(locks)!=5 or np.any(wells[:,3]<8):
        raise ValueError('Missing carrier components')
    if not np.all(np.isin(wells[:,4],[0,1])) or wells[:,4].sum()!=4:
        raise ValueError('Invalid lift well state')
    return wells,locks

def temper(x):
    return np.tanh(.51*unit(x))/.51

def sample(x,age):
    return np.interp(age*RATE,np.arange(len(x)),x,left=0,right=0)

def turbine(rail,well,t):
    x,_,z,radius,_=well
    inlet=2.69 if z<0 else 4.52
    rate=.695 if z<0 else .474
    duct=sample(rail[:,int(x>0)],inlet+t*(rate+.004*x))
    motor=temper(band(duct,118,489))
    grit=temper(band(duct,575,2730))
    speed=(3.47 if z<0 else 2.71)*9/radius
    rev=t*speed+.008*sine(.733*t+z)
    contact=32*rev+.083*sine(3*rev)+.069*motor
    bearing=sine(2*contact)+.55*sine(3.017*contact)+.26*sine(6.004*contact)
    wake=.76+.12*sine(2*rev)+.14*sine(rev)
    if z>0:
        wake*=.9+.23*sine(5*rev+.15*grit)
        bearing+=.37*sine(4.038*contact)
    return (.53*motor+.47*grit+.29*bearing+.16*sine(contact))*wake

def coupling(steel,hinge,latch,j,t):
    rate=(.205,.161,.238,.174,.196)[j]
    short=sample(steel[:,j%2],.067+rate*t)
    shim=sample((hinge if j%2==0 else latch)[:,j%2],(.522 if j%2==0 else .293)+t*(.31+.02*j))
    grain=temper(band(shim,230,1770))
    metal=temper(band(short,148,1330))
    impulse=band(sample(steel[:,0],np.arange(RATE//2)/RATE*rate+.048),179,1850)
    impulse*=np.exp(-9*np.arange(len(impulse))/RATE)
    echo=temper(signal.oaconvolve(grain,impulse)[:len(grain)])
    return .44*grain+.54*metal+.47*echo

def underbody(stage,send):
    rail,plate,hinge,latch=steel_recording()
    wells,locks=layout()
    a=stage.render(60.5,9)
    edge=ramp(a.t,60.5,61.25)*ramp(a.t,69.5,68.78)
    samples=np.arange(-2*RATE,2*RATE)/RATE
    taper=ramp(abs(samples),2,1.53)
    def pass_source(offset,src,gain,width,vent=False):
        clock=None
        src=band(src,122,2980)*taper
        for wall in (None,-48.5,50.5):
            u,d,pan,face=a.wave('carrier',offset,wall)
            if wall is None:
                clock=u[d.argmin()]
                force=(width/np.maximum(d,width*.66))**1.49
                near=d.min()/d
                pickup=(.29+.71*near**2)*(.95+.22*face)
                data=src
            else:
                force=.42*width/d
                pickup=.64+.14*face
                data=band(src,197,1560)
            voice=sample(data,u-clock+2)
            if vent and wall is None:
                breeze=band(voice,528,3140)
                outlet=ramp(face,.26,.87)*near**1.18
                send(a.start,edge*breeze*outlet,pan*.82,gain*(2.91 if offset[2]<0 else 2.05))
            send(a.start,voice*edge*force*pickup,pan*.94,gain)
    for well in wells[wells[:,4]==1]:
        pass_source(well[:3],turbine(rail,well,samples),.075,32,True)
    for j,lock in enumerate(locks):
        pass_source(lock,coupling(plate,hinge,latch,j,samples),.0165,22)
