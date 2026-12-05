from pathlib import Path
import hashlib,io,json,os,platform,shutil,struct,subprocess as sp,sys,tarfile,tempfile,urllib.request,time
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
rd=lambda f:json.loads(f.read_bytes());manifest=rd(r/'source.json');profile=os.environ['SCAN_PROFILE'];host=platform.machine()
sha=lambda b:hashlib.sha256(b).hexdigest()
def run(*a):sp.run(a,check=True)
def get(*a):return sp.check_output(a,text=True).strip()
def save(k,z):(ev/(k+'.json')).write_text(json.dumps(z,indent=2)+'\n')
def ar_identity(path):
    data=bytearray(path.read_bytes());assert data[:8]==b'!<arch>\n'
    pos=8;members=[]
    while pos<len(data):
        head=data[pos:pos+60];assert len(head)==60 and head[58:60]==b'`\n'
        name=bytes(head[:16]).decode().rstrip();size=int(head[48:58].strip());mtime=bytes(head[16:28]).decode().strip()
        body=data[pos+60:pos+60+size];assert len(body)==size
        if name.startswith('#1/'):
            n=int(name[3:]);name=body[:n].rstrip(b'\0').decode();body=body[n:]
        members.append([name,len(body),sha(body),mtime]);data[pos+16:pos+28]=b' '*12;pos+=60+size+(size&1)
    assert pos==len(data) and len(members)>10
    return dict(sha_without_member_times=sha(data),members=members)

def compile_client(b,kind,file,stem,private=False):
    if os.name=='nt':
        exe=b/(stem+'-'+kind+'.exe');runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (b/'CMakeCache.txt').read_text() else '/MD'
        run('cl','/nologo','/std:c11','/O2',*(['/DRELEASE_REFERENCE'] if tag=='entry' else []),*(['/DFIXED_ITER'] if private else []),runtime,'/I'+str(src/'include'),file,b/'capstone.lib','/Fo:'+str(w/'client.obj'),'/Fe:'+str(exe))
    else:
        exe=b/(stem+'-'+kind)
        lib=b/('libcapstone.a' if kind=='static' else 'libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so')
        run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2',*(['-DRELEASE_REFERENCE'] if tag=='entry' else []),*(['-DFIXED_ITER'] if private else []),'-I',src/'include',file,lib,'-lm','-Wl,-rpath,'+str(b),'-o',exe)
    return exe
def measure(b,kind):
    result={}
    for private in ([False,True] if kind=='static' else [False]):
        name='fixed' if private else 'public';exe=compile_client(b,kind,r/'records.c',name,private)
        row=list(map(int,get(exe).split()));assert len(row)==6 and row[0]==(12-row[3])*4*2*2*10*11 and 0<=row[1]<=row[0] and row[4]==12-row[3] and row[5]>0 and (row[1]>0 or profile=='reduced'),(name,row)
        result[name]=row
    return result
