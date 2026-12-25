from hashlib import sha256
from io import BytesIO
from subprocess import check_output
import numpy as np
from scipy import signal
from platform_audio import arrivals
from soundstage import C, RATE, ROOT, band, ramp, sine, steel_recording, unit

def layout():
    rows=np.loadtxt(BytesIO(check_output([ROOT/'build/meridian.exe','--underworld'])),delimiter=',')
    if rows.ndim!=2 or rows.shape[1]!=7 or not np.isfinite(rows).all():
        raise ValueError('Malformed service shaft layout')
    tag=rows[:,0]
    event=rows[tag==0][:,[3,1,2,4,5,6]]
    event=event[event[:,0].argsort()]
    rings=rows[tag==1]
    fixtures=rows[tag>=2]
    if (len(rings)<6 or len(rings)%2 or not np.array_equal(fixtures[:,0],[2,3])
        or len(event)<48 or len(event)+len(rings)+2!=len(rows)):
        raise ValueError('Incomplete patrol or freight layout')
    rings=rings.reshape(-1,2,7)
    if (np.any(rings[:,:,2]!=[-1,1]) or np.any(rings[:,0,5]!=rings[:,1,5])
        or np.any(np.diff(rings[:,0,5])<=0) or np.any(rings[:,0,4]>=rings[:,1,4])):
        raise ValueError('Missing shaft girder')
    time,who,side,x,y,z=event.T
    if (np.ptp(y)>.001 or np.any(abs(side)!=1) or not np.all(np.isin(who,[0,1]))
        or np.min(time)<=84 or np.max(time)>100):
        raise ValueError('Invalid patrol contact')
    for actor in (0,1):
        steps=event[who==actor]
        if (len(steps)<23 or np.any(np.diff(steps[:,2])==0) or np.any(np.diff(steps[:,5])>=0)
            or np.any(abs(np.diff(steps[:,0])-.54)>.055)):
            raise ValueError('Invalid patrol gait')
    return event,rings[:,:,4:],fixtures[0,4:],fixtures[1,3:]

def shoe_leather():
    data=check_output(['ffmpeg','-v','error','-xerror','-i',ROOT/'assets/field/patrol.flac','-f','s16le','-'])
    if sha256(data).hexdigest()!='64c56a04de1af7f6ac8c6d6e4b93bab0a117e7cda83261af57752a89d50eaae2':
        raise ValueError('Unexpected patrol recordings')
    return np.split(np.frombuffer(data,'<i2')/32768.,[10*RATE])

def sample(sound,t):
    return np.interp(t*RATE,np.arange(len(sound)),sound,left=0,right=0)

def decay(t,attack,rate):
    return ramp(t,0,attack)*np.exp(-np.maximum(t,0)*rate)

def iron(t,tones):
    return sum(sine(t*hz)*gain*decay(t,.0013,rate) for hz,gain,rate in tones)

def contact_recording(material,person,step,side,random,plate=.579):
    shoes,keys=material
    t=np.arange(round(RATE*.68))/RATE
    strikes=((1.45,2.451,3.61,.155,6.578,5.975,8.334),(.747,1.909,2.971,4.196,4.792,5.367,7.17,7.728))
    start=strikes[person][step%len(strikes[person])]
    pitch=(.806+.133*person)*random.uniform(.948,1.056)
    envelope=ramp(t,0,.0013)*ramp(t,.304,.157)
    recorded=sample(shoes,start-.0035+t*pitch)*envelope
    foot=unit(band(recorded,63,3470+840*person))
    force=np.tanh(.176*foot)*.923
    leather_tip=unit(band(recorded,1036,4777))
    attack=np.tanh(.253*leather_tip)*ramp(t,.001,.005)*ramp(t,.117,.037)
    blow=unit(band(random.normal(size=len(t)),68,192))*decay(t,.0022,34)
    scrape=unit(band(recorded,513,4256))*ramp(t,.008,.074)*ramp(t,.292,.22)
    flat=t-random.uniform(.042,.065)
    toe=unit(band(random.normal(size=len(t)),225,813))*decay(flat,.0061,51)
    strike=force+.343*blow+.224*toe+.067*scrape+.307*attack
    plating=((96,.537,15.2),(174,.437,17),(338.1,.189,12),(588,.131,21),(1359,.061,29))
    deck=iron(t*(1+.009*side),plating)
    deck+=iron(flat,[(129,.217,14),(303,.121,20),(731,.079,27)])
    belt=(.047,.523,1.197,1.394,2.18,2.525,2.843,3.466,4.189,4.798,5.199)
    j=step*3+person*4
    u=t-random.uniform(.032,.107)
    loop=sample(keys,belt[j%len(belt)]+u*(.68+.154*person))
    hardware=band(loop*ramp(u,0,.011)*ramp(u,.214,.121),1174,7600)
    leather=np.tanh(.11*unit(hardware))*(.21 if person else .31)
    return (.87*strike+plate*deck+leather)*ramp(t,t[-1],.557)*random.uniform(.94,1.06)

