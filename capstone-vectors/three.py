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
        required={'cs.c.o','X86DisassemblerDecoder.c.o','X86Sse64Output.c.o'}
        if tag=='records':required.add('X86Vex32Output.c.o')
        if tag!='base':assert set(delta)==required,delta
        img=images[tag]=dict(archive=sha(lib),tree=src[tag]['tree'],changed=delta)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        if tag=='base':assert img==json.loads((r/'measured-base.json').read_bytes())
        bindings={}
        for name in ('api','score','att'):
            with (w/(name+'-'+tag)).open('rb') as fd:
                elf=ELFFile(fd);sym=elf.get_section_by_name('.symtab')
                def address(n):
                    rows=[v['st_value'] for v in sym.get_symbol_by_name(n) or [] if v['st_info']['type']=='STT_FUNC']
                    assert len(rows)<=1,(name,n,rows)
                    return rows[0] if rows else None
                generic=address('cs_decode_full_insn');optional=address('X86_decodeLinkedRecord');private=address('X86_disasmIterText')
                assert generic and bool(private)==(name!='api'),(name,tag,generic,private)
                if tag=='base':assert optional is None
                else:assert optional and (optional==generic)==(name=='api'),(name,tag,optional,generic)
                sections={s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()] for s in elf.iter_sections() if s['sh_flags']&4 and s['sh_type']=='SHT_PROGBITS'}
                bindings[name]=dict(generic=generic,optional=optional,reader=private,sections=sections)
        save('linked-'+tag,bindings)
        exe=w/('options-'+tag);run('clang++',w/'riscv-options.o',lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    verified={}
    exe=w/'split-options';run('clang++','-std=c++17','-O2','-I',base/'include',r/'split-options.cpp','-ldl','-o',exe)
    for tag in ('entry','records'):
        row=json.loads(get(exe,w/'base.so',w/(tag+'.so'),'options'));assert row['records']==28375 and row['callback_events']==6 and row['reentrant_details']
        verified[tag]=row
    save('split-validation',verified)
    assert isa=='x86_64';pair=[w/'base.so',w/'records.so']
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'families.cpp','-ldl','-o',w/'families')
    guard={}
    for tag in ('entry','records'):
        for api in (0,1):
            out=list(map(int,get(w/'families',w/'base.so',w/(tag+'.so'),str(api)).split()))
            assert out[0]==10809344+4*2*8*32*256*2 and 0<out[2]<out[1]<out[0],out
            guard[tag+'/'+str(api)]=out
    save('family-guard',guard)
    original_cases=dict(cases)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    refs=json.loads((r/'reference-spans.json').read_bytes())[isa];spans={}
    for key,(mode,data,index,bits) in cases.items():
        if mode:continue
        raw=get(w/'score-records','audit','0','1',data,index,bits);lines=[list(map(int,k.split())) for k in raw.splitlines()];assert all(s[3]==s[4] and s[5]==s[1] for s in lines)
        spans[key]=[hashlib.sha256(raw.encode()).hexdigest(),len(lines),sum(s[4] for s in lines)]
    assert spans==refs;save('spans',spans);save('cpu-model',json.loads(get('lscpu','-J')))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full')
    from static_pe32 import extend
    panels=extend(w,cases,pair,get,json.loads((r/'published-panels.json').read_bytes()));save('pe32-panels',panels)

    assert images==json.loads((r/'images.json').read_bytes())
    from layout import interventions
    interventions(r,w,lib,ice_lib,flags,save,cases)
    save('complete',dict(complete=True,source=src,images=images))