assert get('git','-C',src,'rev-parse','HEAD')==manifest['checkout']
assert get('git','-C',r.parent,'hash-object',r/'records.c')==manifest['oracle']['driver']
frozen=rd(r/'reference-records.json')[host+'/'+profile]
w=Path(tempfile.mkdtemp());results={}
try:
    cache=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
    cache+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'])[profile]
    linux=sys.platform.startswith('linux')
    for tag,node in manifest['stages'].items():
        patch=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
        assert sha(patch)==node['sha256'] and get('git','-C',src,'write-tree')==node['from_tree']
        if patch:
            sp.run(['git','-C',src,'apply','--index','-'],input=patch,check=True)
        assert get('git','-C',src,'write-tree')==node['tree']
        rows={}
        shapes=(('solo-static','solo-shared','mixed-static','mixed-shared') if linux else ('solo-static','solo-shared','mixed-static'))
        if linux and profile=='clang':shapes+=('mixed-static-debug','mixed-static-relwithdebinfo')
        subset=os.environ.get('PORTABLE_SHAPE','')
        if subset:
            assert subset in shapes and os.name=='nt'
            shapes=(subset,)
        for shape in shapes:
            config={'debug':'Debug','relwithdebinfo':'RelWithDebInfo'}.get(shape.split('-')[-1],'Release')
            b=w/shape;kind=shape.split('-')[1];archs=['X86'] if shape.startswith('solo') else ['ARM','AARCH64','MIPS','PPC','X86','RISCV']
            run('cmake','-S',src,'-B',b,'-G','Ninja',*cache,'-DCMAKE_BUILD_TYPE='+config,'-DCAPSTONE_BUILD_STATIC_LIBS='+('ON' if kind=='static' else 'OFF'),'-DCAPSTONE_BUILD_SHARED_LIBS='+('ON' if kind=='shared' else 'OFF'),*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in archs])
            cmds=rd(b/'compile_commands.json')
            def carries(key):return sorted({Path(z['file']).name for z in cmds if key in z['command']})
            flags=carries('CAPSTONE_MIXED_CONSTRUCTED_OPERANDS')
            storage=any(Path(z['file']).name=='MCInstStorage.c' for z in cmds)
            active=any(Path(z['file']).name=='X86MemoryFallback32.c' for z in cmds) and profile not in ('diet','reduced')
            selected=any(Path(v['file']).name=='X86Vex32Output.c' for v in cmds)
            run('cmake','--build',b,'--parallel','4','--target','capstone_'+kind)
            z=measure(b,kind)
            assert z==frozen[shape]['records'],(shape,z,frozen[shape]['records'])
            import shlex
            signatures={}
            for filename in ('PPCInstPrinter.c','PPCMapping.c','X86I386PackedMemory.c','X86MemoryFallback32.c','X86VectorFallback64.c','X86EscapedGpr64.c','X86Sse64Output.c','X86Vex32Output.c','X86ATTInstPrinter.c','X86ATTRegisterOutput.c'):
                found=[c for c in cmds if Path(c['file']).name==filename]
                if not found or os.name=='nt':continue
                assert len(found)==1
                command=shlex.split(found[0]['command'])
                obj=Path(found[0]['directory'])/command[command.index('-o')+1]
                if linux:
                    dest=w/'sections.o'
                    run('objcopy','--strip-debug','--remove-section=.comment',obj,dest)
                    signatures[filename]=sha(dest.read_bytes())
                elif config=='Release':signatures[filename]=sha(obj.read_bytes())
            ppc_commands=[c['command'] for c in cmds if Path(c['file']).name=='PPCMapping.c']
            indexed=False
            if ppc_commands and linux:
                from shlex import split
                obj=next(c for c in cmds if Path(c['file']).name=='PPCMapping.c')
                argv=split(obj['command']);binary=Path(obj['directory'])/argv[argv.index('-o')+1]
                output=argv.index('-o');del argv[output:output+2];argv.remove('-c')
                macros=sp.check_output([*argv,'-dM','-E'],cwd=obj['directory']).decode().splitlines()
                indexed=any(v.split()[:2]==['#define','PPC_INDEXED_ALIAS_NAMES'] for v in macros)
                names={line.split()[-1] for line in get('nm',binary).splitlines() if line.strip()}
                assert ('PPC_setPrintedAliasId' in names)==(indexed and tag!='base'),(tag,shape,indexed)
            applied=carries('-DX86_PUBLIC_MIXED_OUTPUT')
            assert not applied and not carries('-DX86_PUBLIC_FIXED_OUTPUT'),(tag,shape,applied)
            numeric=carries('-DX86_ATT_REGISTER_OUTPUT')
            assert numeric==(['X86ATTInstPrinter.c','X86ATTRegisterOutput.c'] if shape=='mixed-static' and profile=='clang' and linux else []),(shape,tag,numeric)
            scope=linux and profile=='clang' and shape=='mixed-static'
            direct=carries('-DX86_I386_PACKED_MEMORY')+carries('-DX86_I386_PACKED_OUTPUT')
            enabled=scope and host=='x86_64' and tag=='shift'
            assert set(direct)==({'X86MemoryFallback32.c','X86I386PackedMemory.c'} if enabled else set()),(shape,tag,direct)
            table_hash={}
            if enabled:
                for name,cpp,inc in [('legacy-packed-memory','x86_simple_output.cpp','X86GenLegacyPackedMemory.inc')]+([('i386-lane-memory','x86_simple_output.cpp','X86GenI386LaneMemory.inc')] if tag=='shift' else []):
                    gen=w/'row-generator'
                    run('clang++','-O2','-std=c++17','-I',src/'include',src/'suite/synctools'/cpp,b/'libcapstone.a','-lm','-o',gen)
                    data=sp.check_output([gen,'--'+name]);assert data==(src/'arch/X86'/inc).read_bytes();table_hash[name]=sha(data)
            scan=carries('-DX86_I386_PUBLIC_VEX2_SCAN');assert not scan
            mixed=bool(carries('-DCAPSTONE_X86_MIXED_ITERATOR'))
            assert not mixed or (linux and profile=='clang' and shape=='mixed-static'),(tag,shape,mixed,numeric)
            image=sha((b/'libcapstone.a').read_bytes()) if kind=='static' and os.name!='nt' and config=='Release' else None
            native_byte=scope and host=='x86_64'
            states=0
            darwin=ar_identity(b/'libcapstone.a')['sha_without_member_times'] if image and sys.platform=='darwin' else None
            vex={}
            for priv in ([False,True] if kind=='static' else [False]):
                exe=compile_client(b,kind,r/'packed.c','packed-'+str(priv),priv)
                diag=list(map(int,get(exe).split()))
                assert len(diag)==4 and diag[2] in (1,2) and diag[0]==316*diag[2],(shape,diag)
                vex['fixed' if priv else 'public']=diag
            rows[shape]=dict(indexed=indexed,vex=vex,byte=native_byte,states=states,darwin=darwin,archive=image,table_hash=table_hash,scan=scan,direct=direct,mixed=mixed,numeric=numeric,public_record=applied,signatures=signatures,selected=selected,records=z,flags=flags,storage=storage,active=active,printer_modes=True);save("partial-"+tag,rows)
        results[tag]=rows;save('verified-'+tag,rows)
    save('complete',dict(complete=True,host=host,profile=profile,source=manifest,results=results))
finally:
    count=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=count))
