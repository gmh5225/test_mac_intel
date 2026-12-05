from pathlib import Path
from fixed_program import FixedProgram
from zipfile import ZipFile
import hashlib, json, math, os, platform, random, struct, subprocess as sp
def check_att(r,w,cases,spec,save):
    sha=lambda b:hashlib.sha256(b).hexdigest()
    get=lambda *a:sp.check_output(a,text=True).strip()
    programs={name:cases[name+'/0'][1:] for name in ('putty-32-0.85','jpeg-avx2-i386','libmvec-amd64')}
    ext=json.loads((r/'extensions.json').read_bytes());package=w/'python-att.zip'
    sp.run(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ext['url'],'-o',package],check=True);assert sha(package.read_bytes())==ext['package']
    with ZipFile(package) as z:member=z.read('python312.dll')
    q=ext['modules']['python312.dll'];assert sha(member)==q['file_sha256']
    pe=struct.unpack_from('<I',member,60)[0];n=struct.unpack_from('<H',member,pe+6)[0];off=pe+24+struct.unpack_from('<H',member,pe+20)[0]
    sec,=[k for k in range(off,off+40*n,40) if member[k:k+8].rstrip(bytes(1))==b'.text'];size,_,_,at=struct.unpack_from('<4I',member,sec+8)
    binary=w/'python-att.text';binary.write_bytes(member[at:at+size]);assert sha(binary.read_bytes())==q['text_sha256']
    ix=w/'python-att.tsv';ix.write_text('0 %d %d\n'%(size,q['base']));programs['cpython-pe32']=(binary,ix,'32')
    stages=tuple(spec);fx=FixedProgram(w,'att',save,stages);tags=[t+c for t in stages for c in ('','-copy')];timings={}
    host=platform.machine();os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for name,(f,index,bits) in programs.items():
        for api in ('capstone','private'):
            for mode in (1,2):
                key=f'{name}/{api}/{mode}'
                def one(tag,reps):
                    v=list(map(int,get('setarch',host,'-R',fx.select(tag),api,str(mode),str(reps),f,index,bits).split()))
                    assert len(v)==6 and min(v[:2])>0
                    return v
                once=[one(tag,1) for tag in tags];assert len({tuple(v[2:]) for v in once})==1
                reps=max(1,math.ceil(5e6/min(v[0] for v in once)));truth=one(tags[0],reps)[2:]
                rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key);blocks=[]
                for _ in range(19):
                    rng.shuffle(tags);z={}
                    for tag in tags+tags[::-1]:
                        v=one(tag,reps);assert v[2:]==truth
                        slot=z.setdefault(tag,[0,0]);slot[0]+=v[0];slot[1]+=v[1]
                    blocks.append(z)
                timings[key]=dict(blocks=blocks,records=once[0][2:],reps=reps);save('qualified-att',timings)

