import os, subprocess, sys
from pathlib import Path

URL = "https://github.com/sgossner/VSCO-2-CE.git"
REVISION = "440300901dfe9275fd84e0b7763af1f8443ae62e"
FOLDERS = ("Strings", "Woodwinds", "Percussion", "Brass/F Horn", "Brass/Tenor Trombone", "Brass/Trumpet", "Brass/Tuba")
PROJECT = Path(__file__).absolute().parents[1]


def locate():
    if os.environ.get("SCORE_SAMPLES"):
        return Path(os.environ["SCORE_SAMPLES"]).absolute()
    shared = (p / ".cache/coruscant-score/VSCO-2-CE" for p in PROJECT.parents[:-1])
    return next((p for p in shared if p.is_dir()), PROJECT / "cache/score/VSCO-2-CE")


def git(folder, *args):
    return subprocess.run(["git", "--no-optional-locks", "-C", str(folder), *args], check=True, stdout=subprocess.PIPE).stdout.decode().strip()


def complete(folder):
    if not (folder / ".git").exists():
        note = folder.parent / "REVISION.txt"
        return (note.is_file() and REVISION in note.read_text() and (folder / "LICENSE").is_file()
                and all((folder / f).is_dir() for f in FOLDERS))
    return git(folder, "rev-parse", "HEAD") == REVISION and not git(folder, "status", "--porcelain", "-uno")


def fetch():
    folder = locate()
    if folder.exists() and complete(folder):
        return folder
    if not (folder / ".git").exists():
        if folder.exists() and any(folder.iterdir()):
            raise SystemExit(f"{folder} is neither a checkout nor the complete archive. Extract it again or move it.")
        subprocess.run(["git", "clone", "--filter=blob:none", "--no-checkout", URL, str(folder)], check=True)
    git(folder, "sparse-checkout", "set", "--cone", *FOLDERS)
    git(folder, "checkout", REVISION)
    return folder


if __name__ == "__main__":
    print("samples:", fetch())
