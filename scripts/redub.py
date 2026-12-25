import argparse, json, shutil
from pathlib import Path
from delivery import audit_audio, audit_movie
from excerpt import check_section, digest, mux, picture_hash
from film import OUT, COUNT, FPS, mix, read_job, readwav, record

def reuse_stems(source, dest):
    for name in ('music.wav','effects.wav','mix.wav'):
        original=source/name
        expected=digest(original)
        with original.open('rb') as src, (dest/name).open('xb') as copy:
            shutil.copyfileobj(src,copy)
        if digest(dest/name)!=expected:raise IOError(f'Copy changed {name}')

def placeholders(stems):
    notes=stems/'audio.json'
    return json.loads(notes.read_bytes()).get('placeholders','unknown') if notes.is_file() else 'unknown'

def main():
    parser=argparse.ArgumentParser(description='Print a fresh mix against an existing HD screening or excerpt, without re-encoding picture.')
    parser.add_argument('picture')
    parser.add_argument('name')
    parser.add_argument('--stems',type=Path,help='Reuse all three premixed WAVs byte-for-byte')
    args=parser.parse_args()
    for key in (args.picture,args.name):
        if not key.replace('-','').isalnum() or (OUT/key).resolve().parent!=OUT.resolve():
            raise ValueError('Check print name')
    old=OUT/args.picture
    movie=old.with_suffix('.mp4')
    dest=OUT/args.name
    if dest.exists() or dest.with_suffix('.mp4').exists():raise FileExistsError('Use a new print name')
    spec=read_job(old)
    first,last=spec.get('first',0),spec.get('last',COUNT-1)
    if not (spec['width']==1920 and 0<=first<=last<COUNT and spec.get('rate',FPS)==FPS):
        raise ValueError('Expected an HD 24 fps screening')
    check_section(movie,1920,last-first+1)
    if args.stems:readwav(args.stems/'mix.wav')
    dest.mkdir()
    if args.stems:
        reuse_stems(args.stems,dest)
    else:
        mix(dest)
    audit=audit_audio(dest)
    if args.stems:record(dest/'audio.json',{**audit['mix'],'placeholders':placeholders(args.stems)})
    record(dest/'stems-audit.json',audit)
    record(dest/'spec.json',dict(src=spec['src'],samples=spec['samples'],width=1920,count=COUNT,first=first,last=last,
           picture=args.picture,sha256=digest(movie),video=picture_hash(movie).decode(),
           soundtrack=digest(dest/'mix.wav'),music=digest(dest/'music.wav'),effects=digest(dest/'effects.wav')))
    mux(args.name,movie,dest,first,last)
    if last-first+1==COUNT:
        record(dest.with_suffix('.audit.json'),audit_movie(dest.with_suffix('.mp4'),dest/'mix.wav'))

if __name__=='__main__':main()
