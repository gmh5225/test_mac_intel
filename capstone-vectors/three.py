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
    src=json.loads((r/'source.json').read_bytes());stages=('base','entry','records');selected='records';images={};isa=platform.machine()
    control=json.loads((r/'base-images.json').read_bytes())[isa]
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    solo_images={}
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        assert set(objs)==set(ref)
        delta=sorted(n for n in ref if ref[n]!=objs[n]);assert delta==([] if tag=='base' else ['X86DisassemblerDecoder.c.o']),(tag,delta)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        known=json.loads((r/'release-images.json').read_bytes()).get(src[tag]['commit'])
        if known:assert all(img[key]==known[key] for key in ('tree','archive','score','att','api')),(tag,img,known)
        member='X86DisassemblerDecoder.c.o'
        obj=w/'measured-vector.o';obj.write_bytes(sp.check_output(['ar','p',lib,member]))
        full=get('objdump','-dwr','--disassemble=decodeInstructionFull',obj).splitlines()
        assert any('<decodeInstructionFull>:' in line for line in full)
        save('full-operand-reader-'+tag,dict(sha=sha(obj),disassembly=full))
        obj.unlink()

        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    assert images==json.loads((r/'matched.json').read_bytes())
    pair=[w/'base.so',w/'records.so']
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,pair,get,json.loads((r/'published-panels.json').read_bytes()));save('pe32-panels',panels)

    if isa=='x86_64':
        from firmware_inputs import firmware
        bios,spans,evidence=firmware(w,images)
        previous=json.loads((r/'firmware-reference.json').read_bytes())
        assert all(evidence[k]==previous[k] for k in ('source','extents','code_bytes','code_sha256','extent_sha256','records')),(evidence,previous)
        save('seabios',evidence)
    from operand_cost import collect
    rows=collect(r,w,save,cases,bios,spans)
    assert len(rows)==12
    save('complete',dict(complete=True,source=src,images=images))
