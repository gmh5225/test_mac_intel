from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;src=r.parent/'source';out=r.parent/'evidence';out.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes());spec=rd(r/'source.json')
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def save(key,val):(out/(key+'.json')).write_text(json.dumps(val,indent=2)+'\n')
def run(*a):sp.run(a,check=True)
def get(*a):return sp.check_output(a,text=True).strip()
w=Path(tempfile.mkdtemp());b=w/'build';checks={}
try:
    assert get('git','-C',src,'rev-parse','HEAD')==spec['checkout']
    run('clang++','-std=c++17','-O2','-I',src/'include',r/'probe.cpp','-ldl','-o',w/'probe')
    for tag,node in spec['stages'].items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',src,'write-tree')==node['from_tree']
        run('git','-C',src,'apply','--index',patch);assert get('git','-C',src,'write-tree')==node['tree']
        if tag=='checked':
            run('cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCMAKE_POSITION_INDEPENDENT_CODE=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',*['-DCAPSTONE_'+n+'_SUPPORT=ON' for n in ('ARM','AARCH64','MIPS','PPC','RISCV','X86')])
        run('cmake','--build',b,'--parallel','4','--target','capstone_static')
        flags=rd(b/'compile_commands.json')
        conf={flag:sorted(Path(v['file']).name for v in flags if '-D'+flag in v['command']) for flag in ('X86_LIVE_PRINTER_DETAIL','X86_BACKED_PRINTER_DETAIL')}
        expected=(platform.machine()=='x86_64')
        assert bool(conf['X86_LIVE_PRINTER_DETAIL'])==(tag=='view' and expected) and bool(conf['X86_BACKED_PRINTER_DETAIL'])==(tag=='backed' and expected),conf
        lib=b/'libcapstone.a';so=w/'libtest.so';run('clang','-shared','-Wl,-Bsymbolic','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
        item=checks[tag]={};item['flags']=conf
        for replace in ('0','1'):
            row=sp.run([w/'probe',so,replace],text=True,capture_output=True)
            item[replace]=dict(exit=row.returncode,output=row.stdout.strip(),diagnostic=row.stderr.strip()[-500:])
        for stem in ('detail_option','x86_encoding_accuracy','text_option'):
            unit=w/'unit';run('clang','-std=c11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',src,'-I',src/'include',src/'tests/unit'/(stem+'.c'),lib,'-lm','-o',unit);run(unit)
        save('comparisons',checks)
        if tag in ('checked','visible'):
            assert all(item[k]['exit']==0 and item[k]['output'].startswith('72 ') for k in ('0','1')),(tag,item)
            if tag=='visible':assert [item[k] for k in ('0','1')]==[checks['checked'][k] for k in ('0','1')],(tag,item)
    save('complete',dict(complete=True,source=spec,comparisons=checks,isa=platform.machine()))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))

