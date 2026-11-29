from pathlib import Path
import hashlib,json,os,platform,re,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;src=r.parent/'source';e=r.parent/'evidence';e.mkdir(exist_ok=True);read=lambda f:json.loads(f.read_bytes());q=read(r/'source.json');profile=os.environ['SCAN_PROFILE'];w=Path(tempfile.mkdtemp());win=os.name=='nt'
def put(k,v):(e/(k+'.json')).write_text(json.dumps(v,indent=1)+'\n')
def get(*argv):return sp.check_output(argv,text=True).strip()
def run(*argv):sp.run(argv,check=True)
def git(*argv):return get('git','-C',src,*argv)
def sha(b):return hashlib.sha256(b).hexdigest()
try:
    assert git('rev-parse','HEAD')==q['base']
    kind={'reduced':'debug','noatt':'mixed'}.get(profile,profile)
    release=kind!='debug';diet=kind=='diet';mixed=kind=='mixed'
    settings=['-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_ARM_SUPPORT=ON','-DCMAKE_BUILD_TYPE='+('Release' if release else 'Debug'),'-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
    if mixed:settings+=['-DCAPSTONE_'+isa+'_SUPPORT=ON' for isa in ('X86','PPC','MIPS','AARCH64','RISCV')]
    if diet:settings.append('-DCAPSTONE_BUILD_DIET=ON')
    if profile in ('gcc','clang'):settings+=['-DCMAKE_C_COMPILER='+profile,'-DCMAKE_CXX_COMPILER='+('g++'if profile=='gcc'else'clang++')]
    if os.sys.platform=='linux' and profile=='clang':links=('both','static','shared')
    else:links=('both',)
    rows={};units=['api']+([]if diet else['sstream','arm_reg_access','arm_post_index','arm_private_stream'])
    release_arm=os.sys.platform=='linux' and platform.machine().lower()in('arm64','aarch64') and profile=='clang' and re.search(r'clang version 18\.',get('clang','--version'))
    for tag in ('base','broad','scoped'):
        git('restore','--source=HEAD','--staged','--worktree','--','.')
        if tag!='base':
            row=q[tag];raw=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch']);assert sha(raw)==row['sha256'];p=w/'change.patch';p.write_bytes(raw);git('apply','--index',str(p));assert git('write-tree')==row['tree']
        rows[tag]={}
        for link in links:
            b=w/link
            static=link!='shared';shared=link!='static'
            run('cmake','-G','Ninja','-S',src,'-B',b,*settings,'-DCAPSTONE_BUILD_STATIC_LIBS='+('ON' if static else'OFF'),'-DCAPSTONE_BUILD_SHARED_LIBS='+('ON' if shared else'OFF'))
            targets=(['capstone_static'] if static else[])+(['capstone_shared'] if shared else[])
            run('cmake','--build',b,'--parallel','4','--target',*targets,*units)
            cmds=read(b/'compile_commands.json');flag='CAPSTONE_ARM_CONDITION_WIDTH';active=[Path(v['file']).name for v in cmds if flag in v['command']]
            assert len(active)==(1 if tag=='scoped' and release_arm else 0) and set(active)<={'ARMInstPrinter.c'},(tag,active)
            log=sp.run(['ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(units)+')$'],text=True,capture_output=True)
            (e/(tag+'-'+link+'-ctest.txt')).write_text(log.stdout+log.stderr)
            if log.returncode:print(log.stdout+log.stderr,flush=True);log.check_returncode()
            stats={}
            for style in (['static'] if static else[])+(['shared'] if shared else[]):
                exe=b/(tag+'-'+link+'-'+style+('.exe' if win else''))
                if win:
                    runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON'in(b/'CMakeCache.txt').read_text() else'/MD'
                    if not release:runtime+='d'
                    library=b/('capstone_static.lib' if style=='static'else'capstone.lib')
                    run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(src/'include'),r/'conditions-public.c',library,'/Fo:'+str(w/'probe.obj'),'/Fe:'+str(exe))
                else:
                    library=b/('libcapstone.a'if style=='static'else('libcapstone.dylib'if os.sys.platform=='darwin'else'libcapstone.so'))
                    run('cc','-O2','-std=c99','-I',src/'include',r/'conditions-public.c',library,'-Wl,-rpath,'+str(b),'-o',exe)
                stats[style]=list(map(int,get(exe).split()));assert stats[style][0]==524288 and stats[style][1]>200000
            record=dict(stats=stats,active=active)
            if os.sys.platform=='linux' and release:
                record['objects']={str(f.relative_to(b)):sha(f.read_bytes())for f in b.rglob('*.c.o')if 'CMakeFiles/capstone.dir/'in f.as_posix()}
                assert any(k.endswith('/ARMInstPrinter.c.o')for k in record['objects'])
            rows[tag][link]=record;put('rows',rows)
    for link in links:
        a,b,c=[rows[t][link]for t in ('base','broad','scoped')];assert a['stats']==b['stats']==c['stats']
        if 'objects'in a:assert c['objects']==(b['objects'] if release_arm else a['objects'])
    put('complete',dict(complete=True,source=q,profile=profile,kind=kind,links=links,units=units,rows=rows,host=platform.platform(),isa=platform.machine()))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(w);put('cleanup',dict(bytes=n,removed=not w.exists()))

