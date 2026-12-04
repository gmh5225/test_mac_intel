from pathlib import Path
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from public_clients import link
from fixed_program import FixedProgram
from costs import parse,events
import hashlib,io,json,math,os,platform,random,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest();rd=lambda f:json.loads(f.read_bytes());s=rd(r/'source.json');prior=rd(r/'reference-public.json');isa=platform.machine();assert isa=='x86_64'
    stages=('base', 'inline', 'selected', 'selected_inline', 'selected_aligned');images={};sets={};tree=s['base']['tree']
    for tag in stages:
        if tag!='base':
            get('git','-C',base,'read-tree','--reset','-u',tree);p=r/(tag+'.patch');assert sha(p)==s[tag]['sha256'];get('git','-C',base,'apply','--index',p)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==s[tag]['tree']
        if tag in prior:assert sha(lib)==prior[tag]['archive'],tag
        extra=[]
        meta={}
        def capture(k,v):meta[k]=v;save(k,v)
        link(r,w,base,lib,[*flags,*extra],tag,capture);exe=w/('api-'+tag)
        if tag in prior:assert sha(exe)==prior[tag]['api'],tag
        members=meta['api-members-'+tag]['members'];sets[tag]=set(members)
        syms={}
        with exe.open('rb') as f:
            elf=ELFFile(f);table=elf.get_section_by_name('.symtab')
            for name in ('cs_disasm_iter','cs_decode_full_insn','ARM_getInstruction','RISCV_getInstruction','ARM_printInst'):
                data=table.get_symbol_by_name(name)
                if data:syms[name]=[data[0]['st_value'],data[0]['st_size']]
        assert 'cs_disasm_iter' in syms and 'cs_decode_full_insn' in syms
        images[tag]=dict(api=sha(exe),archive=sha(lib),symbols=syms,members=members)
        guard=w/'init-contract';run('clang','-O2','-std=gnu11','-I',base,'-I',base/'include',r/'check.c',lib,*flags,'-o',guard)
        obs=list(map(int,get(guard).split()));assert obs==[98304,1024,8];save('init-'+tag,obs)
    assert sets['base']==sets['inline'] and sets['selected']==sets['selected_inline']==sets['selected_aligned']
    save('images',images)
    inputs={};paths={}
    for spec in rd(r/'training.json'):
        arch=spec['arch']
        if arch not in ('arm','arm64','riscv64'):continue
        deb=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','180',spec['url'],'-o',deb);assert sha(deb)==spec['package_sha256']
        cmd='cat' if arch=='arm' else 'ls';data=deb_binary(deb,cmd);sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text')
        name=arch+'-'+cmd;path=w/(name+'.text');path.write_bytes(sec.data());addr=sec['sh_addr'];proof=rd(r/'public-inputs.json')[name];assert sha(path)==proof['text'] and addr==proof['address'];paths[name]=('aarch64' if arch=='arm64' else arch,path,addr);inputs[name]=proof;deb.unlink()
    name='jpeg-avx2-i386';_,path,index,_=cases[name+'/0'];addr,={int(l.split()[2])-int(l.split()[0]) for l in index.read_text().splitlines()};proof=rd(r/'public-inputs.json')[name];assert sha(path)==proof['text'] and addr==proof['address'];paths[name]=('i386',path,addr);inputs[name]=proof
    save('inputs',inputs);os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});pr=FixedProgram(w,'api',save)
    so=w/'epoch.so';run('clang','-std=c11','-O2','-fPIC','-shared',r/'epoch.c','-ldl','-o',so);costs={};timings={}
    for name,(arch,path,addr) in paths.items():
        for mode in (0,1):
            key=name+'/'+str(mode);labels=[s+c for s in stages for c in ('','-copy')]
            def visit(tag,n):return list(map(int,get('setarch',isa,'-R',pr.select(tag),arch,path,str(mode),str(n),str(addr)).split()))
            one=[visit(t,1) for t in labels];assert all(v[2:]==one[0][2:] for v in one);n=max(1,math.ceil(6e6/min(z[0] for z in one)));want=visit('base',n)[2:];blocks=[];rr=random.Random(key+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID'])
            for _ in range(21):
                rr.shuffle(labels);cell={}
                for label in labels+labels[::-1]:
                    z=visit(label,n);assert z[2:]==want
                    v=cell.setdefault(label,[0,0]);v[0]+=z[0];v[1]+=z[1]
                blocks.append(cell)
            timings[key]=dict(reps=n,blocks=blocks,once=one[0][2:]);save('timings',timings)
            for stage in stages:
                exe=pr.select(stage);epochs=[];counts=[]
                for repeat in (1,2):
                    args=[exe,arch,path,str(mode),str(repeat),str(addr)];ref=list(map(int,get(*args).split()))[2:];pf=w/'cost'
                    q=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(pf),*args],capture_output=True,text=True,env=dict(os.environ,LD_PRELOAD=str(so)),timeout=320)
                    assert q.returncode==0 and q.stderr.count('decoder-profile-edges=2')==1 and list(map(int,q.stdout.split()))[2:]==ref,(q.returncode,q.stderr[-1300:])
                    out=w/'cost.1';epochs.append(parse(out,exe));counts.append(ref);out.unlink();pf.unlink()
                assert counts[1][0:2]==[v*2 for v in counts[0][0:2]]
                (a,fa,ea),(b,fb,eb)=epochs;delta={k:b[k]-a[k] for k in events}
                funcs={f:{k:fb[f][k]-fa[f][k] for k in events} for f in fa.keys()|fb.keys()}
                assert sum(z['Ir'] for z in funcs.values())==delta['Ir']
                edges={f:eb[f]-ea[f] for f in ea.keys()|eb.keys() if eb[f]!=ea[f]}
                costs[stage+'/'+key]=dict(once=counts[0],totals=delta,functions=funcs,calls=edges);save('costs',costs)
    save('complete',dict(complete=True,isa=isa,source=s,images=images,cases=len(timings),profiles=len(costs)))
