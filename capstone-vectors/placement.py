from pathlib import Path
import hashlib,json,subprocess as sp
from elftools.elf.elffile import ELFFile

def probe(r,w,source,lib,ice_lib,flags,images,save):
    def run(*a,**kw):sp.run(a,check=True,stdout=sp.DEVNULL,**kw)
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def positions(path):
        with path.open('rb') as f:
            elf=ELFFile(f)
            return {sec.name:[sec['sh_addr'],sec['sh_size']] for sec in elf.iter_sections()
                    if sec['sh_size'] and (sec.name in ('.text','.rodata') or sec.name.startswith('.cs_'))}
    stems=('api','score','att')
    base={s:positions(w/(s+'-base')) for s in stems};original={s:sha(w/(s+'-records')) for s in stems}
    save('baseline',base)
    members=sp.check_output(['ar','t',lib],text=True).splitlines()
    member='X86PostPrinter.c.o';index=members.index(member);rest=[n for n in members if n!=member]
    assert len(rest)+1==len(set(members))
    root=w/'members';root.mkdir();run('ar','x',lib,cwd=root)
    trial=w/'trial.a';exe=w/'layout-probe'
    args={'score':[w/'driver.o',trial,ice_lib],'att':[w/'att.o',trial,ice_lib],'api':[w/'public-client.o',trial]}
    run('clang++','-O3','-std=c++17','-I',source/'include','-c',r/'public-only.cpp','-o',w/'public-client.o')
    result={};layouts={s:{} for s in stems}
    def check(label,order,link_flags):
        trial.unlink(missing_ok=True);run('ar','rcsD',trial,*order,cwd=root)
        observation={}
        for s in stems:
            run('clang++',*args[s],*flags,*link_flags,'-o',exe);digest=sha(exe)
            if digest not in layouts[s]:
                v=positions(exe);missing=set(base[s])-set(v);assert not missing,missing
                shifts={k:v[k][0]-x[0] for k,x in base[s].items()}
                sizes={k:v[k][1]-x[1] for k,x in base[s].items() if v[k][1]!=x[1]}
                layouts[s][digest]=dict(shifts=shifts,sizes=sizes,
                    code_matches=sum(v==0 for k,v in shifts.items() if 'data' not in k),
                    data_matches=sum(v==0 for k,v in shifts.items() if 'data' in k),
                    inspected=len(shifts),postprinter=v['.cs_x86_postprinter_text'])
            observation[s]=digest
        if label==str(index):assert observation==original,(index,observation,original)
        result[label]=observation
    check(str(index),members,[])
    for pos in range(len(rest)+1):
        if pos!=index:check(str(pos),rest[:pos]+[member]+rest[pos:],[])
    script=w/'boundaries.ld';script.write_text('SECTIONS { .cs_x86_postprinter_text : { *(.cs_x86_postprinter_text) } } INSERT AFTER .fini;\nSECTIONS { .cs_x86_postprinter_data : { *(.cs_x86_postprinter_data) } } INSERT AFTER .eh_frame;\n')
    check('postexisting',members,['-Wl,-T,'+str(script)])
    save('placements',dict(members=members,index=index,layouts=layouts,positions=result,original=original))
    return len(result)
