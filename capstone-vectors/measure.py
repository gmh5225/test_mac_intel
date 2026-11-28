from pathlib import Path
import hashlib,json,platform,shutil,struct,subprocess as sp,tempfile
from profiles import put,select,main as compile_profiles
r=Path(__file__).resolve().parent;rd=lambda p:json.loads(p.read_bytes());base_dir=r.parent/'source';e=r.parent/'evidence'
parent=rd(r/'scoped.json')['parent'];q=rd(r/'scoped.json')
import os
if platform.system()=='Darwin':os.environ.update(CC='/usr/bin/clang',CXX='/usr/bin/clang++')
compile_profiles()
if platform.system()!='Darwin' or platform.machine()!='arm64':
    put('complete',dict(complete=True,active=False));put('cleanup',dict(removed=True,bytes=0));raise SystemExit(0)
def once(s,a,b):
    assert s.count(a)==1,a
    return s.replace(a,b)
save=put
def run(*args):
    res=sp.run([str(a) for a in args],capture_output=True,text=True)
    if res.returncode:print(res.stdout[-1800:],res.stderr[-2200:],flush=True);res.check_returncode()
    return res.stdout
def sha(x):return hashlib.sha256(x).hexdigest()
def text_section(f):
    raw=f.read_bytes();magic=struct.unpack_from('>I',raw)[0];data=raw
    if magic in (0xcafebabe,0xcafebabf):
        count=struct.unpack_from('>I',raw,4)[0];large=magic==0xcafebabf;entries=[]
        for i in range(count):
            pos=8+i*(32 if large else 20)
            cpu,sub,off,size=struct.unpack_from('>IIQQ' if large else '>IIII',raw,pos)
            if cpu==0x0100000c:entries.append((sub,off,size))
        assert entries,f
        sub,off,size=entries[0];data=raw[off:off+size]
    magic,cpu,sub,kind,ncmds=struct.unpack_from('<5I',data)
    assert magic==0xfeedfacf and cpu==0x0100000c
    p=32
    for i in range(ncmds):
        cmd,n=struct.unpack_from('<II',data,p);assert n>=8 and p+n<=len(data)
        if cmd==0x19:
            ns=struct.unpack_from('<I',data,p+64)[0]
            for j in range(ns):
                k=p+72+j*80
                sect,seg,addr,sz,pos=struct.unpack_from('<16s16sQQI',data,k)
                if sect.rstrip(b'\0')==b'__text' and seg.rstrip(b'\0')==b'__TEXT':
                    assert sz and sz%4==0 and pos+sz<=len(data)
                    code=data[pos:pos+sz];return code,dict(path=str(f),cpu_subtype=sub,address=addr,bytes=sz,binary_sha256=sha(raw),text_sha256=sha(code))
        p+=n
    raise ValueError(f)
w=Path(tempfile.mkdtemp(dir=r))
try:
    s=base_dir;b=w/'build';select('base')
    run('cmake','-S',s,'-B',b,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_AARCH64_SUPPORT=ON','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF')
    z=(r/'verify.cpp').read_text();(w/'verify.cpp').write_text(z)
    z=z[:z.index('int main(')]
    z=once(z,'static void compare(Machine&a, Machine&b,const uint8_t*code,unsigned n,bool detail)', 'static bool compare(Machine&a, Machine&b,const uint8_t*code,unsigned n,bool detail,uint64_t pc0)')
    z=once(z,'uint64_t pc0=(uint64_t(word)<<32)|~word,ip[2]', 'uint64_t ip[2]')
    z=once(z,' ++verified;',' ++verified;return result[0];')
    z+= (r/'actual.inc').read_text();(w/'real.cpp').write_text(z)
    for f in ('real','verify'):run('clang++','-O2','-std=c++17','-I',s/'include',w/(f+'.cpp'),'-o',w/f)
    f=(r/'resident.cpp').read_bytes()
    (w/'foreign.cpp').write_bytes(f);run('clang++','-O3','-std=c++17','-I',s/'include','-c',w/'foreign.cpp','-o',w/'foreign.o')
    stats={};samples={}
    for f in ['/bin/ls','/bin/cat','/usr/bin/true','/usr/bin/grep','/usr/bin/file','/usr/bin/sed','/usr/bin/sort','/usr/bin/otool']:
        name=Path(f).name;raw,samples[name]=text_section(Path(f));(w/(name+'.text')).write_bytes(raw)
    assert len({x['text_sha256'] for x in samples.values()})==8
    units=['aarch64_postprocess','aarch64_scan']
    for name,rev in [('base',parent),('candidate',q['commit'])]:
        select('base' if name=='base'else'scoped');run('cmake','--build',b,'--target','capstone_static',*units,'--parallel','4')
        tests=run('ctest','--test-dir',b,'--no-tests=error','--output-on-failure','-R','^unit_('+'|'.join(units+['aarch64_register_names_generator'])+')$')
        assert '100% tests passed' in tests
        lib,=b.rglob('libcapstone.a');obj,=b.rglob('AArch64Mapping.c.o')
        dis=run('xcrun','llvm-objdump','--no-show-raw-insn','-d',obj)
        begin=dis.index('<_AArch64_init_cs_detail>:');body=dis[begin:].split('\n\n',1)[0]
        (e/(name+'-initializer.txt')).write_text(body+'\n')
        run('clang','-dynamiclib','-Wl,-force_load,'+str(lib),'-o',w/(name+'.dylib'))
        run('clang++',w/'foreign.o',lib,'-o',w/('bench-'+name))
        stats[name]=dict(rev=rev,tests=tests,archive=sha(lib.read_bytes()),mapping=sha(obj.read_bytes()),initializer_instructions=len(body.splitlines())-1)
    formal=run(w/'verify',w/'base.dylib',w/'candidate.dylib')
    assert '4194304 inputs' in formal,formal
    for name,z in samples.items():
        v=run(w/'real',w/'base.dylib',w/'candidate.dylib',w/(name+'.text'),z['address']).splitlines()
        z['modes']=[list(map(int,l.split()))for l in v]
        assert len(z['modes'])==6 and all(sum(a)==z['bytes']//4 for a in z['modes'])
    save('aarch64-defaults-evidence',dict(complete=True,host=platform.platform(),source=q,profiles=stats,formal=formal,inputs=samples,performance_claim=False))
    print('guarded states',formal.strip(),'instructions',{k:v['initializer_instructions']for k,v in stats.items()},flush=True)
    from timing import measure
    measure(w,samples,save)
    put('complete',dict(complete=True,active=True,source=q))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);select('base');save('cleanup',dict(bytes=n,removed=not w.exists()))

