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
    oracle=json.loads((r/'oracle.json').read_bytes());assert sha(r/'oracle.patch')==oracle['sha256']
    get('git','-C',base,'apply','--index',r/'oracle.patch');assert get('git','-C',base,'write-tree')==oracle['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/'oracle.so')
    get('git','-C',base,'apply','-R','--index',r/'oracle.patch');assert get('git','-C',base,'write-tree')==src['base']['tree']
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    for tag in stages:
        if tag!='base':
            f=r/(tag+'.patch');assert sha(f)==src[tag]['sha256'];get('git','-C',base,'apply','--index',f)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':ref=objs
        assert set(objs)==set(ref)
        delta=sorted(k for k,v in objs.items() if ref[k]!=v)
        assert set(delta)<=set(['RISCVDisassembler.c.o','RISCVDisassemblerExtension.c.o','RISCVInstPrinter.c.o']),(tag,delta)
        if tag=='base':assert not delta
        else:assert 'RISCVDisassembler.c.o' in delta
        if tag=='records':assert 'RISCVDisassemblerExtension.c.o' in delta
        risc={}
        for name in ('RISCVDisassembler.c.o','RISCVDisassemblerExtension.c.o'):
            f=w/name;f.write_bytes(sp.check_output(['ar','p',lib,name]))
            output=get('size','-A',f).splitlines()
            secs={fields[0]:int(fields[1]) for line in output if len(fields:=line.split())==3 and fields[0].startswith('.') and fields[1].isdigit()}
            funcs={a[-1]:int(a[1],16) for line in get('nm','-S','--defined-only',f).splitlines() if len(a:=line.split())==4 and a[2] in ('T','t')}
            risc[name]=dict(sections=secs,functions=funcs,text=sum(n for sec,n in secs.items() if sec.startswith('.text')))
        save('risc-object-'+tag,risc)
        client=w/('mode-'+tag)
        run('clang','-std=c11','-O2','-I',base/'include',r/'mode-only.c',lib,'-lm','-o',client)
        outcome=sp.run([client],capture_output=True,text=True)
        if tag=='base':assert outcome.returncode==1 and 'CORE-V mode 0' in outcome.stderr
        else:assert outcome.returncode==0,(tag,outcome.stderr)
        immediate=w/('immediates-'+tag)
        run('clang','-std=c11','-O2','-I',base/'include',r/'reserved-control.c',lib,'-lm','-o',immediate)
        bad=sp.run([immediate],capture_output=True,text=True)
        if tag=='base':assert bad.returncode==1 and '404372fb, immediate 8' in bad.stderr
        else:assert bad.returncode==0,(tag,bad.stderr)
        save('reserved-'+tag,dict(status=bad.returncode,first_difference=bad.stderr.strip()))
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        if tag=='base':assert img['att']==control['att'] and img['api']==control['api']
        exe=w/('options-'+tag);run('clang++',w/'riscv-options.o',lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        with (w/('att-'+tag)).open('rb') as st:
            ef=ELFFile(st);section=ef.get_section_by_name('.cs_riscv_corev_text')
            assert (section is not None)==(tag=='records')
            if section is not None:assert section['sh_size']>0
            sym=ef.get_section_by_name('.symtab')
            info={n:[s['st_value'] for s in sym.get_symbol_by_name(n) or [] if s['st_info']['type']=='STT_FUNC'] for n in ('X86_disasmIterText','X86_disasmIter32','cs_decode_full_insn','X86_ATT_printInst')}
            assert all(len(row)==1 for row in info.values())
            save('vendor-section-'+tag,dict(bytes=section['sh_size'] if section is not None else 0,addresses=info))

        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    from embench_cost import measure
    measure(r,w,save,isa)
    save('complete',dict(complete=True,source=src,images=images))
