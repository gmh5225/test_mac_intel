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
        delta=sorted(n for n in ref if ref[n]!=objs[n]);assert delta==([] if tag=='base' else ['ARMFormattedChar.c.o','ARMInstPrinter.c.o']),(tag,delta)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        known=json.loads((r/'release-images.json').read_bytes()).get(src[tag]['commit'])
        if known:assert all(img[key]==known[key] for key in ('tree','archive','score','att','api')),(tag,img,known)
        exe=w/('options-'+tag);run('clang++',w/'riscv-options.o',lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        if tag=='base':assert img==json.loads((r/'measured-base.json').read_bytes())
        obj=w/'arm-printer.o';obj.write_bytes(sp.check_output(['ar','p',lib,'ARMInstPrinter.c.o']))
        for f in ('printAddrModeImm12Operand_0','printModImmOperand'):
            asm=get('objdump','-dwr','--disassemble='+f,obj)
            assert '<'+f+'>:' in asm
            save('code-'+tag+'-'+f,dict(sha=sha(obj),lines=asm.splitlines()))
        plain=w/'printer-code';run('objcopy','--dump-section','.text='+str(plain),obj)
        plain_hash=sha(plain);plain.unlink()
        if tag=='base':arm_printer_hash=plain_hash
        assert plain_hash==arm_printer_hash
        shape=dict(printer_sha=plain_hash)
        if tag!='base':
            exe=w/'prefix-stream'
            run('clang','-std=c11','-O2','-Werror','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',r/'arm-prefix-states.c',lib,'-lm','-o',exe)
            shape['states']=list(map(int,get(exe).split()));assert shape['states']==[5600,1984]
        save('arm-prefix-'+tag,shape)
        obj.unlink()
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    exe=w/'arm-operands';run('clang','-std=c11','-O2','-Werror','-I',base/'include',r/'arm-operands.c','-ldl','-o',exe)
    expected=json.loads((r/'arm-expected.json').read_bytes());verified={}
    for tag in ('entry','records'):
        rows=list(map(int,get(exe,w/'base.so',w/(tag+'.so')).split()))
        assert len(rows)==5 and rows[0]==expected[tag][0] and rows[1:3]==expected[tag][1:3] and rows[3]>rows[4]>0,(tag,rows)
        verified[tag]=rows
    save('arm-validation',verified)
    assert images==json.loads((r/'images.json').read_bytes())
    from coreutils import measure
    measure(r,w,base,save,isa)
    save('complete',dict(complete=True,source=src,images=images))
