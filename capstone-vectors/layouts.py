import hashlib,json,os,shutil,subprocess as sp
from elftools.elf.elffile import ELFFile

def arrange(r,w,base,lib,ice,flags,images,isa,save):
    def run(*a,**opts):sp.run(a,check=True,stdout=sp.DEVNULL,**opts)
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    qualified=json.loads((r/'qualified-layouts.json').read_bytes())[isa]
    assert images==qualified['images']
    members=sp.check_output(['ar','t',lib],text=True).splitlines()
    member='X86PostPrinter.c.o';rest=[k for k in members if k!=member];assert len(rest)+1==len(set(members))
    root=w/'objects';root.mkdir();run('ar','x',lib,cwd=root)
    trial=w/'early.a';run('ar','rcsD',trial,member,*rest,cwd=root)
    run('clang++','-O3','-std=c++17','-I',base/'include','-c',r/'public-only.cpp','-o',w/'public-client.o')
    script=w/'dispatch.ld'
    script.write_text('SECTIONS { .cs_x86_postprinter_data : { *(.cs_x86_postprinter_data) } .cs_x86_postprinter_text : { *(.cs_x86_postprinter_text) } } INSERT AFTER .eh_frame;\n')
    proof={}
    for stem,obj in [('score','driver.o'),('att','att.o'),('api','public-client.o')]:
        def inspect(path):
            with path.open('rb') as f:
                elf=ELFFile(f)
                return {s.name:[s['sh_addr'],s['sh_size']] for s in elf.iter_sections() if s['sh_size'] and (s.name in ('.text','.rodata') or s.name.startswith('.cs_'))},[g['p_flags'] for g in elf.iter_segments() if g['p_type']=='PT_LOAD']
        baseline,_=inspect(w/(stem+'-base'))
        for tag,archive,extra in [('first',trial,[]),('placed',lib,['-Wl,-T,'+str(script)])]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,archive,*([ice] if stem!='api' else []),*flags,*extra,'-o',exe)
            shutil.copyfile(exe,w/(exe.name+'-copy'));digest=sha(exe);sec,loads=inspect(exe);assert all((flags & 3)!=3 for flags in loads)
            shifts={k:b[0]-sec[k][0] for k,b in baseline.items() if b[0]!=sec[k][0]};assert all(b[1]==sec[k][1] for k,b in baseline.items())
            if tag=='first':assert digest==qualified['first'][stem],(stem,digest,qualified['first'])
            proof[stem+'/'+tag]=dict(sha256=digest,shifts=shifts,unchanged=len(baseline)-len(shifts),sections=len(baseline),load_permissions=loads)
    save('linked-placements',proof)
