import unittest
from unittest.mock import patch
import numpy as np
from platform_audio import boot, arrivals, contacts
from soundstage import ROOT, Stage, C, RATE

class Footsteps(unittest.TestCase):
    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(), 'requires renderer')
    def test_arrivals(self):
        poses=contacts()
        self.assertEqual(len(np.unique(poses[:,1])),5)
        self.assertGreater(len(poses),30)
        stage=Stage()
        direct=arrivals(stage,poses)
        glass=arrivals(stage,poses,49.48)
        self.assertTrue(np.all(glass[:,0]>direct[:,0]))
        mirror=poses[:,3:6].copy()
        mirror[:,0]=2*49.48-mirror[:,0]
        metres=np.linalg.norm(mirror-stage.splines['listener'](glass[:,0]),axis=1)
        self.assertLess(np.max(abs(glass[:,0]-poses[:,0]-metres/C)),1/RATE)
        self.assertTrue(np.all((direct[:,2]>=-1)&(direct[:,2]<=1)))
        dist=np.linalg.norm(poses[:,3:6]-stage.splines['listener'](direct[:,0]),axis=1)
        self.assertLess(np.max(abs(direct[:,0]-poses[:,0]-dist/C)),1/RATE)
        self.assertGreater(np.ptp(direct[:,2]),.4)
        self.assertLess(np.min(dist),8.)

    @unittest.skipUnless((ROOT/'build/meridian.exe').exists(), 'requires renderer')
    def test_one_contact_per_step(self):
        with patch("platform_audio.sp.check_output",return_value=(
                    b'45,310,1,47.78,1682.288,-2740,1.3,1.73\n'
                    b'45.02,310,1,47.78,1682.288,-2740,1.3,1.73\n')):
            with self.assertRaisesRegex(ValueError,'Broken walking cycle'):
                contacts()

    def test_limits(self):
        def hit(side):
            return boot(311,side,1.18,1.71,np.random.default_rng(152))
        a=hit(-1)
        self.assertEqual(len(a),round(.48*RATE))
        self.assertEqual(a[0],0)
        self.assertLess(abs(a[-1]),1.e-7)
        self.assertTrue(np.isfinite(a).all())
        self.assertGreater(np.std(a[:RATE//8]),.1)
        self.assertTrue(np.array_equal(a,hit(-1)))
        self.assertGreater(np.std(a-hit(1)),.01)