def footfalls(stage,send,events,gate):
    events=events[events[:,0]<92]
    direct=arrivals(stage,events)
    echo=arrivals(stage,events,gate[1])
    material=shoe_leather()
    counts=[0,0]
    rng=np.random.default_rng(746128)
    for event,path,mirror in zip(events,direct,echo):
        heard,d,pan,_=path
        if d>=26:continue
        person,side=map(int,event[1:3])
        step=contact_recording(material,person,counts[person],side,rng)
        counts[person]+=1
        power=(.109,.089)[person]*(1.21-.363*ramp(heard,87.02,87.82))
        send(heard,step,pan,power*(7.8/d)**1.39*ramp(d,26,13))
        send(mirror[0],band(step,127,2698),mirror[2],.372*power*(7.8/mirror[1])**1.19*ramp(d,26,13))
        send(heard+.087,band(step,92,1296),-.47*pan,.166*power*(7.8/d)**1.19*ramp(d,26,13))

def scanner(stage,send,gate,parts):
    start=gate[0]
    take=stage.render(start-1,4.44)
    time,d,pan,_=take.wave('scanner')
    u=time-start+.19
    pulse=iron(u,[(1123,.734,21),(1517,.193,32),(2255,.147,41)])
    pulse+=iron(u-.073,[(848,.641,13),(1699,.187,18)])
    send(take.start,pulse*(12.5/d),pan,.034)
    u,d,pan,facing=take.wave('permit_gate')
    position=stage.splines['permit_gate']
    curve=position(u)[:,2]-position(start-.1)[2]
    pace=np.abs(position(u,1)[:,2])
    if curve.max()<1.1 or pace.max()<1:raise ValueError('Gate did not open')
    crossing=np.flatnonzero(curve>.999*curve.max())
    stop=u[crossing[0]]
    age=u-start
    grit=np.random.default_rng(872411).normal(size=len(u))
    air=unit(band(grit,827,5210))+.57*unit(band(grit,239,828))
    valve=decay(age+.035,.018,7.4)+.48*decay(u-stop,.015,8.2)
    wheel=sine(curve*19.7+u*46)+.45*sine(curve*51.7+u*181)
    hinge=band(sample(parts[2][:,0],.45+.713*curve),133,1662)
    slide=ramp(pace,.07,2.16)*(.31*wheel+.25*np.tanh(.76*unit(hinge)))
    catch=iron(age,[(143,.52,24),(679,.281,27),(257,.11,15)])
    catch+=iron(u-stop,[(127,.615,17),(368,.394,24),(1048,.23,18)])
    latch=band(sample(parts[1][:,1],(u-stop)*.53+.071),145,2110)
    catch+=.38*np.tanh(.113*unit(latch))*decay(u-stop,.004,10)
    moving=slide+catch+.36*valve*air
    send(take.start,moving*(13/d),pan,.043)
    send(take.start+.07,band(moving,162,3150),-.9*pan,.011)

def crossings(stage,heights):
    t=np.linspace(78,86,8*480+1)
    y=stage.splines['listener'](t)[:,1]
    if np.max(np.diff(y))>=0 or max(heights)>=y[0] or min(heights)<=y[-1]:
        raise ValueError('Camera missed the freight shaft')
    return np.interp(heights,y[::-1],t[::-1])

def sealed_air(stage,bus):
    _,rings,deck,_=layout()
    top,base=crossings(stage,[deck[1],rings[0,0,1]])
    samples=bus[79*RATE:87*RATE]
    t=np.arange(len(samples))/RATE+79
    closed=ramp(t,top-.073,top+.128)*ramp(t,base+1.79,base+.174)
    for channel in samples.T:
        body=band(channel,28,433)
        lower=band(channel,89,1760)
        channel+=closed*(.567*body+.165*lower-.909*channel)
    samples*=1-.578*(ramp(t,base-.182,base+.684)*ramp(t,86.8,85.62))[:,None]

