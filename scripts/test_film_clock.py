import contextlib, io, json, os, re, sys, tempfile, unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch
import numpy as np
from scipy.io import wavfile
import budget, delivery, film, redub, sections
from film import ADDED, COUNT, DEPTHS_SAMPLES, FPS, LEAVE, LEAVE_FADE, RATE, REJOIN, REJOIN_FADE, SAMPLES, STORY_SAMPLES, record

def tone(samples,level):
    return np.full((samples,2),level,dtype=np.float32)

class FilmClock(unittest.TestCase):
    def test_python_and_camera_share_one_clock(self):
        header=Path("camera/film.h").read_text()
        clock={k:float(v) for k,v in re.findall(r"(\w+) = (\d+)[,;]",header)}
        self.assertEqual([clock[k] for k in ("leave","rejoin","added","fps")],[LEAVE,REJOIN,ADDED,FPS])
        self.assertEqual(clock["length"]*FPS,COUNT)
        self.assertEqual((COUNT,COUNT//sections.BLOCK,COUNT%sections.BLOCK),(4032,42,0))
        self.assertEqual((SAMPLES,STORY_SAMPLES,DEPTHS_SAMPLES),(8064000,6912000,1584000))

    def test_every_camera_file_changes_the_job(self):
        self.assertLessEqual({Path(f"camera/{n}.h") for n in ("path","film","depths")},set(film.sources()))

class Splice(unittest.TestCase):
    def setUp(self):
        self.story=np.random.default_rng(2280).standard_normal((STORY_SAMPLES,2),dtype=np.float32)
        self.a=round((LEAVE-LEAVE_FADE/2)*RATE)
        self.b=round((REJOIN+REJOIN_FADE/2)*RATE)

    def test_story_is_untouched_outside_the_fades(self):
        out=film.splice(self.story,tone(DEPTHS_SAMPLES,.25),film.equal_power)
        self.assertEqual(out.shape,(8064000,2))
        self.assertTrue(np.array_equal(out[:self.a],self.story[:self.a]))
        self.assertTrue(np.array_equal(out[self.b:],self.story[self.b-ADDED*RATE:]))
        inside=out[self.a+round(LEAVE_FADE*RATE):self.b-round(REJOIN_FADE*RATE)]
        self.assertTrue((inside==.25).all())

    def test_fades_keep_their_sum_and_centre_on_the_joins(self):
        for crossfade,power in ((film.equal_gain,1),(film.equal_power,2)):
            with self.subTest(crossfade.__name__):
                story=film.splice(tone(STORY_SAMPLES,1),tone(DEPTHS_SAMPLES,0),crossfade)
                depths=film.splice(tone(STORY_SAMPLES,0),tone(DEPTHS_SAMPLES,1),crossfade)
                self.assertLess(np.max(np.abs(story**power+depths**power-1)),1e-6)
                for join in (LEAVE,REJOIN):
                    self.assertAlmostEqual(float(story[join*RATE,0]),.5**(1/power),delta=1e-4)
                self.assertLess(np.max(np.abs(np.diff(story,axis=0))),1e-4)

    def test_wrong_lengths_are_refused(self):
        with self.assertRaises(ValueError):film.splice(self.story[:-1],tone(DEPTHS_SAMPLES,0),film.equal_gain)

class Prints(unittest.TestCase):
    def setUp(self):
        private=tempfile.TemporaryDirectory(dir="build")
        self.addCleanup(private.cleanup)
        self.path=Path(private.name).absolute()
        self.audio=self.path/"audio"
        self.audio.mkdir()
        for module in (film,redub,delivery,sections):
            change=patch.object(module,"OUT",self.path)
            change.start()
            self.addCleanup(change.stop)
        change=patch.dict(os.environ,MERIDIAN_AUDIO=str(self.audio))
        change.start()
        self.addCleanup(change.stop)

    def stems(self,names,samples):
        for name in names:wavfile.write(self.audio/f"{name}.wav",RATE,tone(samples,.1))

    def job(self,name,**spec):
        folder=self.path/name
        folder.mkdir()
        record(folder/"spec.json",dict(src="lens",samples=16,width=1920,**spec))
        return folder

    def mix(self,name):
        folder=self.path/name
        folder.mkdir(exist_ok=True)
        said=io.StringIO()
        with patch("film.loudness",return_value=dict(input_i="-20.5")),contextlib.redirect_stderr(said),contextlib.redirect_stdout(io.StringIO()):
            film.mix(folder)
        return folder,said.getvalue()

    def test_missing_underworld_sound_is_loud_and_never_in_production(self):
        self.stems(("music","effects"),STORY_SAMPLES)
        folder,said=self.mix("preview")
        self.assertEqual(said.count("PLACEHOLDER SOUND"),2)
        self.assertEqual(json.loads((folder/"audio.json").read_bytes())["placeholders"],["music","effects"])
        quiet=film.readwav(folder/"mix.wav")[100*RATE:120*RATE]
        self.assertLess(np.max(np.abs(quiet)),.05)
        with patch("delivery.loudness"):
            self.assertLess(delivery.audit_audio(folder)["quietest_two_seconds_db"],-40)
        self.stems(("depths-music",),DEPTHS_SAMPLES)
        with self.assertRaisesRegex(FileNotFoundError,"depths-effects.wav"):self.mix("master")
        self.assertFalse(any((self.path/"master").iterdir()))
        record(folder/"spec.json",dict(count=COUNT))
        with patch.object(sys,"argv",["delivery.py","--master","preview"]),self.assertRaisesRegex(ValueError,"placeholders"):
            delivery.main()

    def test_rides_follow_story_time(self):
        self.stems(("music","effects"),STORY_SAMPLES)
        self.stems(("depths-music","depths-effects"),DEPTHS_SAMPLES)
        folder,said=self.mix("master")
        self.assertEqual(said,"")
        self.assertEqual(json.loads((folder/"audio.json").read_bytes())["placeholders"],[])
        music,effects=(film.readwav(folder/f"{name}.wav")[:,0] for name in ("music","effects"))
        self.assertEqual(len(music),8064000)
        for seconds,level in [(57.36,.67),(76.4,.45),(103.15+ADDED,.81),(140+ADDED,1)]:
            self.assertAlmostEqual(float(music[round(seconds*RATE)]/music[0]),level,delta=1e-4)
        for seconds,level in [(86,1.22),(104+ADDED,.85),(135+ADDED,1.12)]:
            self.assertAlmostEqual(float(effects[round(seconds*RATE)]/effects[0]),level/.78,delta=1e-4)
        for join,level in ((LEAVE,1),(REJOIN,.86-.05/1.44)):
            self.assertAlmostEqual(float(music[join*RATE]/music[0]),level,delta=1e-4)
        self.assertAlmostEqual(float(effects[LEAVE*RATE]/effects[0]),1.157/.78*2**.5,delta=1e-4)

    def test_stems_of_the_wrong_clock_are_refused(self):
        self.stems(("music","effects"),SAMPLES)
        with self.assertRaisesRegex(ValueError,"6912000"):self.mix("preview")
        self.stems(("music","effects"),STORY_SAMPLES)
        self.stems(("depths-music","depths-effects"),31*RATE)
        with self.assertRaisesRegex(ValueError,"1584000"):self.mix("preview")
        with self.assertRaisesRegex(ValueError,"8064000"):film.readwav(self.audio/"music.wav")

    def test_old_prints_are_refused(self):
        old=self.job("review-3",count=3456,rate=24)
        excerpt=self.job("old-excerpt",first=2700,last=2800)
        with self.assertRaisesRegex(ValueError,"3456 frames"):sections.measured_review(old)
        with self.assertRaisesRegex(ValueError,"unknown frames"):budget.read_job(excerpt)
        with self.assertRaisesRegex(ValueError,"3456 frames"):film.encode(SimpleNamespace(name="review-3"))
        with self.assertRaisesRegex(ValueError,"3456 frames"):self.mix("review-3")
        self.assertEqual([p.name for p in old.iterdir()],["spec.json"])
        for name in ("review-3","old-excerpt"):
            with patch.object(sys,"argv",["redub.py",name,"fresh"]),self.assertRaisesRegex(ValueError,"This film has 4032"):
                redub.main()
        self.assertFalse((self.path/"fresh").exists())
        self.assertFalse(film.same_job(old/"spec.json",dict(src="lens",samples=16,width=1920,count=COUNT,rate=24)))
        with patch.object(sys,"argv",["delivery.py","--master","review-3"]),self.assertRaisesRegex(ValueError,"3456 frames"):
            delivery.main()

    def test_old_movies_and_stems_are_refused(self):
        streams=[dict(width=1920,height=1080,r_frame_rate="24/1",nb_frames="3456"),dict(sample_rate="48000",channels=2,duration="144.0")]
        with patch("film.run",return_value=SimpleNamespace(stdout=json.dumps(dict(streams=streams)))):
            with self.assertRaisesRegex(ValueError,"has 3456 frames"):film.verify(self.path/"old.mp4")
        self.job("screening",count=COUNT)
        mastered=self.path/"mix-old"
        mastered.mkdir()
        wavfile.write(mastered/"mix.wav",RATE,tone(STORY_SAMPLES,.1))
        with patch("redub.check_section"),patch.object(sys,"argv",["redub.py","screening","fresh","--stems",str(mastered)]):
            with self.assertRaisesRegex(ValueError,"8064000"):redub.main()
        self.assertFalse((self.path/"fresh").exists())
        self.assertEqual(redub.placeholders(mastered),"unknown")

if __name__=="__main__":unittest.main()
