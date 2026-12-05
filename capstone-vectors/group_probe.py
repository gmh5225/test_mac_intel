from collections import Counter
from pathlib import Path
from io import BytesIO
from hashlib import sha256
import subprocess as sp
from elftools.elf.elffile import ELFFile

def collect(stage, base, build, lib, r, w, data, meta):
    digest=lambda b:sha256(b).hexdigest()
    info={}
    for obj in ('X86Sse64Output.c.o','X86VectorFallback64.c.o','X86MemoryFallback32.c.o'):
        elf=ELFFile(BytesIO(sp.check_output(['ar','p',lib,obj])))
        tab=elf.get_section_by_name('.symtab')
        by_name={}
        for sym in tab.iter_symbols():
            s=sym.entry
            if s.st_info.type not in ('STT_FUNC','STT_OBJECT') or not s.st_size or not isinstance(s.st_shndx,int):continue
            sec=elf.get_section(s.st_shndx)
            start=s.st_value-sec['sh_addr']
            by_name[sym.name]=[s.st_size,digest(sec.data()[start:start+s.st_size])]
        info[obj]=dict(symbols=by_name,sections={s.name:[s.data_size,digest(s.data())] for s in elf.iter_sections() if s.name.startswith('.cs_x86_')})
    cap=base/'cs.c';z=cap.read_text();a="/* Keep the full decoder's stack frame";b='MCInst_InitX86(&mci);'
    assert z.count(a)==z.count(b)==1
    archive=digest(lib.read_bytes());census={}
    try:
        cap.write_text(z.replace(a,'static uint64_t generic_count;\nuint64_t cs_profile_generic_count(void) { return generic_count; }\n'+a).replace(b,'++generic_count;\n\t\t'+b))
        def compile_():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True,stdout=sp.DEVNULL)
        compile_()
        exe=w/'probe';sp.run(['clang++','-O2','-std=c++17','-I',base/'include',r/'probe.cpp',lib,'-lm','-o',exe],check=True)
        for sample in meta['sets']:
            ix=w/(sample+'.tsv')
            for api in ('private','capstone'):
                for dial in ('intel','att'):
                    for detail in (0,1):
                        counts=Counter();records=[]
                        for line in sp.check_output([exe,data,ix,dial,api,str(detail)],text=True).splitlines():
                            sym,off,n,ident,full,mn=line.split('\t')
                            if int(full):counts[mn]+=1
                            records.append('/'.join((sym,off,n,ident,mn)))
                        assert len(records)==(11123 if sample.endswith('sse2') else 8113)
                        census['/'.join((sample,dial,api,str(detail)))]=dict(total=len(records),signature=digest('\n'.join(records).encode()),full=sum(counts.values()),mnemonics=dict(counts.most_common()))
    finally:
        cap.write_text(z)
    compile_()
    assert archive==digest(lib.read_bytes())
    return dict(census=census,objects=info)

