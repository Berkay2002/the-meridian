import unittest
import numpy as np
from cloud_audio import RATE, check, crossings, sound

def air():
    rows=np.zeros((721,12))
    rows[:,0]=np.arange(len(rows))/120+6
    rows[:,1]=4150
    rows[:,2]=412
    rows[83:143,3:]=.78
    rows[506:571,3:]=.61
    return rows

class AirMix(unittest.TestCase):
    def test_dry(self):
        track=air()
        track[:,3:]=0
        self.assertEqual(list(crossings(track)),[])
        sound(track,lambda *_:self.fail("Unexpected wet noise"))

    def test_invalid_export(self):
        for j,k,v in [(3,0,9),(210,1,np.nan),(7,2,-1),(415,5,1.3),(14,7,-.1)]:
            t=air()
            t[j,k]=v
            with self.assertRaises(ValueError):check(t)
        with self.assertRaises(ValueError):check(air()[:,:11])

    def test_scattering(self):
        track=air()
        def render():
            mix=np.zeros((RATE*7,2))
            def send(t,x,pan,level):
                i=round((t-6)*RATE)
                self.assertGreaterEqual(i,0)
                self.assertLessEqual(i+len(x),len(mix))
                self.assertLessEqual(np.max(abs(pan)),1)
                for k,s in enumerate((-1,1)):
                    mix[i:i+len(x),k]+=level*x*np.sqrt(.5+.5*pan*s)
            sound(track,send)
            return mix
        a=render()
        self.assertTrue(np.array_equal(a,render()))
        self.assertTrue(np.isfinite(a).all())
        self.assertFalse(a[:RATE//2].any())
        self.assertFalse(a[3*RATE:4*RATE].any())
        self.assertFalse(a[6*RATE:].any())
        self.assertGreater(np.std(a[RATE:RATE+RATE//5]),.025)
        self.assertGreater(np.std(a[round(4.4*RATE):round(4.6*RATE)]),.02)
        self.assertGreater(np.std(a[:,0]-a[:,1]),.009)
        self.assertLess(np.max(np.abs(a)),.52)
