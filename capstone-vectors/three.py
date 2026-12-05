from pathlib import Path
import hashlib,json,math,os,platform,random,shlex,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*a,**kw):sp.run(a,check=True,**kw)
    def get(*a):return sp.check_output(a,text=True).strip()
    spec=rd(r/'source.json');known=rd(r/'known-images.json');img={};counts={};verified={}
    names=('cpython-pe32','libssl3t64-i386','jpeg-avx2-i386','libmvec-amd64','putty-64-0.85')
    data={k:cases[k+'/0'] for k in names if k+'/0' in cases}
    if 'cpython-pe32' not in data:
        import io,struct,zipfile
        ref=rd(r/'extensions.json');raw=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url']]);assert hashlib.sha256(raw).hexdigest()==ref['package']
        q=ref['modules']['python312.dll']
        with zipfile.ZipFile(io.BytesIO(raw)) as zp:member=zp.read('python312.dll')
        assert hashlib.sha256(member).hexdigest()==q['file_sha256'];pe=struct.unpack_from('<I',member,60)[0];n=struct.unpack_from('<H',member,pe+6)[0];beg=pe+24+struct.unpack_from('<H',member,pe+20)[0];ent,=[k for k in range(beg,beg+n*40,40) if member[k:k+8].rstrip(bytes(1))==b'.text'];size,_,_,at=struct.unpack_from('<IIII',member,ent+8);f=w/'whole-python312.text';f.write_bytes(member[at:at+size]);assert sha(f)==q['text_sha256'] and size==q['bytes'];ix=w/'whole-python312.tsv';ix.write_text('0 %d %d'%(size,q['base'])+chr(10));assert ix.read_bytes().splitlines()==[b'0 %d %d'%(size,q['base'])];data['cpython-pe32']=(0,f,ix,'32')
    assert set(data)==set(names),data.keys()
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'controlled-driver.cpp','-o',w/'controlled-driver.o')
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    from elftools.elf.elffile import ELFFile
    target='.cs_x86_batch32_text';last='.cs_x86_batch64_text';layouts={};images={};reference=rd(r/'linked-reference.json')
    def layout(exe):
        with exe.open('rb') as f:
            elf=ELFFile(f)
            sections={x.name:[x['sh_addr'],x['sh_size'],x['sh_flags']] for x in elf.iter_sections() if x['sh_flags']&2}
            loops={sym.name:[sym['st_value'],sym['st_size']] for sym in elf.get_section_by_name('.symtab').iter_symbols() if sym.name in ('scanBatch32','scanBatch64','cs_disasm_iter','tryOutput32','tryOutput64')}
            assert len(loops)==5
            return dict(sections=sections,symbols=loops)
    def link(tag,extra=()):
        exe=w/('score-'+tag);run('clang++',w/'controlled-driver.o',w/'control.o',lib,ice_lib,*flags,*extra,'-o',exe)
        shutil.copyfile(exe,w/(exe.name+'-copy'));images[tag]=sha(exe);layouts[tag]=layout(exe)
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==node['tree']
        if tag=='entry':continue
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert sha(lib)==reference[tag]['archive']
        cmd,=[q for q in rd(build/'compile_commands.json') if Path(q['file']).name=='cs.c'];args=shlex.split(cmd['command'])
        args[args.index('-o')+1]=str(w/'control.o');args[args.index(cmd['file'])]=str(r/'control.c');args+=['-I',str(base)];run(*args,cwd=cmd['directory'])
        link(tag);assert images[tag]==reference[tag]['program'],(tag,images[tag])
    baseline=layouts['base']['symbols'];candidate=layouts['records']['symbols'];sec=layouts['records']['sections'];address=sec[target][0]
    before=max((v[0],s) for s,v in sec.items() if v[0]<address and v[2]&4 and v[1])[1]
    assert before.startswith('.cs_') and sec[before][0]+sec[before][1]<=address,(before,target)
    assert sec[target][0]==candidate['scanBatch32'][0] and sec[last][0]==candidate['scanBatch64'][0]
    assert sec[target][0]+sec[target][1]<=sec[last][0]
    staged=['base','records']
    for name,mod in [('line',64),('page',4096)]:
        size=(baseline['scanBatch32'][0]-candidate['scanBatch32'][0])%mod
        assert size and size%16==0 and (candidate['scanBatch64'][0]+size-baseline['scanBatch64'][0])%mod==0
        for prefix,sect in [('before',before),('after',last)]:
            tag=name+'_'+prefix;asm=w/(tag+'.S');obj=w/(tag+'.o');asm.write_text(f'.section {sect},"ax",@progbits\n.zero {size}\n.section .note.GNU-stack,"",@progbits\n');run('clang','-c',asm,'-o',obj);link(tag,[obj]);staged.append(tag)
        a,b=(layouts[name+'_'+key] for key in ('before','after'))
        changed={k for k,v in a['sections'].items() if v[0]!=b['sections'][k][0]}
        assert changed=={target,last} and a['sections'][target][0]-b['sections'][target][0]==size,(name,changed)
        assert {k for k,v in a['symbols'].items() if v!=b['symbols'][k]}=={'scanBatch32','scanBatch64'}
    save('layout',layouts);save('images',images)
    assert images==rd(r/'offset-images.json'),images
    fixed=FixedProgram(w,'score',save,staged);os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});isa=platform.machine();out={}
    for sample,mode in [('jpeg-avx2-i386',0),('libmvec-amd64',0),('cpython-pe32',0),('putty-64-0.85',2),('libmvec-amd64',2)]:
        _,f,ix,bits=data[sample];tags=[t+c for t in staged for c in ('','-copy')]
        def visit(t,n):return list(map(int,get('setarch',isa,'-R',fixed.select(t),'private',str(mode),str(n),f,ix,str(bits)).split()))
        first={t:visit(t,1) for t in tags};assert len(set(tuple(a[2:]) for a in first.values()))==1
        reps=max(1,math.ceil(9e6/min(z[0] for z in first.values())));want=visit(tags[0],reps)[2:]
        key=sample+'/'+str(mode);rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key);blocks=[]
        for _ in range(15):
            rng.shuffle(tags);z={}
            for t in tags+tags[::-1]:
                v=visit(t,reps);assert v[2:]==want and min(v[:2])>0
                slots=z.setdefault(t,[0,0]);slots[0]+=v[0];slots[1]+=v[1]
            blocks.append(z)
        out[key]=dict(blocks=blocks,domain=want,reps=reps);save('timings',out)
    save('complete',dict(source=spec,complete=True,workloads=len(out),images=images))
