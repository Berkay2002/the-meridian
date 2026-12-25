import os, sys, tempfile, unittest
from pathlib import Path
from unittest.mock import patch
import film, toolchain
sys.path.insert(0,"score")
import samples

class Relocation(unittest.TestCase):
    def setUp(self):
        private=tempfile.TemporaryDirectory(dir="build",prefix="a b ")
        self.addCleanup(private.cleanup)
        self.path=Path(private.name).absolute()

    def touch(self,name,text=""):
        path=self.path/name
        path.parent.mkdir(parents=True,exist_ok=True)
        path.write_text(text)
        return path

    def test_vcpkg_beside_the_project(self):
        self.touch("tools/vcpkg/vcpkg.exe")
        with patch.dict(os.environ,clear=True),patch.object(toolchain,"ROOT",self.path/"labs/film"):
            self.assertEqual(toolchain.locate("VCPKG_ROOT"),self.path/"tools/vcpkg")

    def test_drive_root_is_not_searched(self):
        project=Path("C:/Users/someone/film")
        planted=lambda p:p.parts[:2] in (("C:\\","tools"),("C:\\",".cache"))
        with patch.dict(os.environ,clear=True),patch.object(toolchain,"ROOT",project),patch.object(samples,"PROJECT",project), \
                patch.object(Path,"is_file",planted),patch.object(Path,"is_dir",planted):
            with self.assertRaises(FileNotFoundError):toolchain.locate("VCPKG_ROOT")
            self.assertEqual(samples.locate(),project/"cache/score/VSCO-2-CE")

    def test_override_wins_or_fails(self):
        self.touch("sdk/include/optix.h")
        with patch.dict(os.environ,OPTIX_ROOT=str(self.path/"sdk")):
            self.assertEqual(toolchain.locate("OPTIX_ROOT"),self.path/"sdk")
        with patch.dict(os.environ,OPTIX_ROOT=str(self.path/"elsewhere")):
            with self.assertRaisesRegex(FileNotFoundError,"elsewhere"):toolchain.locate("OPTIX_ROOT")

    def test_samples(self):
        project=self.path/"labs/film"
        with patch.dict(os.environ,clear=True),patch.object(samples,"PROJECT",project):
            with patch.object(Path,"is_dir",return_value=False):
                self.assertEqual(samples.locate(),project/"cache/score/VSCO-2-CE")
            shared=self.path/".cache/coruscant-score/VSCO-2-CE"
            shared.mkdir(parents=True)
            self.assertEqual(samples.locate(),shared)
            self.assertFalse(samples.complete(shared))
            for folder in samples.FOLDERS:(shared/folder).mkdir(parents=True)
            (shared/"LICENSE").touch()
            self.assertFalse(samples.complete(shared))
            (shared.parent/"REVISION.txt").write_text(samples.REVISION)
            self.assertTrue(samples.complete(shared))

    def test_line_endings_keep_the_job(self):
        camera=self.touch("path.h")
        key=self.path/"spec.json"
        with patch.object(film,"CAMERA",[camera]):
            camera.write_bytes(b"one\r\ntwo\r\n")
            film.record(key,dict(src=film.source_hash(raw=True),width=1920))
            self.assertTrue(film.same_job(key,dict(src=film.source_hash(),width=1920)))
            self.assertFalse(film.same_job(key,dict(src=film.source_hash(),width=3840)))
            film.record(key,dict(src=film.source_hash(),width=1920))
            camera.write_bytes(b"one\ntwo\n")
            self.assertTrue(film.same_job(key,dict(src=film.source_hash(),width=1920)))
            camera.write_bytes(b"one\nthree\n")
            self.assertFalse(film.same_job(key,dict(src=film.source_hash(),width=1920)))

if __name__=="__main__":unittest.main()
