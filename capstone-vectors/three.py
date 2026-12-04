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
        extra={'X86AbsoluteRead32.c.o'} if tag=='records' else set()
        assert set(objs)==set(ref)|extra
        delta=sorted(extra|{n for n in ref if objs[n]!=ref[n]})
        required={'base':[], 'entry':['X86MemoryFallback32.c.o'], 'records':['X86AbsoluteRead32.c.o','X86MemoryFallback32.c.o','X86RegisterFallback32.c.o']}
        assert delta==required[tag],(tag,delta)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        known=json.loads((r/'release-images.json').read_bytes()).get(src[tag]['commit'])
        if known:assert all(img[key]==known[key] for key in ('tree','archive','score','att','api')),(tag,img,known)
        tests=json.loads((r/'test-revisions.json').read_bytes());unitpatch=r/'unit.patch';unit=base/'tests/unit/x86_simple_output.c'
        assert sha(unitpatch)==tests[tag]['sha256'] and tests[tag]['parent']==src[tag]['commit']
        run('git','-C',base,'apply','--index',unitpatch)
        assert get('git','-C',base,'write-tree')==tests[tag]['tree']
        def execute_unit(label,source,expected=0):
            exe=w/label
            run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base/'include','-I',base/'tests/unit',source,lib,'-lm','-o',exe)
            proc=sp.run([exe],capture_output=True,text=True)
            assert proc.returncode==expected,(label,proc.returncode,proc.stderr[-1200:])
            return dict(status=proc.returncode,observation=proc.stderr.strip(),program=sha(exe))
        checks={}
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert sha(lib)==img['archive']
        checks['full']=execute_unit('full-'+tag,unit)
        checks['focused']=execute_unit('focused-'+tag,r/'standalone.c')
        for name,path,original,mutated,signature in [
          ('bank','X86PackedMemoryOutput.h','&x86_simple_registers[2][rm];','&x86_simple_registers[3][rm];','0f 10 00'),
          ('signed','X86AbsoluteRead32.c','moffs ? (int64_t)(uint32_t)disp : disp','(int64_t)disp','a1 ff ff ff ff')]:
            if tag=='base' or (name=='signed' and tag!='records'):continue
            path=base/'arch/X86'/path;code=path.read_text();assert code.count(original)==1
            path.write_text(code.replace(original,mutated))
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            checks[name]=execute_unit('mutant-'+tag+name,r/'standalone.c',3)
            assert signature in checks[name]['observation'],checks[name]
            path.write_text(code)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
            assert sha(lib)==img['archive']
        get('git','-C',base,'apply','-R','--index',unitpatch)
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        save('unit-'+tag,dict(checks=checks,tests=tests[tag],image=img))
    save('complete',dict(complete=True,source=src,isa=isa,images=images))
