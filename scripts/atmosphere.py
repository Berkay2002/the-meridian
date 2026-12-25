from pathlib import Path
import hashlib, os, shutil, subprocess, sys, tarfile, tempfile

VERSION = "12.0.1"
DIGEST = ("67b859bf77c53e68116faa7915bb6a5a50a8cff10435762890e13348625e8aeb"
          "db6661b722017632471648afe31e2f9d4cd2e18456c728192bfd0accd70a40ef")
HEADERS = Path("build/deps/nanovdb")
ARCHIVE = Path(f"cache/openvdb-{VERSION}.tar.gz")
URL = f"https://codeload.github.com/AcademySoftwareFoundation/openvdb/tar.gz/refs/tags/v{VERSION}"


def install():
    marker = HEADERS / "revision.sha512"
    if (marker.exists() and marker.read_text().strip() == DIGEST
            and (HEADERS / "nanovdb/tools/CreateNanoGrid.h").exists()):
        return
    ARCHIVE.parent.mkdir(parents=True, exist_ok=True)
    if not ARCHIVE.exists():
        pending = ARCHIVE.with_suffix(".part")
        subprocess.run(["curl.exe", "--fail", "--location", "--retry", "2",
                        "-sS", "-o", pending, URL], check=True)
        if hashlib.sha512(pending.read_bytes()).hexdigest() != DIGEST:
            raise ValueError(f"Unexpected NanoVDB source archive at {pending}")
        os.replace(pending, ARCHIVE)
    if hashlib.sha512(ARCHIVE.read_bytes()).hexdigest() != DIGEST:
        raise ValueError(f"Check the SHA-512 of {ARCHIVE}. It differs from v{VERSION}")
    HEADERS.mkdir(exist_ok=True, parents=True)
    prefix = f"openvdb-{VERSION}/"
    with tarfile.open(ARCHIVE, "r:gz") as src:
        for member in src:
            if not member.isfile() or not member.name.startswith(prefix):
                continue
            name = member.name[len(prefix):]
            if name.startswith("nanovdb/nanovdb/") and name.endswith((".h", ".hpp", ".cuh", ".inl")):
                name = name.removeprefix("nanovdb/")
            elif name != "LICENSE":
                continue
            dest = (HEADERS / name).resolve()
            if not dest.is_relative_to(HEADERS.resolve()):
                raise ValueError(name)
            dest.parent.mkdir(parents=True, exist_ok=True)
            with src.extractfile(member) as f, dest.open("wb") as target:
                shutil.copyfileobj(f, target)
    marker.write_text(DIGEST)


def build():
    install()
    obj = Path("build/air.obj")
    key = obj.with_suffix(".sha256")
    code = hashlib.sha256(DIGEST.encode())
    for path in [Path("src/air.h"), Path("src/air.cpp"), Path(__file__)]:
        code.update(path.read_bytes().replace(b"\r\n", b"\n"))
    revision = code.hexdigest()
    if obj.exists() and key.exists() and key.read_text() == revision:
        return
    with tempfile.TemporaryDirectory(dir="build") as tmp:
        pending = Path(tmp, "air.obj")
        subprocess.run(["cl", "/nologo", "/std:c++17", "/EHsc", "/O2", "/MD",
                        "/DNOMINMAX", "/I" + str(HEADERS),
                        "/DWEATHER_REVISION=v" + revision[:18],
                        "/c", "src/air.cpp", "/Fo:" + str(pending)], check=True)
        os.replace(pending, obj)
    key.write_text(revision)


if __name__ == "__main__":
    if sys.argv[1:] == ["--headers"]:
        install()
    else:
        build()
