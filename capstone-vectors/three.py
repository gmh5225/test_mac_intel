from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib
import json
import subprocess as sp
from public_clients import link

def printer_symbols(elf):
    interesting=("tryOutput32","X86_disasmIter32","X86_decodeFixedRecord32")
    report={}
    for item in elf.get_section_by_name(".symtab").iter_symbols():
        name=item.name.split(".")[0]
        location=item["st_shndx"]
        if not item["st_size"] or not isinstance(location,int) or item["st_info"]["type"]!="STT_FUNC":
            continue
        section=elf.get_section(location)
        if name not in interesting and section.name not in (".cs_alias_lookup",".cs_alias_pattern_lookup"):
            continue
        offset=item["st_value"]-section["sh_addr"]
        size=item["st_size"]
        code=section.data()[offset:offset+size]
        assert len(code)==size
        report[item.name]=dict(start=item["st_value"],size=size,sha256=hashlib.sha256(code).hexdigest())
    return report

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
        for route in ('api','att','intel'):
            with (w/(route+'-'+stage)).open('rb') as f:
                elf=ELFFile(f)
                sections={s.name:[s['sh_addr'],s['sh_size'],s['sh_offset'],s['sh_flags']] for s in elf.iter_sections()
                          if s['sh_flags']&2}
                loads=[[seg['p_vaddr'],seg['p_memsz'],seg['p_flags']]
                       for seg in elf.iter_segments() if seg['p_type']=='PT_LOAD']
                selected=printer_symbols(elf)
            placements[stage][route]=dict(sections=sections,loads=loads,selected=selected)
        save('placements',placements)
    save('complete',dict(complete=True,source=spec))
