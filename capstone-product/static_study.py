import hashlib,json,os,random,subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram

def observe_table(binary,metadata):
    with binary.open('rb')as fp:
        sec=ELFFile(fp).get_section_by_name('.rodata');data=sec.data();origin=sec['sh_addr']
        # The byte pattern of the entire compiled table must occur at a single
        # address. Most entries are nonzero; search by the first nonzero run.
        raw=metadata['storage']
        off=data.find(raw);assert off>=0 and data.find(raw,off+1)<0
        return dict(address=origin+off,bytes=len(raw),sha256=hashlib.sha256(raw).hexdigest())

def compare(t,cases,save):
    tags=['shipping','base','seven','eight']
    for tag in tags:
        for suf in ('','-copy'):os.link(t/(tag+'.exe'),t/('plans-'+tag+suf))
    binary=FixedProgram(t,'plans',save)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    results={}
    for c in cases:
        if c['selector'] not in (32,64):continue
        for mode in (4,5):
            key=c['name']+'/'+str(mode)
            def run(tag,reps):
                fmt=['setarch',os.uname().machine,'-R',binary.select(tag),c['path'],str(c['selector']),str(mode),str(reps)]
                if 'intervals'in c:fmt.append(c['intervals'])
                vals=list(map(int,sp.check_output(fmt,env=dict(os.environ,NEVERD_PROBE_BOTH_CLOCKS='1'),text=True).split()))
                assert len(vals)==6 and min(vals[0],vals[-1])>0
                return vals
            one=run('base',1);n=max(1,round(22_000/one[0]));expect=run('base',n)[1:-1]
            names=[t+suffix for t in tags for suffix in ('','-copy')]
            rng=random.Random('real-constant-att/'+key);blocks=[]
            for _ in range(35):
                order=list(names);rng.shuffle(order);row={}
                for tag in order+order[::-1]:
                    v=run(tag,n);assert v[1:-1]==expect,(key,tag)
                    val=row.setdefault(tag,[0,0]);val[0]+=v[0];val[1]+=v[-1]
                blocks.append(row)
            results[key]=dict(reps=n,fields=expect,cycles=blocks);save('static-times',results)
    assert len(results)==12

