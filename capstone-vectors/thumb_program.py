import json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
import neon
def compare(r,w,save):
    source=json.loads((r/'neon-input.json').read_bytes());raw=neon.collect()['t']
    ref=source['code']['t'];assert len(raw)==ref['bytes']==42626 and len(ref['regions'])==86
    binary=w/'jpeg-thumb.text';binary.write_bytes(raw);idx=w/'jpeg-thumb.tsv'
    idx.write_text(''.join(f"{reg['offset']} {reg['bytes']}\n" for reg in ref['regions']))
    target=FixedProgram(w,'thumb',save);aff=['setarch',platform.machine(),'-R']
    tags=['base','base-copy','records','records-copy'];obs={}
    for mode in (0,32,64,96):
        for style in (0,1,2):
            name=f'{mode}/{style}'
            def visit(tag,n):return list(map(int,sp.check_output([*aff,target.select(tag),binary,idx,str(mode),str(style),str(n)],text=True).split()))
            first=visit('base',1);assert len(first)==6 and first[2]>4000
            n=max(1,math.ceil(6e6/first[0]));truth=visit('base',n)[2:]
            for tag in tags:assert visit(tag,1)[2:]==first[2:] and visit(tag,n)[2:]==truth
            rng=random.Random('thumb dsp '+name+os.environ['GITHUB_RUN_ID']);blocks=[]
            for i in range(17):
                rng.shuffle(tags);b={}
                for tag in tags+tags[::-1]:
                    v=visit(tag,n);assert v[2:]==truth and min(v[:2])>0
                    x=b.setdefault(tag,[0,0]);x[0]+=v[0];x[1]+=v[1]
                blocks.append(b)
            obs[name]=dict(one=first[2:],truth=truth,blocks=blocks,repetitions=n)
    save('thumb-times',obs)

