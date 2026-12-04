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
        for contract in ('prefix-contract','option-contract'):
            exe=w/contract
            run('clang','-std=c11','-O2','-I',base/'include',r/(contract+'.c'),lib,'-lm','-o',exe)
            run(exe)
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        if tag=='base':assert img['archive']==control['archive'] and img['score']==control['score_program']
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    assert isa=='x86_64';pair=[w/'base.so',w/'records.so']
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,pair,get,json.loads((r/'published-panels.json').read_bytes()));save('pe32-panels',panels)

    proof=json.loads((r/'qualified-images.json').read_bytes())[isa]
    assert images==proof
    for tag in stages:
        for stem in ('score','api'):
            exe=w/(stem+'-'+tag)
            assembly=get('objdump','-d','--disassemble=cs_disasm_iter',exe)
            save('iterator-'+stem+'-'+tag,assembly.splitlines())
    row=next(q for q in json.loads((r/'training.json').read_bytes()) if q['arch']=='arm')
    deb=w/'arm-counters.deb';run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',row['url'],'-o',deb)
    assert sha(deb)==row['package_sha256']
    elf=ELFFile(io.BytesIO(deb_binary(deb,'ls')));sec=elf.get_section_by_name('.text')
    f=w/'arm-ls.text';f.write_bytes(sec.data());deb.unlink()
    ref=json.loads((r/'arm-inputs.json').read_bytes())['ls']
    assert sha(f)==ref['text'] and sec['sh_addr']==ref['address']
    public={'arm-ls':('arm',f,sec['sh_addr'])}
    for name in ('putty-32-0.85','jpeg-avx2-i386'):
        _,f,idx,bits=cases[name+'/0'];addr,={int(row.split()[2])-int(row.split()[0]) for row in idx.read_text().splitlines()}
        assert bits=='32';public[name]=('i386',f,addr)
    from costs import collect
    rows=collect(r,w,save,cases,public)
    save('complete',dict(complete=True,source=src,images=images,iced=m['iced_revision'],profile_count=len(rows)))
