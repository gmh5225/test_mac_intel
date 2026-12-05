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
        if patch.stat().st_size:run('git','-C',src,'apply','--index',patch)
        assert get('git','-C',src,'write-tree')==node['tree']
        if tag=='base':
            run('cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON','-DCMAKE_POSITION_INDEPENDENT_CODE=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',*['-DCAPSTONE_'+n+'_SUPPORT=ON' for n in ('ARM','AARCH64','MIPS','PPC','RISCV','X86')])
        run('cmake','--build',b,'--parallel','4','--target','capstone_static')
        flags=rd(b/'compile_commands.json')
        applied=sorted(Path(v['file']).name for v in flags if '-DX86_PUBLIC_MIXED_OUTPUT' in v['command'])
        assert applied==(['X86DisassemblerDecoder.c','X86PublicOutput.c'] if platform.machine()=='x86_64' and tag=='operands' else [])
        lib=b/'libcapstone.a';so=w/(tag+'.so');run('clang','-shared','-Wl,-Bsymbolic','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
        item=checks[tag]={};item['flags']=applied
        if tag=='base':run('clang++','-std=c++17','-O2','-I',src/'include',r/'callback.cpp','-ldl','-o',w/'transcripts')
        else:item['transcripts']=json.loads(get(w/'transcripts',w/'base.so',so))
        for replace in (() if tag=='base' else ('0','1')):
            row=sp.run([w/'probe',so,replace],text=True,capture_output=True)
            item[replace]=dict(exit=row.returncode,output=row.stdout.strip(),diagnostic=row.stderr.strip()[-500:])
        for stem in ('detail_option','x86_encoding_accuracy','text_option'):
            unit=w/'unit';run('clang','-std=c11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',src,'-I',src/'include',src/'tests/unit'/(stem+'.c'),lib,'-lm','-o',unit);run(unit)
        save('comparisons',checks)
        if tag!='base':
            assert [item[k]['output'] for k in ('0','1')]==['72 16912957999018613280','72 17942047521018991392'] and all(item[k]['exit']==0 for k in ('0','1'))
            assert item['transcripts']['callbacks']>0 and item['transcripts']['accepted']>0
    save('complete',dict(complete=True,source=spec,comparisons=checks,isa=platform.machine()))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))

