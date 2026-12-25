import os,sys,hashlib,zipfile,subprocess
from pathlib import Path
os.chdir(Path(__file__).parents[1])
sys.path.insert(0,"score")
from samples import REVISION as revision, locate
src=locate()
def git(*args):
    return subprocess.check_output(["git","-C",str(src),*args]).decode("utf-8").strip()
if git("rev-parse","HEAD")!=revision or git("status","--porcelain","--untracked-files=no"):
    raise ValueError("Check local sample provenance")
paths=[p[2:] for p in git("ls-files","-z","-v").split("\0") if p.startswith("H ")]
if "LICENSE" not in paths or "CC0 1.0" not in (src/"LICENSE").read_text():raise ValueError("Missing licence")
name=Path("output/VSCO-2-CE-Meridian.zip")
name.parent.mkdir(exist_ok=True)
tmp=name.with_suffix(".part")
with zipfile.ZipFile(tmp,"w",compression=zipfile.ZIP_STORED) as archive:
    for p in paths:archive.write(src/p,"VSCO-2-CE/"+p)
    archive.writestr("REVISION.txt","https://github.com/sgossner/VSCO-2-CE\n"+revision+"\nSparse checkout of CC0 orchestra samples used for The Meridian.\n")
with zipfile.ZipFile(tmp) as archive:
    if archive.testzip() is not None:raise ValueError("Sample archive CRC failure")
tmp.replace(name)
with name.open("rb") as f:digest=hashlib.file_digest(f,"sha256").hexdigest()
name.with_suffix(".sha256").write_text(f"{digest}  {name.name}\n")
print(len(paths),name,digest)