def threshold(stage,send,deck,rings,rng):
    drop=crossings(stage,[deck[1]])[0]
    t=np.arange(round(RATE*2.7))/RATE-1.09
    for side in (-1,1):
        breath=unit(band(rng.normal(size=len(t)),90,475))
        wind=unit(band(rng.normal(size=len(t)),737,3860))
        slot=np.exp(-((t-.023*side+.069)/.101)**2)
        pitch=56.38*t-41.3*t*t+.029*sine(3.21*t)
        rumble=sine(pitch)+.63*sine(pitch*1.527)+.57*breath
        buffet=(.53*wind+.51*breath)*slot
        shell=iron(t+.042,[(52.1,.712,4.71),(118,.32,9.37),(283,.158,11.3)])
        key=ramp(t,-.69,-.118)*ramp(t,1.43,.017)
        send(drop-1.09,buffet+shell+.496*rumble*key,side*.664,.049)
    times=crossings(stage,rings[:,0,1])
    for i,at in enumerate(times):
        impact=np.arange(round(.74*RATE))/RATE-.226
        a=stage.splines['listener'](at)
        vertical=abs(stage.splines['listener'](at,1)[1])
        for j,s in enumerate((-1,1)):
            gap=abs(rings[i,j,0]-a[0])
            duration=gap/vertical
            local=impact/duration
            air=unit(band(rng.normal(size=len(impact)),183,1252))
            low=unit(band(rng.normal(size=len(impact)),65,219))
            flutter=.54*air/(1+(local+.39)**2)+.78*low/(1+(local-.53)**2)
            ridge=1+.253*sine(i*1.72)-.076*j
            age=impact-gap/C
            steel=iron(age,[(194*ridge,.46,13),(356,.238,24),(713*ridge,.127,29)])
            sound=(flutter+.337*steel)*ramp(impact,-.22,-.13)*ramp(impact,.514,.264)
            w=.0277*(vertical/155)**1.17*(9/gap)**1.12*ridge
            send(at-.226,sound,s*.771,w)
            bounce=2*abs(rings[i,1-j,0]-a[0])/C
            send(at-.226+bounce,band(sound,128,1729),-s*.68,.328*w)

def hoist(stage,send,parts,rings):
    take=stage.render(79.4,6.41)
    rail,plate,hinge,latch=parts
    rng=np.random.default_rng(31241)
    for height,channel in ((4.67,1),(-3.76,0)):
        src=(-3.674,height,.38)
        for wall in (None,rings[0,0,0]):
            u,d,pan,facing=take.wave('freight_car',src,wall)
            if wall is None:clock=u[d.argmin()]
            age=u-clock
            size=18/np.maximum(d,12)
            edge=ramp(age,-2.47,-1.34)*ramp(age,2.38,1.19)
            rotor=44.75*age+.016*sine(6.6*age)
            track=sample(rail[:,channel],4.13+age*(1.015 if channel else .611))
            if channel:
                machine=.71*sine(rotor)+.44*sine(2.07*rotor)+.18*sine(5.15*rotor)
                cable=sine(10.3*rotor+.038*sine(2.16*rotor))+.47*sine(16.57*rotor)
                direct=machine+.195*cable+.412*np.tanh(.86*unit(band(track,232,3410)))
            else:
                clatter=sample(latch[:,0],age*.271+.654)
                drive=np.tanh(.95*unit(band(track,66,493)))
                click=np.tanh(.81*unit(band(clatter,258,3270)))
                direct=.783*drive+.33*sine(.761*rotor)+.32*click
            if wall is None:
                low=unit(band(rng.normal(size=len(u)),32,119))
                surge=unit(band(rng.normal(size=len(u)),330,2809))
                air=(.68*low+.29*surge)*np.exp(-((age-.091)/.209)**2)
                motion=(direct*size**1.106+air)*(.871+.186*facing)
                send(take.start,motion*edge,pan,.088 if channel else .066)
            else:
                send(take.start,band(direct,121,1880)*size*edge,pan,.033)
    relative=stage.splines['freight_car'](take.grid)[:,1,None]-rings[:,0,1][None,:]
    for i in range(len(rings)):
        delta=relative[:,i]
        if delta.min()>=0 or delta.max()<=0:continue
        strike=np.interp(0,delta[::-1],take.grid[::-1])
        source=stage.splines['freight_car'](strike)+np.array([-3.76,0,.37])
        if np.linalg.norm(stage.splines['listener'](strike)-source)>155:continue
        event=np.array([[strike,0,1,*source]])
        heard,d,pan,_=arrivals(stage,event)[0]
        q=np.arange(round(.68*RATE))/RATE
        wheel=iron(q,[(91,.73,19),(241,.473,24),(618,.37,31),(1171,.236,31)])
        strike=sample(plate[:,0],.07+q*.572)
        wheel+=.512*np.tanh(.15*unit(band(strike,163,3020)))*decay(q,.003,8)
        send(heard,wheel*ramp(q,.68,.452),pan,.083*(23/d)**1.37)

