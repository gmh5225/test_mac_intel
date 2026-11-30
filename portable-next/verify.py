from pathlib import Path
import hashlib,json,os,shutil,subprocess as sp,sys,tempfile
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
q=json.loads((r/'source.json').read_bytes());profile=os.environ['SCAN_PROFILE']
def git(*args):return sp.check_output(['git','-C',src,*args],text=True).strip()
def run(*args):sp.run(args,check=True)
def save(name,v):(ev/(name+'.json')).write_text(json.dumps(v,indent=2)+'\n')
assert git('rev-parse','HEAD')==q['checkout']
w=Path(tempfile.mkdtemp());b=w/'build';rows={}
try:
    flags=['-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_PPC_SUPPORT=ON','-DCAPSTONE_ARM_SUPPORT=ON','-DCAPSTONE_AARCH64_SUPPORT=ON','-DCAPSTONE_RISCV_SUPPORT=ON','-DCAPSTONE_MIPS_SUPPORT=ON','-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON']
    flags+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'])[profile]
    run('cmake','-G','Ninja','-S',src,'-B',b,*flags)
    for tag,stage in q['stages'].items():
        git('restore','--source=HEAD','--staged','--worktree','--','.')
        f=r/(tag+'.patch');raw=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+f.name]);assert hashlib.sha256(raw).hexdigest()==stage['sha256'];f=w/f.name;f.write_bytes(raw)
        if raw:git('apply','--index',f)
        assert git('write-tree')==stage['tree']
        run('cmake','-S',src,'-B',b,*flags)
        run(sys.executable,'-B',src/'suite/synctools/x86_mapping_counts.py','--check')
        requested={'detail_views','register_descriptors','mips_scan','mips_reglist_offset','arm_post_index','arm_reg_access','arm_writeback_postprocess','aarch64_postprocess','aarch64_scan','text_option','x86_reg_access','x86_buffer_bounds','x86_vex_ifma','riscv_op_count_iter','riscv_reg_access','riscv_mapping_index','riscv_instruction_groups','riscv_scan_options','riscv_writeback_postprocess','riscv_sysreg','riscv_insn_name_segv'}
        run(sys.executable,'-B',src/'suite/synctools/x86_operand_specializations.py','--check')
        requested.update(('x86_is4_register','x86_evex_vpcmp_id'))
        registry=json.loads(sp.check_output(['ctest','--test-dir',b,'--show-only=json-v1']))
        units=sorted(requested & {x['name'][5:] for x in registry['tests'] if x['name'].startswith('unit_')})
        assert set(units)>={'detail_views','riscv_reg_access','riscv_scan_options','aarch64_scan','arm_writeback_postprocess','mips_scan','register_descriptors','text_option'},(profile,units)
        assert ('x86_is4_register' in units)==(tag=='fixed' and profile!='reduced'),(tag,profile,units)
        run('cmake','--build',b,'--target','capstone_static','capstone_shared',*units,'--parallel','4')
        res=sp.run(['ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(units)+')$'],capture_output=True,text=True);(ev/(tag+'-ctest.txt')).write_text(res.stdout+res.stderr);print(res.stdout,res.stderr,flush=True);res.check_returncode()
        links=[]
        if tag!='base':
            f=src/'tests/unit/detail_views.c'
            for typ in ('static','shared'):
                if os.name=='nt':
                    exe=(b if typ=='shared' else w)/('detail-views-'+tag+'-'+typ+'.exe')
                    runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (b/'CMakeCache.txt').read_text() else '/MD'
                    lib=b/('capstone_static.lib' if typ=='static' else 'capstone.lib')
                    run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(src/'include'),f,lib,'/Fo:'+str(w/'test.obj'),'/Fe:'+str(exe))
                else:
                    lib=b/('libcapstone.a' if typ=='static' else ('libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so'))
                    exe=w/('detail-views-'+typ);run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2','-I',src/'include',f,lib,'-Wl,-rpath,'+str(b),'-o',exe)
                run(exe);links.append(typ)
        rows[tag]=dict(tree=git('write-tree'),units=units,links=links)
    save('complete',dict(complete=True,source=q,profile=profile,rows=rows))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))

