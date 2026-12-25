import tempfile
import time
import unittest
from pathlib import Path
from sections import COUNT, digest, measurements, measured_review, publish, record, valid_section
from budget import budget, probes
from unittest.mock import patch
from sections import frame_timings, render_timed, missing_timings
from sections import BLOCK, GIB, render_reserve, require_room, verified_sizes
from sections import roll_scratch, HD_SECTION_LIMIT, grade_frames

class Recovery(unittest.TestCase):
    def setUp(self):
        private=tempfile.TemporaryDirectory(dir="build")
        self.addCleanup(private.cleanup)
        self.path=Path(private.name)

    def test_incomplete_png_metadata_is_not_a_valid_still(self):
        from delivery import verify_still
        with patch("delivery.run") as ffprobe:
            for meta in ('{"streams":[]}', '{"streams":[{"codec_name":"png","width":3840,"height":2160}]}'):
                ffprobe.return_value.stdout=meta
                with self.assertRaisesRegex(ValueError,"PNG"):verify_still(self.path/"bad.png")

    def test_gallery_keeps_full_precision_before_scratch_rolls(self):
        from sections import capture_stills
        from delivery import captured,capture_path,deliver_still
        spec=dict(src="lens",width=3840,samples=40,stills=[0,19,167])
        spool=self.path/"scratch"
        spool.mkdir()
        (spool/"00000.exr").write_bytes(b"first")
        (spool/"00019.exr").write_bytes(b"drive")
        calls=[]
        renders=[]
        def draw(spool,width,n,dest,pixels):
            calls.append((n,pixels))
            self.assertEqual(width,3840)
            dest.write_bytes((spool/f"{n:05d}.exr").read_bytes())
        def render(spool,width,frames,samples,log,scratch):
            renders.append(frames)
            self.assertEqual((samples,scratch),(40,True))
            for n in frames:(spool/f"{n:05d}.exr").write_bytes(b"drive")
        with patch("sections.render_timed",side_effect=render),patch("sections.grade_still",side_effect=draw):
            with patch("sections.require_room"):
                capture_stills(self.path,spec,0)
                self.assertEqual(calls,[(0,"rgb48be"),(19,"rgb48be")])
                self.assertEqual(renders,[])
                png=capture_path(self.path,19)
                self.assertTrue(captured(png,spec,19))
                self.assertFalse(captured(png,dict(spec,samples=24),19))
                self.assertFalse(captured(png,spec,0))
                self.assertFalse(capture_path(self.path,167).exists())
                roll_scratch(spool,0,{0:1,96:1})
                self.assertFalse(any(spool.iterdir()))
                capture_stills(self.path,spec,0,True)
                self.assertEqual(renders,[])
                png.write_bytes(b"torn")
                output=self.path/"orbit.png"
                with self.assertRaisesRegex(ValueError,"recover"):
                    deliver_still(self.path,spec,None,19,output)
                self.assertFalse(output.exists())
                capture_stills(self.path,spec,0,True)
                self.assertEqual(renders,[[19]])
                self.assertEqual(len(calls),3)
                self.assertEqual(next(png.parent.glob("*.unverified-*.png")).read_bytes(),b"torn")
                with patch("delivery.verify_still") as verify:
                    deliver_still(self.path,spec,None,19,output)
                    verify.assert_called_once()
                self.assertEqual(output.read_bytes(),b"drive")

    def test_gallery_rejects_shared_output(self):
        from delivery import capture_path
        source=self.path/"preserved.png"
        source.write_bytes(b"saved")
        name=capture_path(self.path,0)
        name.parent.mkdir()
        name.hardlink_to(source)
        with self.assertRaisesRegex(ValueError,"Unexpected still"):
            capture_path(self.path,0)
        self.assertEqual(source.read_bytes(),b"saved")

    def test_sparse_study_restarts_after_a_failed_grade(self):
        from studies import png_only,SLOTS
        frames=[4+11*i for i in range(SLOTS+2)]
        slots=[]
        def render(spool,width,batch,samples,log,scratch):
            self.assertTrue(scratch)
            with log.open("a") as out:
                for n in batch:
                    slot=spool/f"{n:05d}.exr.part"
                    slots.append((n,slot.read_bytes() if slot.exists() else None))
                    slot.write_bytes(str(n).encode())
                    slot.replace(slot.with_suffix(""))
                    out.write(f"frame {n} gpu+queue 0.62s usedMiB 7340\n")
        broken=[frames[2]]
        def grade(spool,width,n,dest):
            if broken and n==broken[0]:
                broken.clear()
                raise RuntimeError("Bad PNG")
            dest.write_bytes((spool/f"{n:05d}.exr").read_bytes())
        with patch("studies.render_timed",side_effect=render),patch("studies.grade_still",side_effect=grade):
            with patch("studies.require_room"):
                with self.assertRaisesRegex(RuntimeError,"Bad PNG"):png_only(self.path,1920,frames,24)
                spool=self.path/"scratch"
                self.assertEqual((spool/f"{frames[2]:05d}.exr").read_bytes(),str(frames[2]).encode())
                self.assertEqual((spool/f"{frames[SLOTS]:05d}.exr.part").read_bytes(),str(frames[0]).encode())
                slots.clear()
                png_only(self.path,1920,frames,24)
                self.assertEqual([x for x,_ in slots],frames[2:])
                self.assertFalse(any(spool.iterdir()))
                slots.clear()
                png_only(self.path,1920,frames,24)
                self.assertEqual(slots,[])
                png=self.path/f"{frames[0]:05d}.png"
                png.write_bytes(b"damaged")
                png_only(self.path,1920,frames,24)
                self.assertEqual(slots,[(frames[0],None)])
                self.assertEqual(png.read_bytes(),str(frames[0]).encode())
                self.assertEqual(next(self.path.glob("*.unverified-*.png")).read_bytes(),b"damaged")

    def test_png_only_reserves_the_whole_study_and_one_batch(self):
        from studies import png_only,study_space,SLOTS
        pixels=3840*2160
        self.assertEqual(study_space(3840,2),2*GIB+pixels*24)
        self.assertEqual(study_space(3840,72),2*GIB+pixels*(SLOTS*8+72*4))
        with patch("sections.shutil.disk_usage") as usage,patch("studies.render_timed") as render:
            usage.return_value.free=study_space(3840,72)-1
            with self.assertRaises(OSError):png_only(self.path,3840,list(range(72)),24)
            render.assert_not_called()

    def test_completed_clips_reduce_remaining_reserve(self):
        self.assertEqual(render_reserve(3840,[]),42*GIB)
        self.assertEqual(render_reserve(1920,[]),9*GIB)
        clips=[]
        free=44*GIB
        while len(clips)<COUNT//BLOCK:
            self.assertGreaterEqual(free,render_reserve(3840,clips))
            clips.append(396*1024**2)
            free-=clips[-1]
        self.assertEqual(render_reserve(3840,clips),sum(clips)+2*GIB)
        self.assertGreaterEqual(free,render_reserve(3840,clips))

    def test_hd_reserve_covers_repeated_peak_and_rises_on_a_larger_clip(self):
        target=render_reserve(1920,[])
        peak=41*1024**2
        for count in range(COUNT//BLOCK+1):
            self.assertGreaterEqual(target-count*peak,render_reserve(1920,[peak]*count))
        large=124*1024**2
        high=render_reserve(1920,[peak,large])
        outstanding=large*(COUNT//BLOCK-2)
        self.assertGreaterEqual(high,peak+large+2*outstanding+2*GIB)
        self.assertGreater(high,target)

    def test_scratch_waits_for_section_and_keeps_interrupted_slots(self):
        rendered=self.path/"00000.exr"
        rendered.write_bytes(b"frame")
        with self.assertRaises(ValueError):roll_scratch(self.path,0,{})
        self.assertTrue(rendered.is_file())
        (self.path/"00001.exr").write_bytes(b"previous")
        (self.path/"00002.exr").write_bytes(b"earlier")
        (self.path/"00097.exr.part").write_bytes(b"in progress")
        (self.path/"00098.exr").write_bytes(b"new")
        roll_scratch(self.path,0,{0:53})
        roll_scratch(self.path,0,{0:53})
        self.assertFalse(rendered.exists())
        self.assertEqual((self.path/"00096.exr.part").read_bytes(),b"frame")
        self.assertEqual((self.path/"00097.exr.part").read_bytes(),b"in progress")
        self.assertEqual((self.path/"00098.exr").read_bytes(),b"new")
        self.assertFalse((self.path/"00098.exr.part").exists())

    def test_scratch_skips_completed_sections_and_rejects_shared_files(self):
        frame=self.path/"00000.exr"
        frame.write_bytes(b"frame")
        roll_scratch(self.path,0,{0:53,96:67})
        self.assertFalse(list(self.path.iterdir()))
        frame.write_bytes(b"frame")
        (self.path/"link").hardlink_to(frame)
        with self.assertRaises(ValueError):roll_scratch(self.path,0,{0:53})
        self.assertEqual(frame.read_bytes(),b"frame")

    def test_bounded_preview_reserves_both_copies_and_rejects_uhd(self):
        limit=HD_SECTION_LIMIT
        for n in range(COUNT//BLOCK+1):
            space=render_reserve(1920,[limit]*n,True)
            self.assertGreaterEqual(space,(2*COUNT//BLOCK-n)*limit+2*GIB)
        with self.assertRaises(ValueError):render_reserve(3840,[],True)
        with self.assertRaises(ValueError):render_reserve(1920,[limit+1],True)

    def test_bounded_preview_retries_only_oversized_sections(self):
        def fake(folder,width,first,last,tmp,limited=False):
            tmp.write_bytes(b"123" if limited else b"12345")
        with patch("sections.encode_frames",side_effect=fake) as encode,patch("sections.check_section") as verify:
            with patch("sections.HD_SECTION_LIMIT",4):
                grade_frames(self.path,1920,0,95,self.path/"a.mov",True)
                self.assertEqual(encode.call_count,2)
                self.assertTrue(encode.call_args.kwargs["limited"])
                self.assertEqual((self.path/"a.mov").read_bytes(),b"123")
            grade_frames(self.path,1920,0,95,self.path/"b.mov",True)
            self.assertEqual(encode.call_count,3)
            self.assertEqual(verify.call_count,2)
            with patch("sections.HD_SECTION_LIMIT",2):
                with self.assertRaises(ValueError):grade_frames(self.path,1920,0,95,self.path/"c.mov",True)
            self.assertFalse((self.path/"c.mov").exists())
            self.assertEqual(verify.call_count,2)

    def test_expensive_sections_keep_mux_space(self):
        for size in (1,521*1024**2,720*1024**2):
            for count in range(COUNT//BLOCK+1):
                sections=[size]*count
                self.assertGreaterEqual(render_reserve(3840,sections),sum(sections)+2*GIB)
        with self.assertRaises(ValueError):render_reserve(3840,[0])

    def test_budget_counts_only_intact_sections_of_this_range(self):
        for i in [0,2,4,10]:
            first=i*BLOCK
            p=self.path/f"clip-{first:05d}.mov"
            p.write_bytes(b"finished")
            record(p.with_suffix(".json"),dict(first=0 if i==4 else first,last=first+BLOCK-1,sha256=digest(p)))
            if i==2:p.write_bytes(b"torn")
        self.assertEqual(verified_sizes(self.path),{0:8,10*BLOCK:8})

    def test_reserve_threshold(self):
        with patch("sections.shutil.disk_usage") as usage:
            usage.return_value.free=9*GIB
            require_room(self.path,render_reserve(1920,[]))
            usage.return_value.free-=1
            with self.assertRaises(OSError):require_room(self.path,render_reserve(1920,[]))

    def test_interrupted_section(self):
        tmp=self.path/"clip.part.mov"
        clip=self.path/"clip.mov"
        proof=self.path/"clip.json"
        tmp.write_bytes(b"partial")
        self.assertFalse(valid_section(clip,proof))
        tmp.write_bytes(b"complete")
        publish(tmp,clip)
        self.assertFalse(tmp.exists())
        self.assertFalse(valid_section(clip,proof))
        proof.write_bytes(b"{\x00")
        self.assertFalse(valid_section(clip,proof))
        record(proof,{"sha256":digest(clip)})
        self.assertTrue(valid_section(clip,proof))
        clip.write_bytes(bytes(8))
        self.assertFalse(valid_section(clip,proof))

    def test_section_moved_to_different_frame(self):
        clip=self.path/"clip-00096.mov"
        proof=clip.with_suffix(".json")
        clip.write_bytes(b"the first four seconds")
        record(proof,dict(first=0,last=95,sha256=digest(clip)))
        self.assertTrue(valid_section(clip,proof,0,95))
        self.assertFalse(valid_section(clip,proof,96,191))

    def test_resume_missing_measurement(self):
        log=self.path/"render.log"
        log.write_bytes(b"frame 42 gpu+queue 0.5000s usedMiB 4000\n"
                        b"frame 43 gpu+queue 0.7010s usedMiB 3")
        for i in (42,43):(self.path/f"{i:05d}.exr").write_bytes(b"safe")
        self.assertEqual(missing_timings(log,[42,43,47]),[43,47])
        with patch("sections.sp.Popen") as start:
            proc=start.return_value.__enter__.return_value
            proc.stdout=["frame 43 gpu+queue 0.2000s usedMiB 4021\n",
                         "frame 47 gpu+queue 0.2500s usedMiB 4086\n"]
            proc.wait.return_value=0
            render_timed(self.path,1920,[42,43,47],16,log)
            self.assertEqual(start.call_args.args[0][-4:],["--frames","42","43","47"])
        self.assertEqual((self.path/"00042.exr").read_bytes(),b"safe")
        self.assertEqual(next(self.path.glob("00043.exr.unmeasured-*")).read_bytes(),b"safe")
        self.assertEqual(frame_timings(log),{42:(.5,4000),43:(.2,4021),47:(.25,4086)})

    def test_missing_log_does_not_authorize_reclaim(self):
        log=self.path/"render.log"
        with patch("sections.sp.Popen") as start:
            proc=start.return_value.__enter__.return_value
            proc.stdout=["frame 2 gpu+queue 0.3000s usedMiB 4000\n"]
            proc.wait.return_value=0
            with self.assertRaisesRegex(ValueError,"Missing timing samples"):
                render_timed(self.path,1920,[2,3],16,log)
        self.assertEqual(missing_timings(log,[2,3]),[3])

    def test_review_evidence(self):
        record(self.path/"spec.json",dict(width=1920,rate=24,count=COUNT))
        log=self.path/"render.log"
        def fake(start):
            log.write_text("".join(f"frame {i} gpu+queue 0.1250s usedMiB 3300\n"
                                   for i in range(start,COUNT+start)))
            record(self.path/"timing.json",measurements(log))
        fake(1)
        with self.assertRaises(ValueError):measured_review(self.path)
        fake(0)
        self.assertEqual(measured_review(self.path)["mean_seconds"],.125)
        with log.open("a") as out:out.write("frame 47 gpu+queue 0.5000s usedMiB 3300\n")
        with self.assertRaises(ValueError):measured_review(self.path)

    def test_interrupted_timing(self):
        log=self.path/"render.log"
        log.write_bytes(b"frame 42 gpu+queue 0.5000s usedMiB 4000\r\n"
                        b"frame 43 gpu+queue 0.5010s usedMiB \x00\x00"
                        b"frame 42 gpu+queue 0.2500s usedMiB 3950\n"
                        b"frame 43 gpu+queue 0.7500s usedMiB 3950\n"
                        b"frame 44 gpu+queue 0.")
        values=measurements(log)
        self.assertEqual(values["timed_frames"],2)
        self.assertEqual(values["mean_seconds"],.5)
        self.assertEqual(values["device_peak_mib"],4000)

    def test_stratified_budget(self):
        record(self.path/"spec.json",dict(width=1920,rate=24,count=COUNT))
        log=self.path/"render.log"
        log.write_text("".join(f"frame {i} gpu+queue 0.2500s usedMiB 3000\n" for i in range(COUNT)))
        record(self.path/"timing.json",measurements(log))
        study=self.path/"probes"
        study.mkdir()
        record(study/"spec.json",dict(width=3840,samples=48,count=COUNT))
        chosen=[i for pair in probes(self.path) for i in pair]
        self.assertEqual(len(set(chosen)),84)
        rows=[f"frame {i} gpu+queue 1.5000s usedMiB 4550\n" for i in chosen]
        (study/"render.log").write_text("".join(rows[:-1]))
        with self.assertRaises(ValueError):budget(self.path,study)
        (study/"render.log").write_text("".join(rows))
        self.assertAlmostEqual(budget(self.path,study)["estimated_gpu_hours"],COUNT*1.5/3600)
        for seconds,memory in [(0,4200),(1.2,0),(1.3,24576)]:
            (study/"render.log").write_text("".join(rows)+
                f"frame {chosen[0]} gpu+queue {seconds:.4f}s usedMiB {memory}\n")
            with self.assertRaises(ValueError):budget(self.path,study)

    def test_stuck_grading_is_stopped(self):
        import subprocess,sys
        from film import graded
        stuck=self.path/"stuck.py"
        stuck.write_text("import time\ntime.sleep(90)\n")
        started=time.monotonic()
        with patch("film.GRADE",sys.executable),self.assertRaises(subprocess.TimeoutExpired):
            with graded(stuck,1920,0,0):raise subprocess.TimeoutExpired("ffmpeg",1)
        with patch("film.GRADE",sys.executable),patch("film.EXIT_LIMIT",1),self.assertRaises(subprocess.TimeoutExpired):
            with graded(stuck,1920,0,0):pass
        self.assertLess(time.monotonic()-started,30)

if __name__=="__main__":unittest.main()
