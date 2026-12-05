from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from pe_vectors import prepare
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a,**kw):sp.run(a,check=True,**kw)
    spec=rd(r/'source.json')
    meta=prepare(w,rd(r/'pe-inputs.json'));save('inputs',meta)
    bins={'intel':ice_lib}
    adapter=w/'held-out-gas';adapter.mkdir();iced_src=r.parent/'iced-source'
    assert get('git','-C',iced_src,'rev-parse','HEAD')==m['iced_revision']
    cargo=(r/'Cargo.toml').read_text().replace('ICED_ROOT',str(iced_src));assert cargo.count('"intel"')==1
    (adapter/'Cargo.toml').write_text(cargo.replace('"intel"','"gas"'))
    rust=(r/'iced.rs').read_text();assert rust.count('IntelFormatter')==3
    (adapter/'iced.rs').write_text(rust.replace('IntelFormatter','GasFormatter')+(r/'gas-smoke.rs').read_text());shutil.copyfile(r/'Cargo.lock',adapter/'Cargo.lock')
    smoke=sp.check_output(['cargo','test','--locked','--release','--lib','--','--nocapture'],cwd=adapter,text=True)
    assert 'gas_example=add' in smoke and '1 passed' in smoke
    run('cargo','build','--locked','--release',cwd=adapter);bins['att']=adapter/'target/release/libiced_compare.a'
    compare={'intel':r/'intel-equivalence.cpp','att':r/'address-compare.cpp'}
    from call_cost import measured_source, cost
    frozen={};ids={}
    def identity(f):return [f.stat().st_ino,f.stat().st_size,sha(f)]
    for dialect,archive in bins.items():
        only=measured_source(r,w,'intel-only.cpp' if dialect=='intel' else 'gas-only.cpp')
        f=w/('iced-'+dialect);run('clang++','-O3','-DNDEBUG','-std=c++17',only,archive,*flags,'-o',f);f.chmod(0o555)
        syms=get('nm','--defined-only',f);assert ' iced_run' in syms and ' cs_disasm_iter' not in syms and ' cs_open' not in syms
        frozen[dialect]=f;ids[dialect]=identity(f)
        run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',measured_source(r,w,dialect+'-driver.cpp'),'-o',w/(dialect+'.o'))
        run('clang++','-O2','-std=c++17','-I',base/'include',compare[dialect],'-ldl','-o',w/('compare-'+dialect))
    data=w/'libjpeg-pe32.text';boundary={};records={};hits={};members={};all_hits={}
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert sha(lib)==rd(r/'expected-archives.json')[platform.machine()][tag]
        shutil.copyfile(lib,w/(tag+'.a'))
        import shlex
        cs,=[v for v in rd(build/'compile_commands.json') if Path(v['file']).name=='X86DisassemblerDecoder.c']
        args=shlex.split(cs['command']);i=args.index('-o')+1
        assert (Path(cs['directory'])/args[i]).read_bytes()==sp.check_output(['ar','p',lib,'X86DisassemblerDecoder.c.o'])
        args[i]=str(w/('cs-'+tag+'.s'));args[args.index('-c')]='-S'
        run(*args,cwd=cs['directory'])
    isa=platform.machine()
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    original={tag:w/(tag+'.a') for tag in ('base','entry')}
    selected={'options':'cs.c.o','reader':'X86DisassemblerDecoder.c.o'}
    def members(ar):
        seq=get('ar','t',ar).splitlines();assert len(seq)==len(set(seq))
        return {name:hashlib.sha256(sp.check_output(['ar','p',ar,name])).hexdigest() for name in seq}
    images={k:members(a) for k,a in original.items()}
    assert images['base'].keys()==images['entry'].keys()
    assert {n for n,v in images['entry'].items() if images['base'][n]!=v}==set(selected.values())
    stats={}
    for tag,obj in selected.items():
        ar=w/(tag+'.a');shutil.copyfile(original['base'],ar);part=w/obj
        part.write_bytes(sp.check_output(['ar','p',original['entry'],obj]))
        run('ar','rD',ar,part)
        objhash=members(ar);assert list(objhash)==list(images['base'])
        assert all(v==(images['entry'] if name==obj else images['base'])[name] for name,v in objhash.items())
        original[tag]=ar
    from writer_layout import capture
    from elftools.elf.elffile import ELFFile
    import io,re,shlex
    assert isa=='x86_64'
    save('cpu',json.loads(get('lscpu','-J')))
    refs=rd(r/'prior-images.json')[isa]
    def extract(label,archive):
        raw=sp.check_output(['ar','p',archive,'X86DisassemblerDecoder.c.o'])
        elf=ELFFile(io.BytesIO(raw));text=elf.get_section_by_name('.text');index=elf.get_section_index('.text')
        syms=sorted((sym['st_value'],sym.name,sym['st_size']) for sym in elf.get_section_by_name('.symtab').iter_symbols() if sym['st_shndx']==index and sym['st_info']['type']=='STT_FUNC' and sym['st_size'])
        assert len(syms)==len({x[0] for x in syms}) and len(syms)>20
        return dict(size=text['sh_size'],align=text['sh_addralign'],functions={n:[off,size] for off,n,size in syms})
    def link(tag,archive,*extra):
        exe=w/('att-'+tag);run('clang++',w/'att.o',archive,bins['att'],*flags,*extra,'-o',exe);shutil.copy2(exe,w/(exe.name+'-copy'))
        return capture(exe)
    orig={'base':original['base'],'changed':original['reader']}
    maps={k:extract(k,ar) for k,ar in orig.items()};save('object-map',maps)
    programs={k:link(k,ar) for k,ar in orig.items()}
    for k,old in [('base','base'),('changed','reader')]:
        assert programs[k]['file']==refs[old]['program'] and sha(orig[k])==refs[old]['archive']
    funcs={t:v['functions'] for t,v in maps.items()}
    common=[k for k in funcs['base'] if k in funcs['changed']]
    assert common==[k for k in funcs['changed'] if k in funcs['base']]
    tmp=w/'padded';tmp.mkdir();details={}
    def position(tag,anchors,total,out):
        asm=(w/('cs-'+('base' if tag=='base' else 'entry')+'.s')).read_text()
        for name in common:
            pattern=r'(?m)^'+re.escape(name)+r':'
            asm,n=re.subn(pattern,lambda m:'\t.org '+str(anchors[name])+', 0\n'+m[0],asm)
            assert n==1,(name,n)
        asm+='\n\t.text\n\t.org '+str(total)+', 0\n'
        f=tmp/(out+'.s');f.write_text(asm);obj=tmp/'X86DisassemblerDecoder.c.o'
        proc=sp.run(['clang','-c',f,'-o',obj],capture_output=True,text=True)
        if proc.returncode:
            save('assembly-'+out,dict(diagnostic=proc.stderr[:2400]))
            return None
        ar=w/(out+'.a');shutil.copyfile(orig[tag],ar);run('ar','rD',ar,obj)
        spec=extract(out,ar)
        assert spec['size']==total and all(spec['functions'][name][0]==off for name,off in anchors.items())
        assert all(spec['functions'][k][1]==v[1] for k,v in funcs[tag].items())
        assert list(members(ar))==list(members(orig[tag]))
        assert [n for n,digest in members(ar).items() if digest!=members_by_tag[tag][n]] in ([],['X86DisassemblerDecoder.c.o'])
        return ar
    members_by_tag={t:members(a) for t,a in orig.items()}
    target={n:funcs['base'][n][0] for n in common};total=maps['base']['size']
    right=position('changed',target,total,'changed-matched')
    if right is not None:
        strategy='match-natural-baseline-reader'
        staged={'base-matched':orig['base'],'changed-matched':right}
    else:
        # A shrinking cold function can make the original positions overlap.
        # Reserve the same slots for each pair, including gaps and alignment.
        alignment=max(16,maps['base']['align'],maps['changed']['align'])
        aligned=lambda v:(v+alignment-1)//alignment*alignment
        target={};prior=None
        for name in common:
            if prior is None:target[name]=aligned(max(f[name][0] for f in funcs.values()))
            else:target[name]=aligned(target[prior]+max(f[name][0]-f[prior][0] for f in funcs.values()))
            prior=name
        total=aligned(target[prior]+max(maps[t]['size']-f[prior][0] for t,f in funcs.items()))
        strategy='common-aligned-slots'
        staged={t+'-matched':position(t,target,total,t+'-matched') for t in orig}
        assert all(staged.values())
    anchor=programs['base']['sections']
    pinned={k:v[:2] for k,v in sorted(anchor.items(),key=lambda row:row[1][0]) if anchor['.text'][0]<v[0]<anchor['.fini'][0]}
    assert len(pinned)>=18 and all(k.startswith('.cs_') for k in pinned)
    natural={k:link(k,ar) for k,ar in staged.items()}
    need=max(sum(v['sections']['.text'][:2]) for v in natural.values())-min(addr for addr,size in pinned.values())
    delta=max(0,(need+4095)//4096)*4096
    anchors={k:[addr+delta,size] for k,(addr,size) in pinned.items()}
    script=w/'pinned.lds';script.write_text('SECTIONS {\n'+''.join(' %s 0x%x : { *(%s) }\n'%(k,v[0],k) for k,v in anchors.items())+'} INSERT BEFORE .fini;\n')
    for tag,ar in staged.items():
        programs[tag]=link(tag,ar,'-Wl,-T,'+str(script))
        assert all(programs[tag]['sections'][k][:2]==v for k,v in anchors.items())
    save('section-anchors',dict(delta=delta,sections=anchors))
    save('strategy',dict(kind=strategy,anchors=target,size=total))
    images={t:{k:v[k] for k in ('file','sections','functions')} for t,v in programs.items()}
    save('images',images)
    left,right=programs['base-matched'],programs['changed-matched']
    for k in ('.text','.rodata','.cs_x86_att_register_text'):
        assert left['sections'][k][:2]==right['sections'][k][:2],(k,left['sections'][k],right['sections'][k])
    hot=['cs_disasm_iter','cs_decode_full_insn','X86_getInstruction','decodeInstructionFull','X86_ATT_printInst','X86_ATT_appendRegister','SStream_concat','printRegName','X86_disasmIterText']
    # Several architectures compile local functions named printRegName. Identify
    # the AT&T one by its displacement from a global in the same input section.
    elf=ELFFile(io.BytesIO(sp.check_output(['ar','p',orig['base'],'X86ATTInstPrinter.c.o'])))
    sym=elf.get_section_by_name('.symtab')
    regs=sym.get_symbol_by_name('printRegName') or []
    printer,=sym.get_symbol_by_name('X86_ATT_printInst')
    aliases={};hot.remove('printRegName')
    for tag,v in programs.items():
        with (w/('att-'+tag)).open('rb') as f:
            tab=ELFFile(f).get_section_by_name('.symtab')
            owner='';local={}
            for s in tab.iter_symbols():
                if s['st_info']['type']=='STT_FILE':owner=s.name
                if s.name=='printRegName' and s['st_info']['type']=='STT_FUNC':
                    local[str(s['st_value'])]=owner
            aliases[tag]=local
    save('local-register-formatters',dict(input_symbols=len(regs),owners=aliases))
    if regs:
        reg,=regs;assert reg['st_shndx']==printer['st_shndx'] and reg['st_info']['bind']=='STB_LOCAL'
        for v in programs.values():
            anchor,=v['functions']['X86_ATT_printInst']
            address=anchor[1]+reg['st_value']-printer['st_value']
            match,=[s for s in v['functions']['printRegName'] if s[1:3]==[address,reg['st_size']]]
            v['functions']['X86ATTInstPrinter.c/printRegName']=[match]
        hot.append('X86ATTInstPrinter.c/printRegName')
    saved=rd(r/'matched-images.json')
    assert all(v['file']==saved[t] for t,v in programs.items())
    for k in hot:
        assert [x[:2] for x in left['functions'][k]]==[x[:2] for x in right['functions'][k]],k
        if k!='cs_disasm_iter':assert [x[2] for x in left['functions'][k]]==[x[2] for x in right['functions'][k]],k
    save('hot', {k:dict(identical=left['functions'][k]==right['functions'][k],natural=[programs[t]['functions'][k] for t in orig],placed=left['functions'][k]) for k in hot})
    inputs={s:(w/'libjpeg-pe32.text',w/(s+'.tsv'),'32') for s in meta['sets']}
    for s in ('putty-32-0.85','libmvec-amd64'):
        _,buf,ix,bits=cases[s+'/0'];inputs[s]=(buf,ix,bits)
    prof={}
    for api in ('capstone','private'):
        for mode in (1,2):
            row={t:cost(w,[w/('att-'+t),api,str(mode),'1',*inputs['libjpeg-pe32-sse2']]) for t in programs}
            assert len({(tuple(v['domain']),v['output']) for v in row.values()})==1
            assert all(row[t]['total']==row[t+'-matched']['total'] for t in orig)
            if api=='private':assert len({v['total'] for v in row.values()})==1
            prof[api+'/'+str(mode)]={k:v['per_record'] for k,v in row.items()}
    save('profiles',prof)


    fx=FixedProgram(w,'att',save,tuple(programs));times={}
    for s,args in inputs.items():
        for api,mode in [('private',1),('capstone',2)]:
            key='/'.join((s,api,str(mode)));labels=[t+suf for t in programs for suf in ('','-copy')]
            def sample(t,n):
                z=list(map(int,get('setarch',isa,'-R',fx.select(t),api,str(mode),str(n),*args).split()))
                assert len(z)==6 and min(z[:2])>0
                return z
            first={t:sample(t,1) for t in labels};assert len({tuple(v[2:]) for v in first.values()})==1
            n=max(1,math.ceil(12e6/min(v[0] for v in first.values())));truth=sample('base',n)[2:]
            rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']);blocks=[]
            for _ in range(21):
                rng.shuffle(labels);b={}
                for t in labels+labels[::-1]:
                    z=sample(t,n);assert z[2:]==truth
                    pair=b.setdefault(t,[0,0]);pair[0]+=z[0];pair[1]+=z[1]
                blocks.append(b)
            times[key]=dict(reps=n,truth=truth,blocks=blocks);save('timings',times)
    save('complete',dict(complete=True,isa=isa,strategy=strategy,inputs=meta,rows=len(times),source=spec))
