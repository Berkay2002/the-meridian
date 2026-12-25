import re
import tempfile
import unittest
import wave
from pathlib import Path

import numpy as np

import depths_audio as depths
from depths_audio import (CUES,FIRST,GROUND,LAST,LENS,PATROL,PATROL_EPOCH,PLACES,RATE,ROOT,SEARCH_AIM,Depths,
                          beam_on_lens,crossings,drip,falling_drops,lens,opening,patrol_steps,search_lamp)
from film import DEPTHS_SAMPLES,LEAVE,LEAVE_FADE,readwav
from soundstage import Stage

CAMERA=ROOT/'camera/depths.h'
LAYOUT=ROOT/'src/depths_layout.h'


def loudness(x):
    return 10*np.log10(np.mean(x**2)+1e-14)


def keys(source,name):
    rows=re.search(name+r'\[\]\s*=\s*\{(.*?)\};',source,re.S).group(1)
    return [tuple(map(float,row.split(','))) for row in re.findall(r'\{([^{}]*)\}',rows)]


def constant(source,name):
    return float(re.search(r'\b'+name+r'\s*=\s*(-?[\d.]+)',source).group(1))


def check_camera(case,source):
    for axis,name in dict(x='kX',y='kY',z='kZ',yaw='kYaw',pitch='kPitch',roll='kRoll').items():
        np.testing.assert_allclose(LENS[axis],keys(source,name),err_msg=axis)
    case.assertEqual(constant(source,'kLetGo'),depths.LETS_GO)
    case.assertEqual(constant(source,'kPickUp'),depths.PICKS_UP)


def check_layout(case,source):
    for cue,name in dict(lamp_fails='bulkheadFails',tube_catches='tubeCatches',step_back='stepBack',door_shuts='doorShuts',
                         strike='strike',shutter_shuts='slitDark',caught='caught',beam_leaves='beamLeaves').items():
        case.assertAlmostEqual(CUES[cue],constant(source,name),msg=cue)
    for ours,name in ((GROUND,'ground'),(depths.VAULT,'vault'),(depths.MOUTH[0],'mouthX'),(depths.MOUTH[1],'mouthZ'),
                      (depths.DEAD_END,'back'),(PATROL_EPOCH,'patrolEpoch')):
        case.assertAlmostEqual(ours,constant(source,name),msg=name)


class Set(unittest.TestCase):
    @unittest.skipUnless('kYaw' in CAMERA.read_text(),"the underworld's own camera is not merged yet")
    def test_camera_follows_the_picture(self):
        check_camera(self,CAMERA.read_text())

    @unittest.skipUnless(LAYOUT.exists(),"the underworld's set is not merged yet")
    def test_cues_follow_the_picture(self):
        check_layout(self,LAYOUT.read_text())

    def test_the_street_shrinks_to_a_hole(self):
        share=opening(np.array([4.,0,-1,-13,-40,-78]))
        self.assertTrue(np.all(share[:2]==1))
        self.assertTrue(np.all(np.diff(share[1:])<0))
        self.assertLess(share[-1],.004)

    def test_drops_land_where_the_shader_hash_puts_them(self):
        landings={k:[] for k in (0,14,109)}
        for at,k,place,height in falling_drops(102.6,121.4):
            self.assertEqual(place[1],GROUND)
            if k in landings:landings[k].append((at,place[0],place[2]))
        for k,x,z,times in ((0,-1.2756,-7.2793,(102.92167,107.3125,111.70333)),
                            (14,-1.0295,-1.5847,(105.09417,109.63,114.16542,118.70125)),
                            (109,-1.8233,-22.5153,(104.42125,107.62292,110.82458,114.02625,117.22792,120.42958))):
            found=np.array(landings[k])
            np.testing.assert_allclose(found[:len(times),0],times,atol=.001)
            np.testing.assert_allclose(found[:,1:],np.broadcast_to((x,z),(len(found),2)),atol=.0002)

    def test_search_lamp_finds_the_camera_once(self):
        t=np.arange(112.4,117.4,1/240)
        eye=np.stack([np.interp(t,(112.5,114.6,116.6),(-.9,-1.7,-1.2)),np.full(len(t),GROUND+1.6),
                      np.interp(t,(112.5,114.9,117.2),(-27.4,-19.6,-6.6))],axis=1)
        glare=beam_on_lens(t,eye)
        self.assertLess(abs(t[glare.argmax()]-CUES['caught']),.12)
        self.assertGreater(glare.max(),.8)
        self.assertLess(glare[abs(t-CUES['caught'])>.7].max(),.05)
        self.assertTrue(np.all(search_lamp(t)[:,1]>GROUND+7))


class Stem(unittest.TestCase):
    def test_saved_as_the_film_reads_it(self):
        self.assertEqual(round((LAST-FIRST)*RATE),DEPTHS_SAMPLES)
        self.assertEqual(FIRST,LEAVE-LEAVE_FADE/2)
        sound=np.random.default_rng(1).uniform(-.7,.7,(DEPTHS_SAMPLES,2))
        with tempfile.TemporaryDirectory() as folder:
            path=Path(folder)/'stem.wav'
            depths.save(path,sound)
            with wave.open(str(path)) as saved:
                self.assertEqual((saved.getnchannels(),saved.getsampwidth(),saved.getframerate()),(2,3,RATE))
            np.testing.assert_allclose(readwav(path,DEPTHS_SAMPLES),sound,atol=1.3e-7)
            for broken in (sound*2,sound*np.nan):
                with self.assertRaises(ValueError):depths.save(path,broken)

    def test_drips_are_short_and_differ(self):
        g=np.random.default_rng(5)
        for kind in ('pool','iron'):
            first,second=drip(kind,g),drip(kind,g)
            self.assertLess(abs(np.corrcoef(first,second)[0,1]),.5)
            self.assertLess(abs(first[-480:]).max(),.02*abs(first).max())


