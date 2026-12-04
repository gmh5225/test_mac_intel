from pathlib import Path
import hashlib,io,json,os,platform,shutil,struct,subprocess as sp,sys,tarfile,tempfile,urllib.request,time
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
rd=lambda f:json.loads(f.read_bytes());manifest=rd(r/'source.json');profile=os.environ['SCAN_PROFILE'];host=platform.machine()
sha=lambda b:hashlib.sha256(b).hexdigest()
def run(*a):sp.run(a,check=True)
def get(*a):return sp.check_output(a,text=True).strip()
def save(k,z):(ev/(k+'.json')).write_text(json.dumps(z,indent=2)+'\n')
def sample():
    f=manifest['input'];payload=None
    for attempt in range(4):
        try:
            with urllib.request.urlopen(f['url'],timeout=75) as response:payload=response.read()
            assert sha(payload)==f['package'];break
        except OSError:
            if attempt==3:raise
            time.sleep(2**attempt)
    assert payload[:8]==b'!<arch>\n';i=8
    while i<len(payload):
        header=payload[i:i+60];assert header[58:60]==b'\x60\n';length=int(header[48:58]);start=i+60
        if header[:16].rstrip().rstrip(b'/').startswith(b'data.tar.'):
            with tarfile.open(fileobj=io.BytesIO(payload[start:start+length]),mode='r:*') as tf:
                file=next(m for m in tf.getmembers() if m.name.lstrip('./') in ('usr/bin/cat','bin/cat'))
                raw=tf.extractfile(file).read()
            break
        i=start+length+length%2
    else:raise ValueError('missing Debian data member')
    assert sha(raw)==f['binary'] and raw[:7]==b'\x7fELF\x02\x01\x01'
    off=struct.unpack_from('<Q',raw,40)[0];ent,num,idx=struct.unpack_from('<HHH',raw,58)
    sec=[struct.unpack_from('<IIQQQQIIQQ',raw,off+n*ent) for n in range(num)]
    names=raw[sec[idx][4]:sec[idx][4]+sec[idx][5]]
    t,=[x for x in sec if names[x[0]:].split(b'\0',1)[0]==b'.text']
    result=raw[t[4]:t[4]+t[5]];assert len(result)==f['bytes'] and sha(result)==f['text'] and t[3]==f['address']
    return result
def compile_client(b,kind,file,stem):
    if os.name=='nt':
        exe=b/(stem+'-'+kind+'.exe');runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (b/'CMakeCache.txt').read_text() else '/MD'
        run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(src/'include'),file,b/'capstone.lib','/Fo:'+str(w/'client.obj'),'/Fe:'+str(exe))
    else:
        exe=b/(stem+'-'+kind)
        lib=b/('libcapstone.a' if kind=='static' else 'libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so')
        run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2',*(['-DTRACE_RESERVED_ASSERTIONS'] if b.name.endswith('-debug') else []),'-I',src/'include',file,lib,'-lm','-Wl,-rpath,'+str(b),'-o',exe)
    return exe
def measure(b,kind):
    exe=compile_client(b,kind,r/'riscv-records.c','offset')
    job=sp.run([exe,w/'cat.text'],capture_output=True,text=True)
    assert not job.returncode,(job.returncode,job.stderr[-1800:])
    z=list(map(int,job.stdout.split()));assert len(z)==5 and z[0]>z[3] and z[1]>z[2]>0 and z[3]==82240
    outcomes=job.stderr.splitlines()
    if b.name.endswith('-debug'):
        assert outcomes and all(line.startswith('reserved ') and len(line.split())==6 for line in outcomes),outcomes[:4]
        probes[tag]=outcomes
        save('assertions-'+tag,outcomes)
    else:assert not outcomes,outcomes[:2]
    return z

assert get('git','-C',src,'rev-parse','HEAD')==manifest['checkout']
w=Path(tempfile.mkdtemp());results={};probes={}
try:
    (w/'cat.text').write_bytes(sample())
    cache=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
    cache+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'])[profile]
    linux=sys.platform.startswith('linux')
    for tag,node in manifest['stages'].items():
        patch=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
        assert sha(patch)==node['sha256'] and get('git','-C',src,'write-tree')==node['from_tree']
        sp.run(['git','-C',src,'apply','--index','-'],input=patch,check=True)
        assert get('git','-C',src,'write-tree')==node['tree']
        rows={}
        shapes=(('solo-static','solo-shared','mixed-static','mixed-shared') if linux else ('solo-static','solo-shared','mixed-static'))
        if linux and profile=='clang':shapes+=('mixed-static-debug','mixed-static-relwithdebinfo')
        for shape in shapes:
            config={'debug':'Debug','relwithdebinfo':'RelWithDebInfo'}.get(shape.split('-')[-1],'Release')
            b=w/shape;kind=shape.split('-')[1];archs=['RISCV'] if shape.startswith('solo') else ['ARM','AARCH64','MIPS','PPC','X86','RISCV']
            run('cmake','-S',src,'-B',b,'-G','Ninja',*cache,'-DCMAKE_BUILD_TYPE='+config,'-DCAPSTONE_BUILD_STATIC_LIBS='+('ON' if kind=='static' else 'OFF'),'-DCAPSTONE_BUILD_SHARED_LIBS='+('ON' if kind=='shared' else 'OFF'),*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in archs])
            cmds=rd(b/'compile_commands.json')
            def carries(key):return sorted({Path(z['file']).name for z in cmds if key in z['command']})
            flags=carries('CAPSTONE_MIXED_CONSTRUCTED_OPERANDS')
            storage=any(Path(z['file']).name=='MCInstStorage.c' for z in cmds)
            active=shape=='mixed-static' and linux and host=='x86_64' and profile=='clang'
            if tag=='candidate':
                assert (flags,storage)==(results['base'][shape]['flags'],results['base'][shape]['storage'])
            run('cmake','--build',b,'--parallel','4','--target','capstone_'+kind)
            z=measure(b,kind)
            if tag=='candidate':assert z==results['base'][shape]['records'],(shape,z,results['base'][shape]['records'])
            rows[shape]=dict(records=z,flags=flags,storage=storage,active=active,printer_modes=True);save("partial-"+tag,rows)
        results[tag]=rows;save('verified-'+tag,rows)
    assert probes['base']==probes['candidate'] and probes['base']
    save('complete',dict(complete=True,host=host,profile=profile,source=manifest,results=results,debug_assertions=probes['base']))
finally:
    count=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=count))
