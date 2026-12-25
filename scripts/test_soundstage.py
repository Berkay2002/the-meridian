import os
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

import numpy as np
from scipy.interpolate import CubicSpline
from scipy.io import wavfile

from soundstage import C, RATE, ROOT, Stage, StageTime


def straight_track(velocity):
    times=np.arange(0,5,.01)
    def line(x,y,z):
        return CubicSpline(times,np.stack(np.broadcast_arrays(times*0+x,times*0+y,times*0+z),axis=1))
    return SimpleNamespace(splines={"listener":line(0,0,0),"right":line(1,0,0),
         "forward":line(0,0,1),"motor":line(8,0,(times-2)*velocity)})


class Acoustics(unittest.TestCase):
    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(),"requires built C++ renderer")
    def test_visible_switchovers_move_west(self):
        from soundstage import electrical_load
        t,load=electrical_load()
        power=load.sum(axis=2)
        def centre(a,b):
            sample=power[(t>a)&(t<b)].sum(axis=0)
            return np.average(np.linspace(-1,1,5),weights=sample)
        self.assertGreater(centre(125,127),.025)
        self.assertLess(centre(137.5,138.5),-.36)
        self.assertGreater(load[:,:,0].sum(),0)
        self.assertGreater(load[:,:,1].sum(),0)
        self.assertLess(power[t>141].max(),1.e-5)
        self.assertTrue(np.all(power[t<122]==0))

    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(),"requires built C++ renderer")
    def test_lit_city_hums_until_the_last_frame(self):
        from soundstage import band, city_hum, electrical_load, lit_load
        t,activity=electrical_load()
        load=lit_load(activity)
        self.assertTrue(np.all(np.diff(load,axis=0)>=0))
        self.assertAlmostEqual(load[-1].sum(),1)
        heard=np.zeros((21*RATE,2))
        def collect(start,sound,pan,gain):
            self.assertEqual((start,len(sound)),(123,len(heard)))
            heard[:,0]+=sound*gain*np.sqrt(.5-.5*pan)
            heard[:,1]+=sound*gain*np.sqrt(.5+.5*pan)
        city_hum(t,activity,collect)
        chord=np.stack([band(x,294,660) for x in heard.T],axis=1)
        level=np.array([20*np.log10(np.std(chord[round(a*RATE):round((a+.5)*RATE)])) for a in np.arange(12,20.6,.5)])
        self.assertGreater(level.min(),-42)
        self.assertLess(np.ptp(level[-9:]),4)
        self.assertGreater(level[-1],level[0]-1)
        self.assertLess(abs(heard[-1]).max(),1e-6)

    def test_the_last_sound_falls_to_silence_with_the_picture(self):
        with tempfile.TemporaryDirectory() as work, patch.dict(os.environ,MERIDIAN_AUDIO=work):
            import effects
            steady=np.tile(np.random.default_rng(144).standard_normal((RATE//2,2)).astype(np.float32),(288,1))
            with patch.object(effects,'folder',Path(work)), patch.object(effects.wavfile,'read',return_value=(RATE,steady)):
                effects.assemble()
            heard=wavfile.read(Path(work)/'effects.wav')[1]
        level=20*np.log10(heard[-10*RATE:].reshape(20,-1).std(axis=1))
        self.assertLess(np.ptp(level[:12]),.01)
        fall=-np.diff(level[11:])
        self.assertTrue(np.all(fall>0))
        self.assertLess(fall[:-1].max(),6)
        self.assertGreater(level[-2]-level[0],-18)
        self.assertLess(20*np.log10(heard[-RATE//24:].std())-level[0],-40)
        self.assertEqual(abs(heard[-1]).max(),0)

    def test_arcade_material(self):
        from soundstage import market_recording
        cuts=market_recording()
        self.assertEqual([x.shape for x in cuts],[(round(sec*RATE),2)
                         for sec in (22,3.25,5.125,3.5,2,4)])
        for signal in cuts:
            self.assertTrue(np.all(abs(signal)<1))
            self.assertGreater(np.std(signal[:,0]-signal[:,1]),.001)

    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(),"requires built C++ renderer")
    def test_footfalls_reach_listener(self):
        from soundstage import close_steps
        s=Stage()
        data=close_steps(s)
        self.assertGreater(len(data),300)
        start,ident,side,x,z,speed,h,wet,t,d,pan=data.T
        foot=np.stack([x,np.zeros_like(x),z],axis=1)
        radius=np.linalg.norm(foot-s.splines['listener'](t),axis=1)
        np.testing.assert_allclose((t-start)*C,radius,atol=.001)
        self.assertTrue(np.all((d<19)&(t>start)&(abs(pan)<1)))
        self.assertTrue(np.any(wet>.77) and np.any(wet<.1))
        self.assertGreater(len(set(ident)),70)

    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(),"requires built C++ renderer")
    def test_station_announcement(self):
        from soundstage import gallery
        stage=Stage()
        take=stage.render(46,2)
        u,d,pan,facing=take.wave('door_leaf')
        centres=stage.splines['door_leaf'](u)
        self.assertAlmostEqual(centres[:,2].max()-centres[:,2].min(),1.414,delta=.001)
        self.assertTrue(np.all(pan[(u>46.39)&(u<47.21)]>.1))
        t=take.t[np.argmax(stage.splines['door_leaf'](u,1)[:,2])]
        self.assertTrue(46.78<t<46.99)
        np.testing.assert_allclose((take.t-u)*C,d,atol=.00001)
        cues=[]
        def accept(at,x,side,level):
            self.assertTrue(np.isfinite(x).all())
            self.assertTrue(np.all(np.abs(side)<=1.00001))
            cues.append((at,np.max(abs(x*level))))
        gallery(stage,accept)
        self.assertTrue(all(44<=t<=45 and v>0 for t,v in cues))
        self.assertGreaterEqual(len(cues),7)

    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(),"requires built C++ renderer")
    def test_commuter_tracks_and_brakes(self):
        from soundstage import local_motors
        stage=Stage()
        motors=list(local_motors())
        self.assertEqual({row[2] for row in motors},set(range(6)))
        self.assertGreater(len(motors),100)
        for key,t,model,trim,scale,path in motors:
            separation=np.linalg.norm(path(t)-stage.splines['listener'](t))
            self.assertLess(separation,38.01 if model in (1,5) else 27.01)
            self.assertTrue(0<scale<2)
        key,t,model,trim,scale,path=min(motors,key=lambda row:
            np.linalg.norm(row[-1](row[1])-stage.splines['listener'](row[1])))
        self.assertAlmostEqual(t,45.47,delta=.03)
        take=stage.render(t-.25,.5)
        take.s['local']=path
        self.assertNotIn('local',stage.splines)
        u,d,p,z=take.wave('local')
        np.testing.assert_allclose((take.t-u)*C,d,atol=.0001)
        self.assertAlmostEqual(d.min(),3.,delta=.25)
        self.assertGreater(abs(p[d.argmin()]),.81)
        for wall in (-48.5,50.5):
            w,via,pan,_=take.wave('local',wall=wall)
            self.assertTrue(np.all(via>d))
            np.testing.assert_allclose((take.t-w)*C,via,atol=.0001)
        angles=stage.splines['vane'](stage.time)[:,:2]
        np.testing.assert_allclose(angles.max(axis=0),.696,atol=.001)
        np.testing.assert_allclose(stage.time[angles.argmax(axis=0)],[57.708,58.088],atol=.005)

    def test_reflection_and_stereo(self):
        take=StageTime(straight_track(0),1,.25)
        u,d,p,z=take.wave('motor')
        reflected,dist,q,_=take.wave('motor',wall=-40)
        np.testing.assert_allclose(d,8)
        np.testing.assert_allclose(dist,88)
        np.testing.assert_allclose(u-reflected,80/C)
        np.testing.assert_allclose(p,1)
        np.testing.assert_allclose(q,-1)
        np.testing.assert_allclose(z,0)

    def test_doppler_and_range(self):
        take=StageTime(straight_track(100),1,2)
        u,d,p,z=take.wave('motor')
        np.testing.assert_allclose(np.hypot((u-2)*100,8),d,atol=.00005)
        np.testing.assert_allclose(take.t-u,d/C,atol=1.e-7)
        rate=np.diff(u)*RATE
        self.assertGreater(rate[0],1.39)
        self.assertLess(rate[-1],.79)
        self.assertAlmostEqual(take.t[d.argmin()],2+8/C,delta=1/RATE)

    def test_no_extrapolation_past_a_rail_end(self):
        with self.assertRaisesRegex(ValueError,"acoustic path"):
            StageTime(straight_track(0),.005,.06).wave('motor')

    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(),"requires built C++ renderer")
    def test_lift_contacts_and_crossings(self):
        stage=Stage()
        take=stage.render(97.25,7.625)
        contacts=(99.1104,100.3389,99.1345,100.2433,100.2433,
                  100.9309,100.9195,101.2954,102.1654,102.5314,103.1056)
        sides=(-1,1,0,-1,1,-1,1,1,-1,-1,1)
        events=stage.lifts+stage.passes
        self.assertEqual(len(events),len(contacts))
        for tag,near,side in zip(events,contacts,sides):
            u,d,p,z=take.wave(tag)
            i=int(d.argmin())
            self.assertAlmostEqual(take.t[i],near,delta=.003)
            np.testing.assert_allclose(take.t-u,d/C,atol=.000005)
            if side:
                self.assertGreater(p[i]*side,.22)
            if tag in stage.passes:
                self.assertTrue(8<d[i]<24)
                self.assertGreater(np.max(np.diff(u))*RATE,2)
                self.assertTrue(np.all(np.diff(u[:i])>0))
            self.assertTrue(np.all(np.abs(z)<1.001))

    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(),"requires built C++ renderer")
    def test_terminal_departure(self):
        stage=Stage()
        take=stage.render(107,10.875)
        for i,k in enumerate(stage.port):
            u,d,pan,ahead=take.wave(k,c=323.)
            np.testing.assert_allclose(take.t-u,d/323.,atol=.000003)
            self.assertTrue(np.all(np.diff(u)>0))
            self.assertGreater(ahead.min(),0)
            if i<2:
                self.assertLess(pan.max(),0)
                self.assertLess(pan[-1],-.4)
                self.assertAlmostEqual(take.t[d.argmin()],111.335,delta=.1)
                self.assertAlmostEqual(d.min(),340,delta=20)
            else:
                self.assertGreater(d.min(),4500)

    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(),"requires built C++ renderer")
    def test_pump_and_bell_geometry(self):
        stage=Stage()
        slats=stage.render(92.8,1.25)
        u,d,pan,_=slats.wave('condenser')
        heard=np.interp(stage.impacts,u,slats.t)
        self.assertAlmostEqual(heard[0],92.95,delta=1/48)
        self.assertTrue(np.all(heard>stage.impacts))
        self.assertTrue(np.all(np.diff(heard)>0))
        self.assertGreater(pan.min(),.25)
        for name,near,side,blades,pan,metres in [('west',89.075,-1,11,-.88964,15.277),
                                               ('east',94.446,1,13,.94410,10.951)]:
            take=stage.render(near-.5,1)
            u,d,p,_=take.wave(name+'_pump')
            reflected,r,q,_=take.wave(name+'_pump',wall=-side*24.5)
            i=int(d.argmin())
            self.assertAlmostEqual(take.t[i],near,delta=.003)
            self.assertAlmostEqual(p[i],pan,delta=.003)
            self.assertAlmostEqual(d[i],metres,delta=.005)
            self.assertTrue(np.all(q*side<0))
            np.testing.assert_allclose(u-reflected,(r-d)/C,atol=2.e-6)
            bell_u,bell_distance,stereo,_=take.wave(name+'_bell')
            self.assertGreater(np.mean(stereo)*side,.44)
            np.testing.assert_allclose(take.t-bell_u,bell_distance/C,atol=2.e-6)
            crank=stage.splines[name+'_crank']([82.,82.521])
            self.assertEqual(round(crank[0,1]),blades)
            self.assertAlmostEqual(crank[1,0]-crank[0,0],np.pi*(1 if side<0 else -.71),delta=.00004)

    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(),"requires built C++ renderer")
    def test_camera_and_vehicles(self):
        stage=Stage()
        for name,near,side in [('courier',55.924,1),('overtake',57.446,-1),('tug',72.961,-1)]:
            take=stage.render(near-.5,1)
            u,d,p,_=take.wave(name)
            i=int(d.argmin())
            self.assertAlmostEqual(take.t[i],near,delta=.015)
            self.assertGreater(side*p[i],.5)
            self.assertTrue(np.all(u<take.t))
        take=stage.render(64,5)
        offset=(17,1,359)
        u,d,p,_=take.wave('carrier',offset)
        pos=stage.splines['carrier'](u)
        for k,basis in zip(offset,stage.hull_axes):
            pos+=k*stage.splines[basis](u)
        projected=np.linalg.norm(pos-stage.splines['listener'](take.t),axis=1)
        np.testing.assert_allclose(projected,d,atol=.001)
        self.assertTrue(np.all(np.abs(p)<1.001))


