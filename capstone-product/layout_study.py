"""Isolate executable and constant-data placement in the ordinary NeverD link."""
from collections import Counter
from pathlib import Path
import hashlib,json,math,os,random,shutil,statistics,subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram

def image(exe):
    out={}
    with exe.open('rb')as stream:
        elf=ELFFile(stream)
        for name in ('.text','.rodata','.data.rel.ro'):
            s=elf.get_section_by_name(name);out[name]=[s['sh_addr'],s['sh_size']]
        symbols={}
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            typ=sym['st_info']['type']
            if typ not in ('STT_FUNC','STT_OBJECT') or not isinstance(sym['st_shndx'],int) or not sym['st_size']:continue
            symbols.setdefault((typ,sym.name),[]).append((sym['st_value'],sym['st_size']))
    return out,{k:sorted(v)for k,v in symbols.items()}

from pad import padded

def compare(r,t,build,nd,cases,lib,binary,member,save,command):
    stages=('base','words','base_data','words_code')
    images={};regions={};symbols={};edits={}
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def copied(n,src):
        p=t/('layouts-'+n);shutil.copyfile(src,p);p.chmod(0o755);shutil.copyfile(p,t/(p.name+'-copy'))
        images[n]=sha(p);regions[n],symbols[n]=image(p)
    copied('base',t/'shipping.exe');copied('words',t/'base.exe')
    def link_command(product):
        target=product.relative_to(build).as_posix()
        query=sp.check_output(['ninja','-C',build,'-t','query',target],text=True)
        rule,=[line.split(':',1)[1].strip() for line in query.splitlines() if line.startswith('  input:')]
        entries=json.loads(sp.check_output(['ninja','-C',build,'-t','compdb','-x',rule]))
        task,=[j for j in entries if j['output']==target]
        assert Path(task['directory']).resolve()==build.resolve() and task['command']
        return task['command']
    commands=[link_command(p)for p in (lib,binary)]
    def relink(tag,obj):
        shutil.copyfile(obj,member)
        for name,cmd in zip(('archive','executable'),commands):
            command(['/bin/sh','-c',cmd],'relink-'+tag+'-'+name,build)
        digest=sha(obj)
        assert sha(member)==digest
        archived=sp.check_output(['ar','p',lib,member.name]);assert hashlib.sha256(archived).hexdigest()==digest
        return digest
    proofs={}
    for source,section in [('shipping','.rodata'),('base','.text')]:
        target=t/(source+'.o');example=t/'section-proof.o';payload=t/'section-proof.bin'
        with target.open('rb')as f:
            elf=ELFFile(f);sec=elf.get_section_by_name(section);payload.write_bytes(sec.data()+bytes(32))
            rel={z.name:[z.num_relocations(),hashlib.sha256(z.data()).hexdigest()] for z in elf.iter_sections() if z['sh_type'] in ('SHT_REL','SHT_RELA')}
        sp.run(['objcopy','--update-section',section+'='+str(payload),target,example],check=True)
        with example.open('rb')as f:
            elf=ELFFile(f);legacy={z.name:z.num_relocations() for z in elf.iter_sections()if z['sh_type']in('SHT_REL','SHT_RELA')}
        padded(target,example,section,32)
        with example.open('rb')as f:
            elf=ELFFile(f);checked={z.name:[z.num_relocations(),hashlib.sha256(z.data()).hexdigest()] for z in elf.iter_sections() if z['sh_type']in('SHT_REL','SHT_RELA')}
        assert checked==rel
        proofs[source]=dict(section=section,relocations=rel,legacy_counts=legacy,source_sha256=sha(target))
    save('relocation-controls',proofs)
    controls={}
    for original,tag in [('shipping','base'),('base','words')]:
        relink('control-'+tag,t/(original+'.o'))
        expected=sha(t/(original+'.exe'));actual=sha(binary)
        controls[tag]=dict(expected=expected,actual=actual)
        assert actual==expected,(tag,expected,actual)
    save('relink-controls',dict(products=controls,command_sha256=[hashlib.sha256(c.encode()).hexdigest()for c in commands]))
    # Each control changes only the trailing extent of one allocated section.
    for tag,src,goal,section in [('base_data','shipping','words','.rodata'),('words_code','base','base','.text')]:
        parent='base' if src=='shipping'else 'words'
        want=regions[goal][section][1];pad=want-regions[parent][section][1]
        for attempt in range(4):
            dst=t/(tag+'.o');padded(t/(src+'.o'),dst,section,pad,t/'section.bin')
            digest=relink(tag+'-'+str(attempt),dst)
            copied(tag,binary)
            current=regions[tag][section][1]
            if current==want:break
            pad+=want-current
        assert current==want,(tag,current,want)
        edits[tag]=dict(parent=parent,section=section,bytes=pad,source_member=sha(t/(src+'.o')),padded_member=digest)
    assert regions['base_data']['.text']==regions['base']['.text']
    assert regions['words_code']['.rodata']==regions['words']['.rodata']
    assert regions['base_data']['.data.rel.ro']==regions['words_code']['.data.rel.ro']
    labels=('base/words','base/base_data','words/words_code','base_data/words_code')
    layouts={}
    for pair in labels:
        a,b=pair.split('/');x,y=symbols[a],symbols[b];common=x.keys()&y.keys();hist={};foreign={}
        for typ in ('STT_FUNC','STT_OBJECT'):
            hist[typ]=Counter()
            for (kind,name)in sorted(common):
                if kind!=typ:continue
                u,v=x[(kind,name)],y[(kind,name)]
                if len(u)!=len(v):continue
                for old,new in zip(u,v):
                    if old[1]!=new[1]:continue
                    delta=new[0]-old[0];hist[typ][delta]+=1
                    if any(isa in name.lower()for isa in ('mips','ppc','powerpc','tryoutput32')):foreign.setdefault(name,[]).append((old[0],new[0],old[1],delta))
        layouts[pair]=dict(relocations={k:v.most_common()for k,v in hist.items()},foreign=foreign)
    save('placement',dict(inputs=images,edits=edits,regions=regions,comparisons=layouts,cpu=sp.check_output(['lscpu'],text=True)))
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});prog=FixedProgram(t,'layouts',save)
    def call(path,c,mode,n):
        sel=str(c['selector'])if c['selector']in (32,64)else{0:'arm64',1:'arm',2:'riscv64',3:'ppc64el',4:'mips64el'}[c['selector']]
        argv=['setarch',os.uname().machine,'-R',path,c['path'],sel,str(mode),str(n),*([c['intervals']]if 'intervals'in c else [])]
        vals=list(map(int,sp.check_output(argv,text=True,env=dict(os.environ,NEVERD_PROBE_BOTH_CLOCKS='1')).split()))
        assert len(vals)==6 and min(vals[0],vals[-1])>0
        return vals
    checks={}
    for c in cases:
        for mode in (range(6)if c['selector']in (32,64)else range(3)):
            key=c['name']+'/'+str(mode)
            vals={s:call(t/('layouts-'+s),c,mode,1)[1:-1]for s in stages}
            assert len({tuple(v)for v in vals.values()})==1,(key,vals)
            checks[key]=vals['base']
    assert len(checks)==69;save('all-layout-records',checks)
    focus={'mips64el-cat':[0,1],'mips64el-ls':[0,1],'mips64el-sort':[1],'ppc64el-cp':[1],'ppc64el-cat':[1],'libssl3t64-i386':[1,4,5],'putty-32-0.85':[1,4,5],'putty-64-0.85':[4,5],'libmvec-amd64':[4,5],'jpeg-avx2-i386':[4,5]}
    focus={a+'/'+str(i)for a,ms in focus.items()for i in ms};scores={}
    tags=[s+tail for s in stages for tail in ('','-copy')]
    for c in cases:
        for mode in range(6):
            key=c['name']+'/'+str(mode)
            if key not in focus:continue
            v=call(t/'layouts-base',c,mode,1);reps=max(1,math.ceil(10000/v[0]));expected=call(t/'layouts-base',c,mode,reps)[1:-1]
            rnd=random.Random('capstone-ELF-footprint/'+key);trials=[]
            for _ in range(23):
                order=tags.copy();rnd.shuffle(order);block={}
                for tag in order+order[::-1]:
                    v=call(prog.select(tag),c,mode,reps);assert v[1:-1]==expected
                    cell=block.setdefault(tag,[0,0]);cell[0]+=v[0];cell[1]+=v[-1]
                trials.append(block)
            scores[key]=dict(reps=reps,cycles=trials,checked=expected);save('timings',scores)
    assert set(scores)==focus;save('complete',dict(complete=True,real_workloads=len(focus),fields=len(checks),stages=stages))

