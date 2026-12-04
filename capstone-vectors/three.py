from pathlib import Path
from public_clients import link
from extensions import measure
from elftools.elf.elffile import ELFFile
import hashlib,json,platform,shutil,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    s=json.loads((r/'source.json').read_bytes());images={}
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for tag in ('base','entry','records'):
        if tag!='base':
            patch=r/(tag+'.patch');assert sha(patch)==s[tag]['sha256']
            run('git','-C',base,'apply','--index',patch);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==s[tag]['tree']
        objs={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in get('ar','t',lib).splitlines()}
        if tag=='base':old=objs
        assert objs.keys()==old.keys();changed=[n for n in objs if objs[n]!=old[n]];assert set(changed)<={'X86Vex32Output.c.o'}
        img=images[tag]=dict(archive=sha(lib),tree=s[tag]['tree'],changed=changed)
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+tag);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copyfile(exe,w/(exe.name+'-copy'));img[stem]=sha(exe)
        link(r,w,base,lib,flags,tag,save);img['api']=sha(w/('api-'+tag))
        if tag!='base':assert img['api']==images['base']['api'],(tag,img)
        with (w/('score-'+tag)).open('rb') as f:
            elf=ELFFile(f);img['layout']={t.name:[t['sh_addr'],t['sh_size']] for t in elf.iter_sections() if t['sh_flags']&2}
            img['symbols']={s.name:[s['st_value'],s['st_size']] for s in elf.get_section_by_name('.symtab').iter_symbols() if s.name in ('X86_disasmIter32','tryOutput32','cs_disasm_iter','X86_disasmIterText')}
        exe=w/'spelling-domain'
        run('clang','-O2','-std=gnu11','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base/'include','-I',base/'tests/unit',r/'spellings.c',lib,'-lm','-o',exe)
        n=int(get(exe));assert n>1000000;save('domain-'+tag,dict(comparisons=n))
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
    measure(r,w,base,save,platform.machine())
    save('complete',dict(complete=True,source=s,images=images,isa=platform.machine()))

