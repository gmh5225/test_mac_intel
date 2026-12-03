import hashlib,json,os,platform,subprocess as sp
from collections import Counter,defaultdict
from pathlib import Path

events=('Ir','Dr','Dw','I1mr','D1mr','D1mw','Bc','Bcm','Bi','Bim')
def is_library(obj):
    return Path(obj).name in ('module-selected','libcapstone.so.6','libcapstone.so') or Path(obj).name.startswith('libcapstone.so.')

def private_functions(image):
    from elftools.elf.elffile import ELFFile
    with image.open('rb') as inp:
        return {s.name for s in ELFFile(inp).get_section_by_name('.symtab').iter_symbols()
                if isinstance(s['st_shndx'],int) and s['st_info']['type']=='STT_FUNC' and s['st_size']}

def parse(path,exe,private):
    obj=fn=owner=target=''
    column={}
    skip=False
    total={}
    byfunc=defaultdict(Counter)
    edges=Counter()
    for raw in path.open():
        line=raw.rstrip()
        if line.startswith('events:'):
            names=line.split()[1:];column={i:k for i,k in enumerate(names)if k in events}
            assert set(column.values())==set(events)
        elif line.startswith('ob='):obj=line[3:]
        elif line.startswith('fn='):fn=line[3:].split("'")[0]
        elif line.startswith('cob='):owner=line[4:]
        elif line.startswith('cfn='):target=line[4:].split("'")[0]
        elif line.startswith('calls='):
            skip=True
            if obj==str(exe) or owner==str(exe) or is_library(obj) or is_library(owner):
                edges[fn+' -> '+target]+=int(line[6:].split()[0])
        elif line.startswith(('jump=','jcnd=')):skip=True
        elif line.startswith('totals:'):
            values=list(map(int,line.split()[1:]));total={k:values[i] if i<len(values)else 0 for i,k in column.items()}
        elif line and line[0].isdigit():
            if skip:skip=False;continue
            nums=list(map(int,line.split()[1:]));f=('program' if obj==str(exe) else 'capstone' if is_library(obj) or (obj=='???' and fn in private) else Path(obj).name or 'other')+'/'+fn
            for i,k in column.items():
                if i<len(nums):byfunc[f][k]+=nums[i]
    assert total and all(sum(row[k] for row in byfunc.values())==v for k,v in total.items())
    return total,byfunc,edges

def collect_shared(r,w,save,cases,module,env,exe):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    preload=w/'epoch.so';sp.run(['clang','-std=c11','-O2','-fPIC','-shared',r/'epoch.c','-ldl','-o',preload],check=True)
    records={};isa=platform.machine()
    programs=private_functions(exe)
    private={tag:private_functions(w/('module-'+tag))-programs for tag in ('base','records')}
    for sample in ('openssl-ifma','libmvec-amd64','jpeg-avx2-i386','putty-32-0.85'):
        for mode in (0,1,2):
            _,raw,ix,bits=cases[sample+'/'+str(mode)]
            for tag,api in [('base','capstone'),('records','capstone'),('records','fast' if mode else 'iced')]:
                module.select(tag)
                oracle=[];epochs=[]
                for reps in (1,2):
                    args=[exe,api,str(mode),str(reps),raw,ix,bits]
                    native=list(map(int,sp.check_output(args,text=True,env=env).split()))[2:]
                    pf=w/'counter.profile'
                    q=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(pf),*args],capture_output=True,text=True,env=dict(env,LD_PRELOAD=str(preload)),timeout=650)
                    assert q.returncode==0 and q.stderr.count('decoder-profile-edges=2')==1 and list(map(int,q.stdout.split()))[2:]==native,(sample,mode,tag,api,q.returncode,q.stderr[-1200:])
                    dump=pf.with_suffix('.profile.1');epochs.append(parse(dump,exe,private[tag]));oracle.append(native);dump.unlink();pf.unlink()
                (tot1,by1,edges1),(tot2,by2,edges2)=epochs
                assert oracle[1][0]==2*oracle[0][0] and oracle[0][0]>0
                dif={name:{k:by2[name][k]-by1[name][k] for k in events} for name in by1.keys()|by2.keys()}
                totals={k:tot2[k]-tot1[k] for k in events}
                assert all(sum(q[k] for q in dif.values())==v for k,v in totals.items())
                calls={k:edges2[k]-edges1[k] for k in edges1.keys()|edges2.keys() if edges2[k]>edges1[k]}
                lib_ir=sum(v['Ir'] for k,v in dif.items() if k.startswith('capstone/'))
                assert (lib_ir>0)==(api=='capstone'),(api,lib_ir)
                key='/'.join((tag,api,sample,str(mode)))
                records[key]=dict(oracle=oracle[0],totals=totals,library_ir=lib_ir,functions=dict(sorted(dif.items(),key=lambda x:-x[1]['Ir'])[:65]),edges=dict(sorted(calls.items(),key=lambda x:-x[1])[:65]),decoder_calls={k:v for k,v in calls.items() if any(q in k for q in ('cs_decode_full_insn','X86_decodeFixedRecord','X86_postprinter','cs_regs_access'))})
                save('costs',records)
    assert len(records)==36
    save('complete',dict(complete=True,source=json.loads((r/'source.json').read_bytes()),isa=isa,client=sha(exe),cases=len(records)))
