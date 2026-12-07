from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib
import json
import subprocess as sp

def code_snapshot(elf):
    text={part.name:(part["sh_addr"], part.data()) for part in elf.iter_sections()
          if part["sh_flags"] & 4}
    symtab=elf.get_section_by_name(".symtab")
    functions={(sym.name, sym["st_value"], sym["st_size"]) for sym in symtab.iter_symbols()
               if sym["st_info"]["type"]=="STT_FUNC" and sym["st_size"] and sym["st_value"]}
    return text,functions


def prove_owner(before, after):
    old,old_functions=before
    new,new_functions=after
    assert old.keys()==new.keys()
    old_owner=[(start,size) for name,start,size in old_functions if name=="X86_writeMemoryOutput"]
    new_owner=[(start,size) for name,start,size in new_functions if name=="X86_writeMemoryOutput"]
    assert len(old_owner)==len(new_owner) <= 1
    outside=lambda symbols:{row for row in symbols if row[0]!="X86_writeMemoryOutput"}
    assert outside(old_functions)==outside(new_functions)
    result={"positions_held":True,"changed_outside_owner":{},"extent":[]}
    for name,(address,old_bytes) in old.items():
        new_address,new_bytes=new[name]
        assert address==new_address and len(old_bytes)==len(new_bytes),(name,address,new_address)
        allowed_lower=allowed_upper=0
        if name==".text" and old_owner:
            (old_start,old_size),=old_owner
            (new_start,new_size),=new_owner
            assert old_start==new_start and address<=old_start
            end=max(old_start+old_size,new_start+new_size)
            # Function size excludes the existing alignment before the next entry.
            nearest=min((addr for _,addr,_ in outside(old_functions)
                         if old_start < addr < address+len(old_bytes)), default=address+len(old_bytes))
            assert end<=nearest<=end+16,(end,nearest)
            allowed_lower,allowed_upper=old_start-address,nearest-address
            result["extent"]=[old_start,old_size,new_size,nearest]
        mismatches=sum(x!=y and not (allowed_lower<=i<allowed_upper)
                       for i,(x,y) in enumerate(zip(old_bytes,new_bytes)))
        if mismatches:
            result["changed_outside_owner"][name]=mismatches
    return result
from public_clients import link

def group(r, w, base, build, lib, flags, save):
    read = lambda f:json.loads(f.read_bytes())
    get = lambda *a:sp.check_output(a,text=True).strip()
    run = lambda *a:sp.run(a,check=True)
    spec=read(r/'source.json')
    assert set(spec)=={'base','comparison','entry'}
    for dialect in ('intel','att'):
        run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include',
            '-c',r/(dialect+'-driver.cpp'),'-o',w/(dialect+'.o'))
    placements={}
    snapshots={}
    for stage,node in spec.items():
        run('git','-C',base,'read-tree','--reset','-u','HEAD')
        patch=r/(stage+'.patch')
        assert hashlib.sha256(patch.read_bytes()).hexdigest()==node['sha256']
        if patch.stat().st_size:
            run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4')
        helper,=build.rglob('libcapstone_x86_printer_access.a')
        script=base/'arch/X86/X86PrinterAccess.ld'
        extra=[helper,'-Wl,--wrap=X86_get_op_access','-Wl,-T,'+str(script),
               '-Wl,--wrap=X86_option','-Wl,--wrap=X86_postprinter',
               '-Wl,--wrap=X86_scanNativeBatch','-Wl,--wrap=X86_decodeRegisterFallback32',
               '-Wl,--wrap=X86_decodeATT32VectorMiss']
        link(r,w,base,lib,[*flags,*extra],stage,save)
        for dialect in ('intel','att'):
            run('clang++',w/(dialect+'.o'),lib,*flags,*extra,'-o',w/(dialect+'-'+stage))
        placements[stage]={}
        snapshots[stage]={}
        for route in ('api','att','intel'):
            with (w/(route+'-'+stage)).open('rb') as f:
                elf=ELFFile(f)
                if stage in ('comparison','entry'):
                    snapshots[stage][route]=code_snapshot(elf)
                sections={s.name:[s['sh_addr'],s['sh_size'],s['sh_offset'],s['sh_flags']] for s in elf.iter_sections()
                          if s['sh_flags']&2}
                loads=[[seg['p_vaddr'],seg['p_memsz'],seg['p_flags']]
                       for seg in elf.iter_segments() if seg['p_type']=='PT_LOAD']
            placements[stage][route]=dict(sections=sections,loads=loads)
        save('placements',placements)
    proof={route:prove_owner(old,snapshots['entry'][route])
           for route,old in snapshots['comparison'].items()}
    save('owner-proof',proof)
    save('complete',dict(complete=True,source=spec))
