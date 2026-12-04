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
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base/'include','-c',r/'riscv-options.cpp','-o',w/'riscv-options.o')
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        assert set(objs)==set(ref)
        delta=sorted(n for n in ref if ref[n]!=objs[n])
        if tag=='base':assert not delta
        if tag=='entry':assert {'cs.c.o','X86DisassemblerDecoder.c.o'}<=set(delta)
        if tag=='records':assert delta==['X86DisassemblerDecoder.c.o'],delta
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        if tag=='base':assert img==json.loads((r/'measured-base.json').read_bytes())
        def binds(exe):
            return [line.strip().split()[-2] for line in get('nm','-a',exe).splitlines() if line.strip().split()[-1:]==['X86_disasmIterText']]
        bind={name:binds(w/(name+'-'+tag)) for name in ('api','score','att')}
        assert not any(s.lower()=='t' for s in bind['api']),bind
        assert all(any(s.lower()=='t' for s in bind[name]) for name in ('score','att')),bind
        save('binding-'+tag,bind)
        exe=w/('options-'+tag);run('clang++',w/'riscv-options.o',lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        if tag!='base':
            name='cs.c.o' if tag=='entry' else 'X86DisassemblerDecoder.c.o'
            obj=w/'owner.o';obj.write_bytes(sp.check_output(['ar','p',lib,name]))
            matches=[t.split() for t in get('readelf','-Ws',obj).splitlines() if t.split()[-1:]==['X86_disasmIterText']]
            assert len(matches)==1 and matches[0][4]=='WEAK' and matches[0][6]=='UND',matches
            save('optional-reference-'+tag,dict(member=name,symbol=matches[0]));obj.unlink()
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    assert images==json.loads((r/'matched.json').read_bytes())
    pair=[w/'base.so',w/'records.so']
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,pair,get,json.loads((r/'published-panels.json').read_bytes()));save('pe32-panels',panels)

    from scan_cost import collect
    collect(r,w,save,cases)
    save('complete',dict(complete=True,source=src,images=images))