@unittest.skipUnless((ROOT/'build/meridian.exe').exists(),"requires built C++ renderer")
class Scene(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.stage=Stage()

    def part(self,sound,a,b):
        return sound[round((a-FIRST)*RATE):round((b-FIRST)*RATE)]

    def test_lens_joins_the_present_take(self):
        t,path=lens(self.stage)
        for film,story in ((95.,95.),(126.,102.),(94.,94.),(127.,103.)):
            i=np.searchsorted(t,film-1e-6)
            np.testing.assert_allclose(path[0,i],self.stage.splines['listener'](story),atol=.002)
            np.testing.assert_allclose(path[2,i],self.stage.splines['forward'](story),atol=.0002)
        for axis in path[1:]:np.testing.assert_allclose(np.linalg.norm(axis,axis=1),1,atol=1e-9)

    def test_falls_and_rises_through_the_street_on_time(self):
        scene=Depths(self.stage)
        for first,last,when in ((97.6,104.4,98.47),(120.4,123.,122.51)):
            t=np.linspace(first,last,40001)
            self.assertAlmostEqual(t[abs(scene.eye(t)[:,1]).argmin()],when,delta=.01)
        heights,times=crossings(scene.eye,97.6,104.4)
        self.assertEqual(len(heights),len(depths.LEDGES))
        self.assertTrue(np.all(np.diff(heights)*np.diff(times)<0))

    def test_the_market_is_taken_away_and_bursts_back(self):
        scene=Depths(self.stage)
        scene.upper_street()
        scene.through_the_hole()
        street=scene.dry.sound
        falling=[loudness(self.part(street,a,a+1)) for a in (96,99,101,103)]
        self.assertTrue(np.all(np.diff(falling)<-4),falling)
        self.assertLess(abs(self.part(street,105,121)).max(),1e-5)
        def width(x):return loudness(x[:,0]-x[:,1])-loudness(x.sum(axis=1))
        self.assertLess(width(self.part(street,100.5,102)),width(self.part(street,94,97))-3)
        level=np.array([loudness(self.part(street,a,a+.05)) for a in np.arange(121,125,.05)])
        self.assertLess(abs(121+.05*level.argmax()-122.51),.12)
        self.assertTrue(.5<.05*np.sum(level>level.max()-24)<1.4)

    def test_boots_pass_on_the_right(self):
        scene,again=Depths(self.stage),Depths(self.stage)
        scene.patrol()
        again.patrol()
        np.testing.assert_array_equal(scene.dry.sound,again.dry.sound)
        boots=self.part(scene.dry.sound,115.6,116.6)
        left,right=np.mean(boots**2,axis=0)
        self.assertGreater(right,4*left)
        near=[loudness(self.part(scene.dry.sound,a,a+1)) for a in (113,115.6,118)]
        self.assertGreater(near[1],near[0]+5)
        self.assertGreater(near[1],near[2]+5)
        steps=[step[0] for step in sorted(patrol_steps(112.4,119.6),key=lambda step:step[0])]
        self.assertGreater(len(steps),20)
        closest=min(np.linalg.norm(scene.eye(at)-place) for at,who,side,place in patrol_steps(112.4,119.6))
        self.assertTrue(2<closest<5)

    def test_the_lamp_is_loudest_when_it_finds_the_camera(self):
        scene=Depths(self.stage)
        scene.searchlight()
        buzz=[loudness(self.part(scene.beam.sound,a,a+.2)) for a in np.arange(113,117.4,.2)]
        self.assertLess(abs(113.1+.2*np.argmax(buzz)-CUES['caught']),.3)
        self.assertGreater(max(buzz),np.median(buzz)+9)
        self.assertGreater(scene.glare.max(),.8)
        self.assertEqual(self.part(scene.glare,94,112).max(),0)

    def test_a_sound_arrives_from_its_place(self):
        scene=Depths(self.stage)
        click=np.zeros(4800)
        click[0]=1
        for at,place in ((CUES['door_shuts'],PLACES['doorway']),(CUES['cough'],PLACES['hunched']),(CUES['sheet'],PLACES['sheet'])):
            scene.dry.sound[:]=0
            scene.put(click,at,place,1.,echoes=False)
            heard=FIRST+abs(scene.dry.sound).sum(axis=1).argmax()/RATE
            self.assertAlmostEqual(heard-at,np.linalg.norm(scene.eye(heard)-place)/depths.C,delta=.002)
            left,right=np.sum(scene.dry.sound**2,axis=0)
            side=np.dot(scene.film.splines['right'](heard),np.array(place)-scene.eye(heard))
            self.assertEqual(right>left,side>0)


if __name__=='__main__':
    unittest.main()
