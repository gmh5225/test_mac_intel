from pathlib import Path
from public_clients import link
from public_samples import check_public
import hashlib,json,platform,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    spec=rd(r/'source.json');images={};previous={};known=rd(r/'known-images.json')
    for tag,node in spec.items():
        assert get('git','-C',base,'write-tree')==node['from_tree']
        if node['sha256']!=sha(b''):
            patch=r/(tag+'.patch');assert sha(patch.read_bytes())==node['sha256'];run('git','-C',base,'apply','--index',patch)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==node['tree']
        o={n:sha(sp.check_output(['ar','p',lib,n])) for n in get('ar','t',lib).splitlines()}
        delta=sorted(n for n in set(previous)|set(o) if o.get(n)!=previous.get(n));previous=o
        if tag in ('entry','records'):assert delta==['MipsMapping.c.o'],delta
        import shlex
        unit,=[s for s in rd(build/'compile_commands.json') if Path(s['file']).name=='ARMMapping.c']
        cc=shlex.split(unit['command']);run(*cc[:cc.index('-o')],'-I',base,r/'arm-defaults.c',lib,'-lm','-o',w/'arm-defaults')
        assert ('-DCAPSTONE_ARM_COPY_OPERAND_DEFAULTS' in cc)==(tag!='base')
        checks=list(map(int,get(w/'arm-defaults').split()));assert checks[0]==8448
        save('arm-defaults-'+tag,checks)
        link(r,w,base,lib,flags,tag,save)
        images[tag]=dict(archive=sha(lib.read_bytes()),api=sha((w/('api-'+tag)).read_bytes()),objects_changed=delta)
        if tag in known and platform.machine()=='x86_64':assert all(images[tag][k]==v for k,v in known[tag].items()),(tag,images[tag],known[tag])
        run('clang','-shared','-fPIC','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
        if tag!='base':
            run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_HAS_RISCV','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',base/'tests/unit/detail_option.c',lib,'-lm','-o',w/'cache-views')
            run(w/'cache-views')
        if tag in ('entry','records'):
            record={}
            for f in ('guard','callback'):
                exe=w/('mips-'+f)
                run('clang++','-std=c++17','-O2','-I',base/'include',r/('mips-'+f+'.cpp'),'-ldl','-o',exe)
                record[f]=get(exe,w/'packed.so',w/(tag+'.so'))
            op,checks,passed=map(int,record['guard'].split());assert checks==op*256*8*7*8 and passed>0
            assert int(record['callback'].split()[0])>0
            save('mips-'+tag,record)
        if tag=='records':
            import runpy
            src=base/'arch/RISCV';generate=runpy.run_path(str(base/'suite/synctools/alias_pattern_rows.py'))['expanded_riscv_aliases']
            assert generate(src)==(src/'RISCVGenExpandedAlias.inc').read_text()
    check_public(r,w,base,cases,save,platform.machine())
    save('complete',dict(complete=True,source=spec,images=images))

