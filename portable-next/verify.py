from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,sys,tempfile
p=Path(__file__).resolve().parent;src=p.parent/'source';ev=p.parent/'evidence';ev.mkdir(exist_ok=True);profile=os.environ['SCAN_PROFILE'];manifest=json.loads((p/'source.json').read_bytes())
def get(*a):return sp.check_output(a,text=True).strip()
def run(*a):sp.run(a,check=True)
def save(f,v):(ev/(f+'.json')).write_text(json.dumps(v,indent=2)+'\n')
assert get('git','-C',src,'rev-parse','HEAD')==manifest['checkout']
work=Path(tempfile.mkdtemp());results={}
cache=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_RISCV_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
cache+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'])[profile]
try:
    for tag,stage in manifest['stages'].items():
        patch=sp.check_output(['git','-C',p.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
        assert hashlib.sha256(patch).hexdigest()==stage['sha256'] and get('git','-C',src,'write-tree')==stage['from_tree']
        sp.run(['git','-C',src,'apply','--index','-'],input=patch,check=True);assert get('git','-C',src,'write-tree')==stage['tree']
        for tool in ['suite/synctools/aarch64_postprocess.py','suite/synctools/operand_writeback.py']:run(sys.executable,'-B',src/tool,'--check')
        for tool in ['tests/unit/test_aarch64_postprocess.py','tests/unit/test_operand_writeback.py']:run(sys.executable,'-B',src/tool)
        rows={}
        for style in ('mixed','both','static'):
            b=work/style;opts=cache+['-DCAPSTONE_BUILD_SHARED_LIBS='+('OFF' if style=='static' else 'ON')]
            if style=='mixed':opts+=['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in ('X86','PPC','MIPS','AARCH64','ARM')]
            run('cmake','-G','Ninja','-S',src,'-B',b,*opts)
            sources=json.loads((b/'compile_commands.json').read_bytes())
            command=next(c['command'] for c in sources if Path(c['file']).name=='RISCVDisassembler.c')
            active='RISCV_PACKED_WRITEBACK' in command
            assert active==(tag=='records' and style=='static' and profile=='clang' and sys.platform.startswith('linux') and platform.machine()=='aarch64')
            unit=['riscv_writeback_postprocess','riscv_scan_options','riscv_reg_access','riscv_op_count_iter']
            run('cmake','--build',b,'--parallel','4','--target','capstone_static',*(['capstone_shared'] if style!='static' else []),*unit)
            out=get('ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(unit)+')$')
            assert '100% tests passed' in out and 'out of 4' in out
            links=[]
            for kind in ('static',) if style=='static' else ('static','shared'):
                test=src/'tests/unit/riscv_scan_options.c'
                if os.name=='nt':
                    exe=(b if kind=='shared' else work)/('public-'+kind+'-'+style+'.exe')
                    rt='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (b/'CMakeCache.txt').read_text() else '/MD'
                    lib=b/('capstone_static.lib' if kind=='static' and style!='static' else 'capstone.lib')
                    defs=['/DCAPSTONE_DIET'] if profile=='diet' else []
                    assert ('CAPSTONE_DIET' in command)==bool(defs)
                    run('cl','/nologo','/std:c11','/O2',rt,*defs,'/I'+str(src/'include'),test,lib,'/Fo:'+str(work/'test.obj'),'/Fe:'+str(exe))
                else:
                    exe=work/('public-'+style+'-'+kind)
                    lib=b/('libcapstone.a' if kind=='static' else 'libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so')
                    run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2','-I',src/'include',test,lib,'-lm','-Wl,-rpath,'+str(b),'-o',exe)
                run(exe);links.append(kind)
            rows[style]=dict(active=active,ctest=4,links=links)
        results[tag]=rows;save('verified-'+tag,rows)
    save('complete',dict(complete=True,profile=profile,host=platform.machine(),stages=results,source=manifest))
finally:
    size=sum(f.stat().st_size for f in work.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(work);save('cleanup',dict(removed=not work.exists(),bytes=size))
