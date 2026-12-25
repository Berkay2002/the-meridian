import subprocess, sys
from pathlib import Path
import samples

here = Path(__file__).absolute().parent
out = Path(sys.argv[1] if len(sys.argv) > 1 else here / "music.wav").absolute()
out.parent.mkdir(parents=True, exist_ok=True)
samples.fetch()
venv = here.parent / "cache/score/venv"
python = venv / "Scripts/python.exe"


def run(*args, **kw):
    return subprocess.run([str(python), "-E", *map(str, args)], **kw).returncode


if not python.exists() or run("-c", "pass", stderr=subprocess.DEVNULL):
    subprocess.run([sys.executable, "-E", "-m", "venv", str(venv)], check=True)
for step in (("-m", "pip", "install", "-q", "--disable-pip-version-check", "-r", here / "requirements.txt"),
             (here / "meridian.py", out), (here / "depths.py", out, out.parent),
             (here / "qc.py", out, out.parent / "depths-music.wav", out.parent / "depths-join.wav")):
    if code := run(*step):
        sys.exit(code)
