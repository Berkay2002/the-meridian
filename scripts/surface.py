from pathlib import Path
import re, subprocess, sys
import os

def main():
    os.chdir(Path(__file__).absolute().parents[1])
    header=Path("src/shared.h").read_text()
    table=re.search(r"enum Material\{([^}]+)\}",header).group(1).split(",")
    lines=subprocess.check_output(["build/surface.exe",*sys.argv[1:]],text=True)
    for line in lines.splitlines():
        if not line.startswith("hit "):continue
        _,frame,x,y,index,amount,wx,wy,wz,nx,ny,nz,seed=line.split()
        name=table[int(index)].strip() if int(index)>=0 else "SKY"
        print(f"{frame} ({x},{y}) {amount:>7}% {name:<16} at {wx} {wy} {wz}   normal {nx} {ny} {nz}   seed {seed}")

if __name__=="__main__":main()
