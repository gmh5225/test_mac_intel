from collections import defaultdict
from pathlib import Path
from window_program import FixedProgram
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
def measure(r,w,base,build,lib,ice_lib,flags,save,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    def compile():run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    frozen=rd(r/'measured-base.json');stages=rd(r/'interventions.json');refs=rd(r/'windows-reference.json');images={}
    source=base/'cs.c';original=source.read_text();mark='MCInst_InitX86(&mci);';assert original.count(mark)==1
    for tag,node in stages.items():
        if tag!='base':
            patch=r/(tag+'.patch');assert sha(patch)==node['sha256'];run('git','-C',base,'apply','--index',patch);compile()
        assert get('git','-C',base,'write-tree')==node['tree']
        exe=w/('trial-'+tag);run('clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        images[tag]=dict(program=sha(exe),archive=sha(lib),tree=node['tree'])
        if node.get('known_score'):assert images[tag]['program']==node['known_score']
        source.write_text(original.replace(mark,'extern unsigned long long path_count[5]; ++path_count[2]; '+mark));compile()
        run('clang++','-O2','-std=c++17','-I',base,'-I',base/'include',r/'classify.cpp',lib,*flags,'-o',w/('classify-'+tag))
        source.write_text(original);compile();assert sha(lib)==images[tag]['archive']
    assert images['base']['archive']==frozen['archive'] and images['base']['program']==sha(w/'runner')==frozen['score']
    target=FixedProgram(w,'trial',save);isa=platform.machine();assert isa=='x86_64'
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});results={};sets={}
    for name,ref in refs.items():
        _,raw,original,bits=cases[name+'/0'];lines=get(w/'classify-base',raw,original,bits).splitlines();assert lines[-1].startswith('total ')
        bins=[]
        for line in lines[:-1]:
            word,width,off,n,ip,full=line.split()
            if int(width)==64:bins.append(tuple(map(int,(off,n,ip,full))))
        bins.sort(key=lambda v:(v[-1],v[0]));assert len(bins)==ref['eligible'] and sha(Path(raw))==ref['file_sha'] and sha(Path(original))==ref['source_ranges_sha']
        by=sets[name]={};nq=len(bins)//4
        for group,pool in [('low',bins[:nq]),('high',bins[-nq:])]:
            n=min(64,len(pool));chosen=sorted(pool[(2*i+1)*len(pool)//(2*n)] for i in range(n))
            extent=w/'window-extents';extent.write_text(''.join(f'{off} {size} {ip}\n' for off,size,ip,count in chosen))
            expected=ref['groups'][group];assert sha(extent)==expected['extents_sha'] and n*64==expected['instructions']
            counts={tag:list(map(int,get(w/('classify-'+tag),raw,extent,bits).splitlines()[-1].split()[1:])) for tag in stages}
            assert counts['base']==[n*64,expected['full'],0] and all(row[0]==n*64 and row[2]==0 for row in counts.values());by[group]=counts;save('observed-counts',sets)
            for opt in (1,2):
                key=f'{name}/{group}/{opt}';labels=list(stages)+['fast']
                def visit(tag,count):
                    exe=target.select('base' if tag=='fast' else tag)
                    vals=list(map(int,get('setarch',isa,'-R',exe,'fast' if tag=='fast' else 'private',str(opt),str(count),raw,extent,bits).split()))
                    assert len(vals)==6 and vals[2:4]==[count*n*64,0] and min(vals[:2])>0
                    return vals
                obs={t:visit(t,1) for t in labels};assert len({tuple(v[2:5]) for v in obs.values()})==1
                assert all(obs[t][2:]==obs['base'][2:] for t in stages)
                reps=max(1,math.ceil(6e6/min(v[0] for v in obs.values())))
                refvals={t:visit(t,reps)[2:] for t in labels};blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
                for repeat in range(17):
                    rng.shuffle(labels);b={}
                    for t in labels+labels[::-1]:
                        vals=visit(t,reps);assert vals[2:]==refvals[t];pair=b.setdefault(t,[0,0]);pair[0]+=vals[0];pair[1]+=vals[1]
                    blocks.append(b)
                results[key]=dict(one={k:v[2:] for k,v in obs.items()},reps=reps,blocks=blocks);save('times',results)
    save('complete',dict(complete=True,images=images,source=stages,workloads=len(results)))
