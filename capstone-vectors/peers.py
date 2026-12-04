"""Compare whole-module aligned spans with identical start, length and validity for every instruction."""
from pathlib import Path
from fixed_program import FixedProgram
import hashlib,json,math,os,random,subprocess as sp
def measure(r,w,base,lib,ice_lib,flags,save,isa):
    def out(*args):return sp.check_output(args,text=True).strip()
    shapes=json.loads((r/'extensions.json').read_bytes())['modules'];tool=w/'match-ranges'
    sp.run(['clang++','-std=c++17','-O2','-I',base/'include',r/'ranges.cpp',lib,ice_lib,*flags,'-o',tool],check=True)
    # A dedicated path avoids overwriting the full-section benchmark's fixed-path record.
    def report(n,v):save('peer-'+n,v)
    program=FixedProgram(w,'score',report)
    spans={};timings={}
    for name,shape in shapes.items():
        f=w/(name+'.bin');idx=w/(name+'.matched.tsv')
        counters=list(map(int,out(tool,f,str(shape['base']),idx).split()))
        total,matched,accepted,rejected,nspan,cap_records,ice_records=counters
        assert total==shape['bytes'] and 0<matched<=total and accepted>0
        assert cap_records==sum(shape['results']['0'][:2])
        audit={}
        for stage in ('base','records'):
            rows=[list(map(int,l.split())) for l in out(w/('score-'+stage),'audit','0','1',f,idx,'32').splitlines()]
            assert len(rows)==nspan and all(v[3]==v[4] and v[1]==v[5] for v in rows)
            assert sum(v[1] for v in rows)==matched and sum(v[3] for v in rows)==accepted+rejected
            audit[stage]=hashlib.sha256(str(rows).encode()).hexdigest()
        assert audit['base']==audit['records']
        spans[name]=dict(bytes=total,matched=matched,accepted=accepted,rejected=rejected,spans=nspan,capstone_records=cap_records,iced_records=ice_records,audit=audit['base'],ranges=hashlib.sha256(idx.read_bytes()).hexdigest())
        save('peer-spans',spans)
        for mode in (1,2):
            # Each peer is measured in the same linked ELF, with a second identical copy.
            groups=[(stage,eng) for stage in ('base','records') for eng in ('private','iced','fast')]
            labels=[(s,e,c) for s,e in groups for c in ('','-copy')]
            def visit(item,n):
                stage,engine,copy=item
                return list(map(int,out('setarch',isa,'-R',program.select(stage+copy),engine,str(mode),str(n),f,idx,'32').split()))
            first={t:visit(t,1) for t in labels}
            assert all(len(v)==6 and v[2:4]==[accepted,rejected] and v[4]==first[labels[0]][4] and min(v[:2])>0 for v in first.values()),(name,mode,first)
            n=max(1,math.ceil(5e6/min(v[0] for v in first.values())))
            goals={t:visit(t,n)[2:] for t in labels}
            assert all(goals[t]==goals[t[0],t[1],''] and goals[t]==goals['base',t[1],''] for t in labels)
            blocks=[];key=name+'/'+str(mode);rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
            for _ in range(15):
                rng.shuffle(labels);block={}
                for t in labels+labels[::-1]:
                    v=visit(t,n);assert v[2:]==goals[t] and min(v[:2])>0
                    rec=block.setdefault(t[0]+'-'+t[1]+t[2],[0,0]);rec[0]+=v[0];rec[1]+=v[1]
                blocks.append(block)
            timings[key]=dict(first=first['base','private',''][2:5],reps=n,blocks=blocks);save('peer-timings',timings)
    assert len(spans)==11 and len(timings)==22

