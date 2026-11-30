"""Replay GNU ld's natural archive-member choices and order, then vary this factor alone for baseline readers."""
from pathlib import Path
import hashlib,io,itertools,json,math,os,platform,random,re,shutil,subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    get=lambda *a:sp.check_output(a,text=True).strip()
    run=lambda *a,**kw:sp.run(a,check=True,**kw)
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    q=json.loads((r/'source.json').read_bytes());pri=json.loads((r/'prior.json').read_bytes());needs={};pictures={};files={}
    families=('score','foreign','api','att')
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    def directory(stage):
        path=w/('members-'+stage);path.mkdir();run('ar','x',lib,cwd=path);return path
    def link(fam,stage,objects,natural):
        exe=w/(fam+'-'+stage);mp=w/(fam+'-'+stage+'.map');args={'score':[w/'driver.o'],'att':[w/'att.o'],'foreign':['-O3','-std=c++17','-I',base/'include',r/'split-timing.cpp'],'api':['-O3','-std=c++17','-I',base/'include',r/'public-only.cpp']}[fam]
        run('clang++',*args,'-Wl,-Map='+str(mp),*objects,*([ice_lib]if fam in ('score','att')else[]),*flags,'-o',exe)
        if natural:
            header=mp.read_text().split('Discarded input sections')[0];names=[]
            for name in re.findall(r'(?m)^\S*libcapstone\.a\(([^) ]+\.o)\)',header):
                if name not in names:names.append(name)
            assert len(names)>25 and 'X86DisassemblerDecoder.c.o' in names,(fam,stage,names)
            needs.setdefault(fam,{})[stage]=names;save('members',needs)
        with exe.open('rb')as f:
            el=ELFFile(f);sections={}
            for i in el.iter_sections():
                if i['sh_flags']&2 and i.name!='.note.gnu.build-id':
                    sections[i.name]=[i['sh_addr'],i['sh_size'],hashlib.sha256(i.data()).hexdigest()]
            hot={}
            for i in el.get_section_by_name('.symtab').iter_symbols():
                if not isinstance(i['st_shndx'],int) or i['st_info']['type']!='STT_FUNC' or not i['st_size']:continue
                code=el.get_section(i['st_shndx']);start=i['st_value']-code['sh_addr']
                if i.name in ('main','cs_disasm_iter','X86_disasmIter32','X86_disasmIterText','X86_getInstruction','X86_scanNativeBatch','RISCV_get_insn_id','RISCV_LLVM_getInstruction','ARM_getInstruction','PPC_getInstruction','cs_decode_full_insn','X86_ATT_printInst','X86_writeVectorOutput'):
                    f.seek(code['sh_offset']+start);body=f.read(i['st_size']);hot[i.name]=[code.name,i['st_value'],i['st_size'],hashlib.sha256(body).hexdigest()]
        pictures.setdefault(fam,{})[stage]=dict(sha=sha(exe),sections=sections,hot=hot)
        save('images',pictures)
        return exe
    for stage in ('base','record'):
        if stage!='base':
            p=r/'record-only.patch';assert sha(p)==q['record']['sha256']
            run('git','-C',base,'apply','--index',p);assert get('git','-C',base,'write-tree')==q['record']['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert sha(lib)==pri[stage]['archive'],stage
        files[stage]=directory(stage)
        for fam in families:
            exe=link(fam,stage,[lib],True)
            if fam=='score':assert sha(exe)==pri[stage]['executable'],(stage,sha(exe),pri[stage])
            if fam in ('att','foreign'):assert sha(exe)==pri[stage][fam],(stage,fam,sha(exe),pri[stage])
            replay=link(fam,'replay-'+stage,[files[stage]/n for n in needs[fam][stage]],False)
            obs=pictures[fam];a=obs[stage]['sections'];b=obs['replay-'+stage]['sections']
            diff={k:[a.get(k),b.get(k)]for k in a.keys()|b.keys() if a.get(k)!=b.get(k)}
            save('replay-'+fam+'-'+stage,dict(differences=diff,exact=obs[stage]['hot']==obs['replay-'+stage]['hot']))
            assert not diff and obs[stage]['hot']==obs['replay-'+stage]['hot'],(stage,fam,list(diff))
            replay.unlink()
    decoder='X86DisassemblerDecoder.c.o'
    original=files['record']/decoder;swapped=w/'canonical-decoder.o'
    rel=get('readelf','-rW',original);assert sum('X86_decodePublicRecord' in line for line in rel.splitlines())==1
    run('objcopy','--redefine-sym','X86_decodePublicRecord=cs_decode_full_insn',original,swapped)
    controls={}
    for fam in families:
        names=needs[fam]['record'];assert names.count(decoder)==1
        target=link(fam,'placed',[swapped if n==decoder else files['record']/n for n in names],False)
        active=w/(fam+'-record');imgs=pictures[fam]
        x=imgs['record']['sections'];y=imgs['placed']['sections'];assert x.keys()==y.keys() and all(x[n][:2]==y[n][:2] for n in x)
        sections=[n for n in x if x[n][2]!=y[n][2]];assert sections==['.text'],(fam,sections)
        hot=imgs['record']['hot'];peer=imgs['placed']['hot'];assert all(hot[k][:3]==peer[k][:3] for k in hot)and hot.keys()==peer.keys()
        assert [k for k in hot if hot[k]!=peer[k]]==['cs_disasm_iter'],(fam,hot,peer)
        with active.open('rb')as f,target.open('rb')as g:
            u=ELFFile(f).get_section_by_name('.text');v=ELFFile(g).get_section_by_name('.text')
            addresses=[u['sh_addr']+i for i,(b,c)in enumerate(zip(u.data(),v.data())) if b!=c]
        start=hot['cs_disasm_iter'][1];length=hot['cs_disasm_iter'][2]
        assert 1<=len(addresses)<=4 and addresses[-1]-addresses[0]<4 and start<=addresses[0]<=addresses[-1]<start+length,(fam,addresses)
        controls[fam]=dict(addresses=addresses,section=sections[0],function='cs_disasm_iter',offsets=[addr-start for addr in addresses],layout_equal=True)
    save('control',controls);save('members',needs);save('images',pictures)
    corpus={}
    for sample in json.loads((r/'training.json').read_bytes()):
        arch=sample['arch']
        if arch not in ('arm','ppc64el','mips64el'):continue
        deb=w/(arch+'.deb');run('curl','-fsSL','--retry','3','--max-time','120',sample['url'],'-o',deb)
        assert sha(deb)==sample['package_sha256'];data=deb_binary(deb,'ls');deb.unlink();sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text')
        path=w/(arch+'-ls.text');path.write_bytes(sec.data());corpus[arch]=(path,sec['sh_addr'])
    assert len(corpus)==3
    # The scored mixed consumer and pure public consumer are natural application link patterns.
    # The placed executable is diagnostic and never a candidate for release.
    observations={};stages=('base','placed','record')
    for fam in families:
        for stage in stages:shutil.copy2(w/(fam+'-'+stage),w/(fam+'-'+stage+'-copy'))
        runner=FixedProgram(w,fam,save)
        tests={}
        if fam=='score':
            for key in ('putty-32-0.85/0','putty-complete/0','jpeg-avx2-i386/0','libssl3t64-amd64/0','openssl-expanded/0','libmvec-amd64/2'):
                mode,f,idx,bits=cases[key]
                for engine in ('private','capstone'):tests[engine+'/'+key]=[engine,str(mode),None,f,idx,bits]
        elif fam=='att':
            for sample in ('putty-32-0.85','openssl-ifma','openssl-expanded','libmvec-amd64'):
                for m in (1,2):
                    key=sample+'/'+str(m);mode,f,idx,bits=cases[key]
                    tests['capstone/'+key]=['capstone',str(mode),None,f,idx,bits]
        elif fam=='api':
            for key,arch in [('putty-32-0.85','i386'),('libmvec-amd64','amd64')]:
                _,f,_,bits=cases[key+'/0']
                for mode in (0,1,2):tests[key+'/'+str(mode)]=[arch,f,str(mode),None,'0']
        else:
            for arch,(f,ip) in corpus.items():
                for mode in (0,1,2):tests[arch+'/'+str(mode)]=[arch,f,str(mode),None,str(ip)]
        for key,args in tests.items():
            pos=args.index(None)
            def visit(tag,n):
                vals=args.copy();vals[pos]=str(n)
                return list(map(int,get('setarch',platform.machine(),'-R',runner.select(tag),*vals).split()))
            tags=[s+t for s in stages for t in ('','-copy')]
            once={s:visit(s,1) for s in tags};assert len({tuple(v[2:])for v in once.values()})==1
            reps=max(1,math.ceil(8000000/min(v[0] for v in once.values())));expected=visit('base',reps)[2:]
            seed='static extraction '+fam+key+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID'];rng=random.Random(seed);blocks=[]
            for _ in range(23):
                rng.shuffle(tags);row={}
                for stage in tags+tags[::-1]:
                    v=visit(stage,reps);assert v[2:]==expected and min(v[:2])>0
                    cell=row.setdefault(stage,[0,0]);cell[0]+=v[0];cell[1]+=v[1]
                blocks.append(row)
            observations[fam+'/'+key]=dict(reps=reps,fields=expected,blocks=blocks);save('timings',observations)
    save('complete',dict(complete=True,rows=len(observations),source=q,cpu=get('lscpu')))

