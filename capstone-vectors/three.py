from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
from public_clients import link
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a,env=None):return sp.check_output(a,text=True,env=env).strip()
    def run(*a):sp.run(a,check=True)
    src=json.loads((r/'source.json').read_bytes());stages=('base','records');selected='records';images={};isa=platform.machine()
    control=json.loads((r/'base-images.json').read_bytes())[isa]
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()};ref=control['objects']
        added=sorted(set(objs)-set(ref));assert not set(ref)-set(objs) and added==(['X86PostPrinter.c.o'] if tag=='records' else []),(tag,added)
        if tag=='records':
            run('python3','-B',base/'suite/synctools/x86_operand_specializations.py','--check')
            obj=w/'postprinter.o';obj.write_bytes(sp.check_output(['ar','p',lib,'X86PostPrinter.c.o']))
            with obj.open('rb') as fh:
                elf=ELFFile(fh);gate={k:[elf.get_section_by_name(k)['sh_size'],hashlib.sha256(elf.get_section_by_name(k).data()).hexdigest()] for k in ('.cs_x86_postprinter_text','.cs_x86_postprinter_data')}
                assert all(v[0]>0 for v in gate.values());save('vex-sections',gate)
        mapper=w/'mapping.o';mapper.write_bytes(sp.check_output(['ar','p',lib,'X86Mapping.c.o']))
        with mapper.open('rb') as fh:
            elf=ELFFile(fh);save('mapping-sections-'+tag,{sec.name:[sec['sh_size'],hashlib.sha256(sec.data()).hexdigest()] for sec in elf.iter_sections() if sec['sh_flags']&2 and sec['sh_type']=='SHT_PROGBITS'})
        delta=sorted(n for n in ref if ref[n]!=objs[n]);assert delta==(['X86Mapping.c.o'] if tag!='base' else []),(tag,delta)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta,added=added)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    save('images',images)
    from placement import probe
    accepted=json.loads((r/'original-images.json').read_bytes())[isa]
    assert images==accepted
    n=probe(r,w,base,lib,ice_lib,flags,images,save)
    save('complete',dict(complete=True,isa=isa,source=src,positions=n,images=images))
