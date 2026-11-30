"""Time two released-candidate images and a copy-only control at the original instruction addresses."""
from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
import hashlib,json,math,os,platform,random,re,shlex,shutil,subprocess as sp

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def get(*a,**kwargs):
        return sp.check_output(a,text=True,**kwargs).strip()
    def run(*a,**kwargs):
        sp.run(a,check=True,**kwargs)
    def sha(p):
        return hashlib.sha256(p.read_bytes()).hexdigest()
    def link(archive,stage):
        dest=w/('score-'+stage)
        run('clang++',w/'driver.o',archive,ice_lib,*flags,'-o',dest)
        shutil.copyfile(dest,w/('score-'+stage+'-copy'))
        return dest
    def readelf(file):
        funcs={};sections={}
        with file.open('rb') as f:
            elf=ELFFile(f)
            for sec in elf.iter_sections():
                if sec['sh_flags']&2:
                    sections[sec.name]=[sec['sh_addr'],sec['sh_size'],sec['sh_addralign']]
            bytes_by_index={}
            syms=elf.get_section_by_name('.symtab')
            for sym in syms.iter_symbols():
                idx=sym['st_shndx'];length=sym['st_size']
                if not isinstance(idx,int) or sym['st_info']['type']!='STT_FUNC' or not length:continue
                sec=elf.get_section(idx);off=sym['st_value']-sec['sh_addr']
                if idx not in bytes_by_index:bytes_by_index[idx]=sec.data()
                key=(sec.name,sym.name)
                funcs.setdefault(key,[]).append((sym['st_value'],length,hashlib.sha256(bytes_by_index[idx][off:off+length]).hexdigest()))
        for rows in funcs.values():rows.sort()
        return funcs,sections
    q=json.loads((r/'source.json').read_bytes())
    prior=json.loads((r/'prior.json').read_bytes())
    images={};members=get('ar','t',lib).splitlines()
    def record(stage,archive,exe):
        assert get('ar','t',archive).splitlines()==members
        images[stage]=dict(archive=sha(archive),executable=sha(exe))
    record('base',lib,w/'runner')
    for st in ('natural','bounded'):
        patch=r/(st+'.patch')
        assert sha(patch)==q[st]['increment_sha256']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==q[st]['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        record(st,lib,link(lib,st))
    assert images==prior,(images,prior)
    cmd,=[v for v in json.loads((build/'compile_commands.json').read_bytes())if Path(v['file']).name=='X86VectorOutput.c']
    args=shlex.split(cmd['command']);idx=args.index('-o')+1;obj=Path(cmd['directory'])/args[idx];asm=w/'writer.s'
    archived=sp.check_output(['ar','p',lib,obj.name])
    assert obj.read_bytes()==archived
    args[idx]=str(asm);args[args.index('-c')]='-S'
    run(*args,cwd=cmd['directory'])
    assembly=asm.read_text()
    marker=re.search(r'(?m)^\s*\.size\s+writeVectorRegisters,\s*\.Lfunc_end\d+-writeVectorRegisters.*$',assembly)
    assert marker and len(re.findall(r'(?m)^\s*\.size\s+writeVectorRegisters,',assembly))==1
    # Keep the bounded writer's instructions and size. Move only following addresses.
    # Aligning to the next function still contributes the same padding modulo 16.
    asm.write_text(assembly[:marker.end()]+'\n\t.space 32, 0x90\n'+assembly[marker.end():])
    alternate=w/obj.name
    run(args[0],'-c',asm,'-o',alternate)
    placed=w/'placed.a';shutil.copyfile(lib,placed)
    run('ar','r',placed,alternate)
    assert sp.check_output(['ar','p',placed,obj.name])==alternate.read_bytes()
    record('placed',placed,link(placed,'placed'))
    tables={};sections={}
    for st in ('natural','bounded','placed'):
        tables[st],sections[st]=readelf(w/('score-'+st))
    n,b,p=(tables[st] for st in ('natural','bounded','placed'))
    assert n.keys()==b.keys()==p.keys()
    target=('.text','writeVectorRegisters');assert [t[target][0][1] for t in (n,b,p)]==[891,858,858]
    exact={k for k in n if n[k]==p[k]}
    changed={str(k):[n[k],p[k]] for k in n if n[k]!=p[k]}
    apart={str(k) for k in n if n[k]!=p[k] and k!=target}
    size_addr=lambda z:[(v[0],v[1])for v in z]
    moved={str(k) for k in n if k!=target and size_addr(n[k])!=size_addr(p[k])}
    hot=['X86_disasmIter32','tryOutput32','writeMemory32','X86_decodeRegisterFallback32','X86_reg_access','cs_disasm_iter','cs_decode_full_insn']
    paths={k:{st:[list(x)for (section,name),v in t.items()if name==k for x in v]for st,t in tables.items()}for k in hot}
    save('placement',dict(images=images,functions=len(n),exact_except_writer=len(exact),moved=sorted(moved),other_byte_changes=sorted(apart),hot=paths,sections=sections,writer={st:tbl[target] for st,tbl in tables.items()},changes={k:v for k,v in changed.items()if k not in apart or 'i386' in k}))
    assert not moved and all(paths[k]['natural'] and paths[k]['natural']==paths[k]['placed'] for k in hot),(moved,paths)
    assert all(paths[k]['natural'][0][0]-paths[k]['bounded'][0][0]==32 for k in ('X86_disasmIter32','tryOutput32','writeMemory32'))
    save('images',images)
    target=FixedProgram(w,'score',save);affinity=['setarch',platform.machine(),'-R']
    stages=('natural','bounded','placed')
    selected=['jpeg-avx2-i386/1','jpeg-avx2-i386/2','putty-32-0.85/1','putty-32-0.85/2','libssl3t64-i386/1','libssl3t64-i386/2','openssl-expanded/1','openssl-expanded/2']
    result={}
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for key in selected:
        mode,code,index,bits=cases[key];tags=[s+x for s in stages for x in ('','-copy')]
        def visit(tag,reps):
            return list(map(int,get(*affinity,target.select(tag),'private',str(mode),str(reps),code,index,bits).split()))
        once={k:visit(k,1)for k in tags};assert len({tuple(v[2:])for v in once.values()})==1
        reps=max(1,math.ceil(11000000/min(v[0]for v in once.values())))
        checks={k:visit(k,reps)[2:]for k in tags};assert len({tuple(v)for v in checks.values()})==1
        seed='vector writer end placement '+key+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID']
        rng=random.Random(seed);blocks=[]
        for i in range(31):
            rng.shuffle(tags);row={}
            for k in tags+tags[::-1]:
                v=visit(k,reps);assert v[2:]==checks[k] and min(v[:2])>0
                cell=row.setdefault(k,[0,0]);cell[0]+=v[0];cell[1]+=v[1]
            blocks.append(row)
        result[key]=dict(reps=reps,check=checks['natural'],seed=seed,blocks=blocks)
        save('timings',result)
    save('complete',dict(complete=True,source=q,cpu=get('lscpu'),images=images,rows=len(result)))

