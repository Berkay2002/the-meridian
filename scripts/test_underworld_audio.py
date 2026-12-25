import unittest
from unittest.mock import patch
import numpy as np
from platform_audio import arrivals
from soundstage import C, RATE, ROOT, Stage, market_recording, weigh_in
from underworld_audio import layout, crossings, shoe_leather, contact_recording, passage, lashings

class FieldAudio(unittest.TestCase):
    def test_strikes(self):
        sounds=shoe_leather()
        def hit(person,step):
            return contact_recording(sounds,person,step,1,np.random.default_rng(763))
        a=hit(1,3)
        self.assertTrue(np.array_equal(a,hit(1,3)))
        self.assertGreater(np.std(a-hit(1,1)),.03)
        self.assertGreater(np.std(a-hit(0,3)),.03)
        for who in range(2):
            for k in range(8):
                step=hit(who,k)
                self.assertEqual(step[0],0)
                self.assertEqual(step[-1],0)
                self.assertLess(np.argmax(abs(step)>.17),.058*RATE)
                self.assertGreater(np.std(step[:RATE//8]),.127)
                self.assertLess(np.std(step),.38)

    def test_missing_rings(self):
        with patch("underworld_audio.check_output",return_value=b"2,0,0,0,2,1,1\n3,0,1,86,0,0,2\n"):
            with self.assertRaisesRegex(ValueError,"Incomplete patrol"):
                layout()

@unittest.skipUnless((ROOT/'build/meridian.exe').exists(), 'requires renderer')
class UnderworldAudio(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.stage=Stage()

    def test_footsteps_cross_left(self):
        strikes,_,_,gate=layout()
        audible=strikes[strikes[:,0]<92]
        direct=arrivals(self.stage,audible)
        echo=arrivals(self.stage,audible,gate[1])
        self.assertTrue(np.all(echo[:,0]>direct[:,0]))
        self.assertLess(np.max(abs(direct[:,1]/C+audible[:,0]-direct[:,0])),1/RATE)
        for id_ in (0,1):
            t,d,pan,_=direct[audible[:,1]==id_].T
            self.assertGreaterEqual(((d<17)&(t<87.65)).sum(),4)
            self.assertLess(pan[(t>88)&(t<88.65)].max(),-.84)
            self.assertLess(d.min(),8.)

    def test_levels(self):
        _,rings,deck,gate=layout()
        moments=crossings(self.stage,np.r_[deck[1],rings[::-1,0,1]])
        self.assertTrue(np.all(np.diff(moments)>.16))
        self.assertAlmostEqual(moments[0],80.69,places=2)
        self.assertAlmostEqual(moments[-1],84.74,places=2)
        t=self.stage.render(81,3)
        _,d,pan,_=t.wave('freight_car',(-3.674,4.67,.38))
        self.assertGreater(pan[d.argmin()],.73)
        self.assertLess(abs(t.t[d.argmin()]-82.60),.04)
        door=self.stage.splines['permit_gate']
        self.assertLess(abs(door(gate[0]-.05,1)[2]),.01)
        self.assertGreater(door(gate[0]+.43,1)[2],2)

    def test_porter(self):
        take=self.stage.render(86,6)
        clock,d,pan,facing=take.wave('barrow')
        nearest=d.argmin()
        self.assertAlmostEqual(take.t[nearest],89.41168,delta=.0001)
        self.assertAlmostEqual(clock[nearest],89.39006,delta=.0001)
        self.assertAlmostEqual(d[nearest],7.41852,delta=.001)
        self.assertLess(d[nearest],8)
        self.assertGreater(d[nearest],7)
        self.assertGreater(facing[nearest],.61)
        self.assertLess(abs(pan[round(1.7*RATE)]),.035)
        self.assertLess(pan[round(4.5*RATE)],-.84)
        self.assertLess(abs(clock+d/C-take.t).max(),1/RATE)

    def test_lashings(self):
        times=lashings(self.stage)
        roll=self.stage.splines['loadbed'](times)[:,0]
        self.assertEqual(len(times),9)
        self.assertTrue((np.diff(times)>.02).all())
        self.assertTrue(.38<roll[3]<.44)
        self.assertGreater(roll[1],.27)
        self.assertLess(roll[6],-.015)
        self.assertLess(abs(roll[-1]),.001)
        self.assertTrue(87.2<times[0]<87.6)
        self.assertTrue(89.98<times[-1]<90.7)

    def test_scales(self):
        arrivals=[]
        def record(start,sound,pan,gain):
            peak=np.argmax(abs(sound))
            arrivals.append((start+peak/RATE,pan[peak],gain*abs(sound[peak])))
        weigh_in(self.stage,record,market_recording()[1])
        direct,echo=arrivals
        self.assertTrue(87.76<direct[0]<87.95)
        self.assertGreater(direct[1],.86)
        self.assertTrue(.05<direct[2]<.2)
        self.assertLess(echo[1],-.81)
        self.assertTrue(.08<echo[0]-direct[0]<.16)
        self.assertLess(echo[2],.24*direct[2])

    def test_passage(self):
        mix=np.zeros((14*RATE,2))
        def send(start,data,pan,gain):
            lo=round((start-78)*RATE)
            self.assertTrue(np.isfinite(data).all())
            self.assertGreaterEqual(lo,0)
            self.assertLessEqual(lo+len(data),len(mix))
            block=mix[lo:lo+len(data)]
            block[:,0]+=data*gain*np.sqrt(.5-.5*np.clip(pan,-1,1))
            block[:,1]+=data*gain*np.sqrt(.5+.5*np.clip(pan,-1,1))
        passage(self.stage,np.zeros((92*RATE,2),dtype=np.float32),send)
        def rms(a,b):
            return np.sqrt(np.mean(mix[round((a-78)*RATE):round((b-78)*RATE)]**2,axis=0))
        left,right=rms(82.46,82.74)
        self.assertGreater(right,left*1.35)
        left,right=rms(87.76,88.66)
        self.assertGreater(left,right*1.43)
        self.assertLess(np.max(abs(mix)),.5)
        self.assertLess(rms(85,85.22).mean(),.003)
        self.assertTrue((rms(86.1,87.6)>.005).all())