@unittest.skipUnless((ROOT/'build/meridian.exe').exists(), "requires built C++ renderer")
class OrbitalCabin(unittest.TestCase):
    def test_silhouette_and_proximity_are_different_cues(self):
        from orbital_sound import positions
        times,tracks=positions()
        nearest=np.argmin(tracks[:,:,0],axis=0)
        np.testing.assert_allclose(times[nearest], [2.98,3.02,3.11,3.31,3.42,4.78,6.53,7.84,8.8,10.04,13.34],atol=.033)
        pan=tracks[nearest,np.arange(len(nearest)),1]
        self.assertTrue(np.all(pan[:10]<-.3))
        self.assertGreater(pan[10],.1)
        self.assertGreater(tracks[:,10,0].min(),180000)
        for j in range(5,9):
            self.assertGreater(tracks[nearest[j]-120,j,2],.54)
            self.assertLess(tracks[nearest[j]+120,j,2],-.2)

    def test_cabin_detail_tracks_the_engine_and_rotunda_in_mono(self):
        from orbital_sound import positions,bracing
        from soundstage import band
        times,tracks=positions()
        x=bracing(times,tracks)
        self.assertEqual(x.shape,(12*RATE,2))
        self.assertTrue(np.isfinite(x).all())
        self.assertEqual(np.abs(x[-RATE//20:]).max(),0.)
        mono=x.mean(axis=1)
        mid=band(mono,360,1970)
        low=band(mono,23,90)
        self.assertGreater(np.linalg.norm(mid),4*np.linalg.norm(low))
        power=np.mean(mid.reshape(-1,RATE//10)**2,axis=1)
        self.assertGreater(power[20:40].mean(),.00018)
        self.assertGreater(power[76:90].mean(),.00018)
        self.assertAlmostEqual(power[:40].argmax()/10,times[tracks[:,1,0].argmin()],delta=.48)
        dome=times[tracks[:,8,0].argmin()]
        crest=7+power[70:100].argmax()/10
        self.assertLess(crest,dome-.18)
        self.assertGreater(crest,dome-1.05)
        self.assertGreater(np.linalg.norm(x[8*RATE:9*RATE,0]),np.linalg.norm(x[8*RATE:9*RATE,1]))

    def test_reject_incomplete_passage(self):
        from unittest.mock import patch
        from orbital_sound import positions
        with patch("orbital_sound.check_output",return_value=b"0,0,0\n1,0,0\n"):
            with self.assertRaisesRegex(ValueError,"Incomplete orbital"):
                positions()



@unittest.skipUnless((ROOT/'build/meridian.exe').exists(), "requires built C++ renderer")
class CarrierKeel(unittest.TestCase):
    def test_components_under_the_moving_hull(self):
        from keel_audio import layout
        wells,locks=layout()
        lit=wells[wells[:,4]==1]
        np.testing.assert_allclose(lit[:2,0],-lit[2:,0])
        np.testing.assert_allclose(lit[:2,2],lit[2:,2])
        self.assertTrue(np.all(np.diff(locks[:,2])>0))
        take=Stage().render(61,7)
        for row,beat in zip(lit,(64.42,66.19,64.44,66.19)):
            u,d,p,yaw=take.wave('carrier',row[:3])
            k=d.argmin()
            self.assertAlmostEqual(take.t[k],beat,delta=.035)
            self.assertGreater(yaw[k-RATE//3],.73)
            self.assertTrue(.5<p[k]*np.sign(row[0])<.93)
            self.assertLess(abs((take.t[k]-u[k])*C-d[k]),.001)
            self.assertTrue(0<np.min(np.diff(u))*RATE<.9)

    def test_pressure_rises_while_wells_are_visible(self):
        from keel_audio import underbody
        from soundstage import band
        stereo=np.zeros((RATE*10,2))
        def send(t,x,pan,level):
            i=round((t-60)*RATE)
            stereo[i:i+len(x),0]+=x*level*np.sqrt(.5-.5*pan)
            stereo[i:i+len(x),1]+=x*level*np.sqrt(.5+.5*pan)
        underbody(Stage(),send)
        self.assertTrue(np.all(np.isfinite(stereo)))
        self.assertLess(np.abs(stereo).max(),.35)
        self.assertEqual(np.abs(stereo[:RATE//2]).max(),0.)
        self.assertEqual(np.abs(stereo[-RATE//2:]).max(),0.)
        mono=stereo.mean(axis=1)
        mid=band(mono,550,2500)
        self.assertGreater(np.linalg.norm(mid),5*np.linalg.norm(band(mono,25,90)))
        for beat in (64.43,66.19):
            start=round((beat-60-.6)*RATE)
            a=stereo[start:start+RATE]
            self.assertLess(np.corrcoef(a.T)[0,1],.95)
            power=np.mean(mid[start:start+RATE].reshape(20,-1)**2,axis=1)
            self.assertGreater(power.max(),.00068)
            self.assertTrue(4<=power.argmax()<=10)
            self.assertGreater(power[5:10].mean(),2*power[-4:].mean())

    def test_reject_incomplete_layout(self):
        from unittest.mock import patch
        from keel_audio import layout
        with patch("keel_audio.check_output",return_value=b"0,0,0,0,0\n"):
            with self.assertRaisesRegex(ValueError,"Incomplete carrier"):
                layout()


if __name__=="__main__":
    unittest.main()
