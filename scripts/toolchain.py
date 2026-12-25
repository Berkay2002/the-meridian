import ctypes, json, os, subprocess, sys
from pathlib import Path

ROOT=Path(__file__).parents[1]
CUDA="13.5"
TOOLS=dict(
    VS_ROOT=("VC/Auxiliary/Build/vcvars64.bat","Visual Studio 2022 Build Tools with the C++ x64 tools"),
    CUDA_PATH=("bin/nvcc.exe",f"the CUDA {CUDA} toolkit"),
    OPTIX_ROOT=("include/optix.h","the OptiX 9.1 SDK"),
    VCPKG_ROOT=("vcpkg.exe","a bootstrapped vcpkg checkout in .tools/vcpkg"))

def candidates(name):
    env=os.environ
    if name=="VS_ROOT":
        vswhere=Path(env.get("ProgramFiles(x86)",""),"Microsoft Visual Studio/Installer/vswhere.exe")
        if not vswhere.is_file():return []
        found=subprocess.run([vswhere,"-products","*","-version","[17,18)","-latest","-utf8","-property","installationPath",
            "-requires","Microsoft.VisualStudio.Component.VC.Tools.x86.x64"],capture_output=True,encoding="utf-8").stdout
        return [Path(p) for p in found.splitlines()]
    if name=="CUDA_PATH":
        return [Path(env.get("ProgramFiles",""),f"NVIDIA GPU Computing Toolkit/CUDA/v{CUDA}")]
    if name=="OPTIX_ROOT":
        return sorted(Path(env.get("ProgramData",""),"NVIDIA Corporation").glob("OptiX SDK 9.1.*"),reverse=True)
    return [ROOT/".tools/vcpkg",*(p/"tools/vcpkg" for p in ROOT.parents[:-1])]

def locate(name):
    marker,product=TOOLS[name]
    chosen=os.environ.get(name)
    if chosen:
        if not (Path(chosen)/marker).is_file():
            raise FileNotFoundError(f"{name} is set to {chosen}, which has no {marker}. Correct or clear it.")
        return Path(chosen).absolute()
    for folder in candidates(name):
        if (folder/marker).is_file():return folder
    raise FileNotFoundError(f"{name} not found. Install {product}, or set {name} to its folder.")

def main(names):
    lines,problems=[],[]
    for name in names or TOOLS:
        try:lines.append(f"{name}={locate(name)}\n")
        except FileNotFoundError as error:problems.append(str(error))
    for line in lines:
        version=Path(line[len("CUDA_PATH="):].strip(),"version.json")
        if line.startswith("CUDA_PATH=") and version.is_file():
            installed=json.loads(version.read_bytes())["cuda"]["version"]
            if not installed.startswith(CUDA+"."):problems.append(f"Note: CUDA {installed} selected, tested with {CUDA}.")
    missing=len(lines)<len(names or TOOLS)
    if not (names and missing):
        page=ctypes.windll.kernel32.GetConsoleOutputCP()
        sys.stdout.buffer.write("".join(lines).encode(f"cp{page}" if page else "oem"))
    print(*problems,sep="\n",end="\n" if problems else "",file=sys.stderr)
    return int(missing)

if __name__=="__main__":sys.exit(main(sys.argv[1:]))
