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
    q=json.loads((r/'source.json').read_bytes());pri=json.loads((r/'base-images.json').read_bytes())['x86_64'];needs={};pictures={};files={}
    families=('foreign','api')
    def link(fam,stage,objects,natural):
        exe=w/(fam+'-'+stage);mp=w/(fam+'-'+stage+'.map');args={'score':[w/'driver.o'],'foreign':['-O3','-std=c++17','-I',base/'include',r/'split-timing.cpp'],'api':['-O3','-std=c++17','-I',base/'include',r/'public-only.cpp']}[fam]
        run('clang++',*args,'-Wl,-Map='+str(mp),*objects,*([ice_lib]if fam=='score'else[]),*flags,'-o',exe)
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
    stages=('base','placed','guarded')
    for stage in stages:
        if stage!='base':
            patch=r/(stage+'.patch');assert sha(patch)==q[stage]['increment_sha256']
            run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==q[stage]['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        else:assert sha(lib)==pri['archive']
        for fam in families:
            link(fam,stage,[lib],True)
            pictures[fam][stage]['archive']=sha(lib)
            hot=pictures[fam][stage]['hot']
            assert ('X86_disasmIterText' in hot)==(stage!='base')
            assert 'X86_scanNativeBatch' not in hot
    save('members',needs);save('images',pictures)
    corpus={}
    for sample in json.loads((r/'training.json').read_bytes()):
        arch=sample['arch']
        if arch not in ('arm64','arm','mips64el','ppc64el','riscv64'):continue
        deb=w/(arch+'.deb');run('curl','-fsSL','--retry','3','--max-time','120',sample['url'],'-o',deb)
        assert sha(deb)==sample['package_sha256'];data=deb_binary(deb,'ls');deb.unlink();sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text')
        path=w/(arch+'-ls.text');path.write_bytes(sec.data());corpus['aarch64' if arch=='arm64' else arch]=(path,sec['sh_addr'])
    assert len(corpus)==5
    observations={}
    for fam in families:
        for stage in stages:shutil.copy2(w/(fam+'-'+stage),w/(fam+'-'+stage+'-copy'))
        runner=FixedProgram(w,fam,save)
        tests={}
        if fam=='api':
            for key,arch in [('putty-32-0.85','i386'),('putty-64-0.85','amd64'),('libmvec-amd64','amd64'),('libssl3t64-i386','i386'),('jpeg-avx2-i386','i386')]:
                _,f,index,bits=cases[key+'/0']
                assert (arch=='i386')==(bits=='32')
                starts={int(ip)-int(offset) for offset,_,ip in (line.split() for line in index.read_text().splitlines())}
                assert len(starts)==1,(key,starts)
                address=str(starts.pop())
                for mode in (0,1,2):tests[key+'/'+str(mode)]=[arch,f,str(mode),None,address]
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