def lashings(stage):
    times=np.arange(86*480,92*480)/480
    tilt=stage.splines['loadbed'](times)
    if np.max(abs(np.linalg.norm(tilt,axis=1)-1))>.0005:
        raise ValueError('Invalid load bed orientation')
    roll=tilt[:,0]
    peak=roll.argmax()
    release=peak+roll[peak:].argmin()
    if roll[peak]<.25 or roll[release]>-.015:
        raise ValueError('Missing load transfer in the turn')
    def tension(fraction):
        return times[np.flatnonzero(roll>=fraction*roll[peak])[0]]
    def relax(fraction):
        return times[peak+np.flatnonzero(roll[peak:]<=fraction*roll[peak])[0]]
    load=tension(.78)
    loose=relax(.11)
    settle=times[release]
    return np.array([tension(.17),load,load+.058,times[peak],relax(.911),
                     loose,settle,settle+.032,settle+.641])

def barrow(stage,send,parts):
    take=stage.render(86.05,5.92)
    source=stage.splines['barrow']
    clock=np.arange(round(6.7*2400))/2400+85.6
    v=source(clock,1)
    speed=np.linalg.norm(v,axis=1)
    yaw=np.unwrap(np.arctan2(v[:,2],v[:,0]))
    turning=np.clip(np.gradient(yaw,1/2400),0,1.52)*ramp(speed,2,4.7)
    load=ramp(speed,.6,8.5)+turning*.173
    tooth=34.81+18.74*load+.413*sine(clock*1.63)+.136*sine(clock*12.23)
    rotor=np.cumsum(tooth)/2400
    knocks=lashings(stage)
    rail,plate,hinge,latch=parts
    for wall in (None,11.43):
        u,d,pan,facing=take.wave('barrow',wall=wall)
        spin=np.interp(u,clock,rotor)
        work=np.interp(u,clock,load)
        turn=np.interp(u,clock,turning)
        rise=np.interp(u,clock,speed)
        whine=spin+.014*sine(2.118*spin)
        engine=.68*sine(whine)+.27*sine(2.03*whine)+.171*sine(5.11*spin-.02*sine(2.18*u))
        wind=unit(band(sample(rail[:,0],spin*.019+.453),87,637))
        brush=unit(band(sample(rail[:,1],spin*.024+.12),428,3117))
        relief=sample(hinge[:,0],.25+(u-88.14)*.721)
        squeak=np.tanh(.37*unit(band(relief,392,4334)))*turn
        cargo=np.zeros_like(u)
        for i,at in enumerate(knocks):
            q=u-at
            sound=sample(latch[:,i%2],.631+q*(.79+.121*(i%4)))
            shake=band(sound,420+175*(i%3),3406)
            knock=iron(q,[(234+i*5,.734,37),(518+i*7,.473,31),(1176+i*23,.19,45)])
            cargo+=knock+.91*np.tanh(.17*unit(shake))*decay(q,.003,17)
        chime=iron(u-87.386,[(664,.417,15),(1313,.303,21),(1454,.169,37)])
        drive=engine*(.33+.67*work)+.18*wind+.093*brush*work+.267*squeak+.563*cargo
        veil=.21+.79*ramp(u,87.29,87.99)
        edge=ramp(u,86.22,87.23)*ramp(take.t,91.956,90.67)
        direct=(drive*veil*ramp(rise,.2,3.8)+chime)*(.83+.17*facing)
        if wall is not None:direct=band(direct,129,1867)
        send(take.start,direct*edge*(7.8/d)**1.169,pan,.063 if wall is None else .031)

def passage(stage,bus,send):
    events,rings,deck,gate=layout()
    parts=steel_recording()
    t=np.arange(12*RATE)/RATE+80
    hush=ramp(t,80.39,82.04)*ramp(t,88.21,87.47)
    ready=ramp(t,84.43,85.5)
    bus[80*RATE:92*RATE]*=(1-hush*(.32+.40*ready))[:,None]
    threshold(stage,send,deck,rings,np.random.default_rng(742577))
    hoist(stage,send,parts,rings)
    scanner(stage,send,gate,parts)
    footfalls(stage,send,events,gate)
    barrow(stage,send,parts)
