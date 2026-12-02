from pathlib import Path
import hashlib,json,os,shutil,subprocess as sp
from elftools.elf.elffile import ELFFile

def get(*args,cwd=None):return sp.check_output(args,cwd=cwd,text=True,stderr=sp.STDOUT).strip()
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def layout(path):
    with path.open('rb') as stream:
        elf=ELFFile(stream)
        return {s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()] for s in elf.iter_sections() if s['sh_size'] and (s['sh_flags']&4 or 'rodata' in s.name)}
def score(t,lib,target):
    get('clang++',t/'score-driver.o',lib,t/'ice-adapter/target/release/libiced_compare.a','-lpthread','-lm','-ldl','-no-pie','-o',target)
def initialize(r,t,cs,lib,program,save):
    src=r.parent/'iced-source';src.mkdir()
    get('git','init','-q',src)
    rev=(r/'iced-revision.txt').read_text().strip()
    get('git','-C',src,'fetch','-q','--depth','1','https://github.com/NeverSight/iced.git',rev)
    get('git','-C',src,'checkout','--detach','-q','FETCH_HEAD')
    assert get('git','-C',src,'rev-parse','HEAD')==rev
    ad=t/'ice-adapter';ad.mkdir()
    for file in ('Cargo.lock','iced.rs'):shutil.copyfile(r/file,ad/file)
    (ad/'Cargo.toml').write_text((r/'Cargo.toml').read_text().replace('ICED_ROOT',str(src)))
    try:
        get('cargo','build','--locked','--release',cwd=ad)
    finally:
        shutil.rmtree(src)
    get('clang++','-O3','-DNDEBUG','-std=c++17','-I',cs,'-I',cs/'include','-c',r/'driver.cpp','-o',t/'score-driver.o')
    score(t,lib,t/'score-base')
    reference=dict(product=layout(program),score=layout(t/'score-base'))
    order=get('ar','t',lib).splitlines()
    receipts=json.loads((r/'references.json').read_bytes())
    assert sha(lib)==receipts['archives']['base']
    check={}
    for client,kinds in reference.items():
        actual=[k for k,v in sorted(kinds.items(),key=lambda row:row[1][0]) if k.startswith('.cs_') and 'rodata' not in k]
        assert actual==receipts['base_order'][client],(client,actual,receipts['base_order'][client])
        check[client]=actual
    state=dict(reference=reference,archive_order=order,base_orders=check,iced=rev)
    (t/'baseline-geometry.json').write_text(json.dumps(state))
    save('joint-baseline',state)
def choose(r,t,lib,build,program,save):
    refs=json.loads((t/'baseline-geometry.json').read_bytes())
    expected=json.loads((r/'references.json').read_bytes())
    original=refs['archive_order'];stock=get('ar','t',lib).splitlines()
    assert sha(lib)==expected['archives']['stock']
    leaf='X86Vex2MemoryOutput.c.o';assert set(stock)==set(original)|{leaf}
    root=t/'members';root.mkdir();get('ar','x',lib,cwd=root)
    saved=sha(program)
    layouts={}
    def measure(order):
        temp=t/'rearranged.a';temp.unlink(missing_ok=True)
        get('ar','crsD',temp,*(root/m for m in order))
        assert get('ar','t',temp).splitlines()==order
        os.replace(temp,lib)
        score(t,lib,t/'score-placement')
        program.unlink(missing_ok=True)
        get('ninja','-C',build,'capstone-product')
        return dict(product=layout(program),score=layout(t/'score-placement'))
    specs={'stock':stock}
    for pos in range(len(original)+1):
        specs['original-'+str(pos)]=original[:pos]+[leaf]+original[pos:]
    i386='X86Vex32Output.c.o';mem='X86MemoryFallback32.c.o';reg='X86RegisterFallback32.c.o'
    for partners in ((mem,),(reg,),(mem,reg)):
        head=[m for m in original if m not in partners]
        i=head.index(i386)+1
        head[i:i]=partners
        for anchor in ('front','after-readers','tail'):
            pos=0 if anchor=='front' else i+len(partners) if anchor=='after-readers' else len(head)
            specs['-'.join([*partners,anchor])]=head[:pos]+[leaf]+head[pos:]
    protected=('.cs_x86_i386_text','.cs_x86_memory_fallback32_text','.cs_x86_register_fallback32_text')
    best=None
    for label,order in specs.items():
        maps=measure(order)
        if label=='stock':assert sha(program)==saved,(sha(program),saved)
        clients={}
        for client,layout_ in maps.items():
            base=refs['reference'][client]
            assert all(base[k][1]==layout_[k][1] for k in protected)
            offsets={k:layout_[k][0]-base[k][0] for k in protected}
            text=[k for k in base if k.startswith('.cs_') and 'rodata' not in k]
            data=[k for k in base if 'rodata' in k]
            moved={k:layout_[k][0]-base[k][0] for k in text if layout_[k][0]!=base[k][0]}
            clients[client]=dict(protected=offsets,changed_code=[k for k in protected if base[k][2]!=layout_[k][2]],all_text=moved,
                 read_only={k:layout_[k][0]-base[k][0] for k in data if layout_[k][0]!=base[k][0]})
        counts=[sum(v!=0 for v in c['protected'].values()) for c in clients.values()]
        rank=(max(counts),sum(counts),sum(len(c['all_text']) for c in clients.values()),
              sum(abs(v) for c in clients.values() for v in c['protected'].values()),
              sum(len(c['changed_code']) for c in clients.values()),sum(abs(v) for c in clients.values() for v in c['read_only'].values()),label)
        layouts[label]=dict(order=order,clients=clients,rank=rank,product=sha(program),score=sha(t/'score-placement'))
        if best is None or rank<best[0]:
            best=rank,label
            shutil.copyfile(lib,t/'best.a')
    selected=best[1]
    shutil.copyfile(t/'best.a',lib)
    program.unlink(missing_ok=True)
    get('ninja','-C',build,'capstone-product')
    score(t,lib,t/'score-selected')
    assert sha(program)==layouts[selected]['product'] and sha(t/'score-selected')==layouts[selected]['score']
    save('placement',dict(selected=selected,observations=layouts,rank=list(best[0]),exact_both=best[0][0]==0))

