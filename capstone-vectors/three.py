from collections import Counter
from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib
import json
import platform
import subprocess as sp

def sha(data):return hashlib.sha256(data).hexdigest()
def get(*args):return sp.check_output(args,text=True).strip()
def layout(exe):
    with exe.open('rb') as inp:
        elf=ELFFile(inp)
        sections={s.name:[s['sh_addr'],s['sh_size'],sha(s.data())] for s in elf.iter_sections() if s['sh_flags']&4 and s['sh_size']}
        functions={}
        for z in elf.get_section_by_name('.symtab').iter_symbols():
            if z['st_info']['type']!='STT_FUNC' or not z['st_size'] or not isinstance(z['st_shndx'],int):continue
            sec=elf.get_section(z['st_shndx'])
            functions.setdefault(sec.name+'/'+z.name,[]).append([z['st_value'],z['st_size']])
        for v in functions.values():v.sort()
        return sections,functions

def group(r,w,src,build,lib,ice_lib,flags,save,m,cases):
    spec=json.loads((r/'small-width-source.json').read_bytes())
    root=spec['base']['tree']
    assert get('git','-C',src,'write-tree')==root
    observations={}
    reference=None
    for stage,desc in spec.items():
        get('git','-C',src,'read-tree','--reset','-u',root)
        if stage!='base':
            patch=r/(stage+'.patch')
            assert sha(patch.read_bytes())==desc['sha256']
            get('git','-C',src,'apply','--index',patch)
        assert get('git','-C',src,'write-tree')==desc['tree']
        sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        exe=w/('width-'+stage)
        sp.run(['clang++',w/'driver.o',lib,ice_lib,*flags,'-o',exe],check=True)
        if stage=='base':
            assert sha(exe.read_bytes())==sha((w/'runner').read_bytes())
            from lines import string_sites
            save('strlen-sites',string_sites(w,r,src,lib,ice_lib,flags,cases,exe))
        result={}
        for name in ('custom','narrow','exhaustive'):
            sp.run(['clang','-std=c11','-O2','-I',src,'-I',src/'include',r/(name+'.c'),lib,'-lm','-o',w/'probe'],check=True)
            result[name]=get(w/'probe')
        assert result['exhaustive']=='397056' and not result['custom']
        for key,case in cases.items():
            mode,raw,idx,bits=case
            if not mode:continue
            for api in ('capstone','private'):
                args=[api,str(mode),'1',raw,idx,bits]
                truth=get(w/'runner',*args).split()[2:]
                assert get(exe,*args).split()[2:]==truth
        sections,functions=layout(exe)
        obj=sp.check_output(['ar','p',lib,'X86ATTInstPrinter.c.o'])
        if stage=='base':reference=(sections,functions)
        base_secs,base_funcs=reference
        offsets=Counter()
        for k,vals in functions.items():
            if k not in base_funcs or len(base_funcs[k])!=len(vals):continue
            for prev,now in zip(base_funcs[k],vals):offsets[now[0]-prev[0]]+=1
        tracked={k:v for k,v in functions.items() if k.split('/')[-1] in (
            'printOperand','printNarrowImmediate','X86_ATT_printInst','X86_disasmIter32','X86_disasmIterText','X86_decodeOutputMiss32',
            'X86_printFeatureExtension','PPC_LLVM_printInstruction','RISCV_LLVM_printInstruction','cs_disasm_iter')}
        observations[stage]=dict(section_changes={k:[base_secs.get(k),sections.get(k)] for k in base_secs.keys()|sections.keys() if base_secs.get(k)!=sections.get(k)},
            tracked=tracked,relocated_functions=sum(v for k,v in offsets.items() if k!=0),offset_histogram=dict(offsets),object=sha(obj),executable=sha(exe.read_bytes()),unit=result,source=desc)
        save('assembly',observations)
    save('complete',dict(complete=True,isa=platform.machine(),source=spec,qualifying_runs=len(observations),timing=False))

