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
    import zlib
    fixtures=json.loads((r/'fixtures.json').read_bytes());compressed=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/x86-text.zlib'])
    assert hashlib.sha256(compressed).hexdigest()==fixtures['packed_sha256']
    input=w/'x86-samples';input.write_bytes(zlib.decompress(compressed));assert hashlib.sha256(input.read_bytes()).hexdigest()==fixtures['sha256']
    flags=['-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_PPC_SUPPORT=ON','-DCAPSTONE_ARM_SUPPORT=ON','-DCAPSTONE_AARCH64_SUPPORT=ON','-DCAPSTONE_RISCV_SUPPORT=ON','-DCAPSTONE_MIPS_SUPPORT=ON','-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON']
    flags+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'])[profile]
    run('cmake','-G','Ninja','-S',src,'-B',b,*flags)
    original_hash=None
    for tag,stage in q['stages'].items():
        git('restore','--source=HEAD','--staged','--worktree','--','.')
        f=r/(tag+'.patch');raw=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+f.name]);assert hashlib.sha256(raw).hexdigest()==stage['sha256'];f=w/f.name;f.write_bytes(raw)
        if raw:git('apply','--index',f)
        assert git('write-tree')==stage['tree']
        run('cmake','-S',src,'-B',b,*flags)
        run(sys.executable,'-B',src/'suite/synctools/alias_mnemonic_trie.py','--check')
        run(sys.executable,'-B',src/'suite/synctools/x86_mapping_counts.py','--check')
        run(sys.executable,'-B',src/'suite/synctools/fixed_len_decoder.py','--check')
        run(sys.executable,'-B',src/'tests/unit/test_fixed_len_decoder.py','ARMFeaturePredicates')
        run(sys.executable,'-B',src/'suite/synctools/x86_operand_specializations.py','--check')
        run(sys.executable,'-B',src/'suite/synctools/x86_register_name_sizes.py','--check')
        run(sys.executable,'-B',src/'tests/unit/test_x86_register_name_sizes.py')
        requested={'arm_private_stream','x86_att_narrow_immediate','x86_printer_prechecked','sstream','x86_vex_legacy_prefix','x86_evex_vpcmp_id','x86_gfni_broadcast_detail','feature_mode','detail_views','register_descriptors','mips_scan','mips_reglist_offset','arm_post_index','arm_reg_access','arm_writeback_postprocess','aarch64_postprocess','aarch64_scan','text_option','x86_reg_access','x86_buffer_bounds','x86_vex_ifma','x86_simple_output','x86_mapping_counts','riscv_op_count_iter','riscv_reg_access','riscv_mapping_index','riscv_instruction_groups','riscv_scan_options','riscv_writeback_postprocess','riscv_sysreg','riscv_insn_name_segv'}
        registry=json.loads(sp.check_output(['ctest','--test-dir',b,'--show-only=json-v1']))
        units=sorted(requested & {x['name'][5:] for x in registry['tests'] if x['name'].startswith('unit_')})
        assert set(units)>={'detail_views','riscv_reg_access','riscv_scan_options','aarch64_scan','arm_writeback_postprocess','mips_scan','register_descriptors','text_option'},(profile,units)
        run('cmake','--build',b,'--target','capstone_static','capstone_shared',*units,'--parallel','4')
        res=sp.run(['ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(units)+')$'],capture_output=True,text=True);(ev/(tag+'-ctest.txt')).write_text(res.stdout+res.stderr);print(res.stdout,res.stderr,flush=True);res.check_returncode()
        links=[]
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
        assert ('x86_gfni_broadcast_detail' in units)==(profile!='reduced')
        if sys.platform.startswith('linux'):
            current_hash=hashlib.sha256(next(b.rglob('libcapstone.a')).read_bytes()).hexdigest()
            if original_hash is None:original_hash=current_hash
            archive=next(b.rglob('libcapstone.a'))
            names=sp.check_output(['ar','t',archive],text=True).splitlines()
            objects={n:hashlib.sha256(sp.check_output(['ar','p',archive,n])).hexdigest() for n in names}
            if tag=='base':
                baseline_members=objects
            else:
                changes={k for k in objects.keys()|baseline_members.keys() if objects.get(k)!=baseline_members.get(k)}
                allowed=set()
                assert list(objects)==list(baseline_members) and changes<=allowed,(profile,changes)
                if profile=='diet':assert current_hash==original_hash
        if sys.platform.startswith('linux') and profile in ('gcc','clang'):
            gen=w/'generate-register-plans'
            run('g++' if profile=='gcc' else 'clang++','-std=c++17','-O2','-I',src/'include',src/'suite/synctools/x86_vector_output.cpp',b/'libcapstone.a','-lm','-o',gen)
            assert sp.check_output([gen,'--vex-register-immediates'])==(src/'arch/X86/X86GenVexRegisterImmediates.inc').read_bytes()
            scalar=w/'generate-scalar-plans'
            run('g++' if profile=='gcc' else 'clang++','-std=c++17','-O2','-I',src/'include',src/'suite/synctools/x86_simple_output.cpp',b/'libcapstone.a','-lm','-o',scalar)
            assert sp.check_output([scalar])==(src/'arch/X86/X86GenSimpleOutput.inc').read_bytes()
        observed=0
        if profile!='reduced':
            probe=w/('gfni-sweep-'+tag+('.exe'if os.name=='nt'else ''))
            if os.name=='nt':
                run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(src/'include'),r/'gfni_sweep.c',b/'capstone_static.lib','/Fo:'+str(w/'sweep.obj'),'/Fe:'+str(probe))
            else:
                run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2','-I',src/'include',r/'gfni_sweep.c',b/'libcapstone.a','-lm','-o',probe)
            observed=int(sp.check_output([probe],text=True))
            assert observed==(4320 if profile in ('diet','noatt') else 8640)
        dedicated=w/'dedicated';archflags=[v for v in flags if not any(('-DCAPSTONE_'+a+'_SUPPORT=ON')==v for a in ('X86','MIPS','ARM','AARCH64','RISCV'))]
        run('cmake','-G','Ninja','-S',src,'-B',dedicated,*archflags)
        run('cmake','--build',dedicated,'--target','capstone_static','capstone_shared','--parallel','4')
        assertions={}
        for typ in ('static','shared'):
            if os.name=='nt':
                exe=(dedicated if typ=='shared' else w)/('ppc-records-'+tag+'-'+typ+'.exe')
                lib=dedicated/('capstone_static.lib' if typ=='static' else 'capstone.lib')
                run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(src/'include'),r/'records.c',lib,'/Fo:'+str(w/'ppc.obj'),'/Fe:'+str(exe))
            else:
                exe=w/('ppc-records-'+tag+'-'+typ)
                lib=dedicated/('libcapstone.a' if typ=='static' else ('libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so'))
                run('gcc' if profile=='gcc' else 'clang','-O2','-std=c11','-I',src/'include',r/'records.c',lib,'-Wl,-rpath,'+str(dedicated),'-o',exe)
            assertions[typ]=list(map(int,sp.check_output([exe,r/'ppc-ls.text'],text=True).split()))
            assert assertions[typ][0]>800000 and assertions[typ][1]>100000
        assert assertions['static']==assertions['shared']
        xonly=w/'x86-only'
        standflags=[v for v in flags if not any(('-DCAPSTONE_'+a+'_SUPPORT=ON')==v for a in ('ARM','AARCH64','PPC','MIPS','RISCV'))]
        run('cmake','-G','Ninja','-S',src,'-B',xonly,*standflags,'-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
        cmds=json.loads((xonly/'compile_commands.json').read_bytes())
        assert not any('CAPSTONE_X86_PUBLIC_TAIL_CALL' in q['command'] or any(m in q['command'] for m in ('CAPSTONE_X86_PRESERVE_FIXED_RECORD','X86_REAL_MODE_FULL_BODY')) for q in cmds)
        registry=json.loads(sp.check_output(['ctest','--test-dir',xonly,'--show-only=json-v1']))
        available={x['name'][5:] for x in registry['tests'] if x['name'].startswith('unit_')}
        xu=sorted(available & {'x86_encoding_accuracy','x86_reg_access','x86_simple_output','x86_vex_legacy_prefix','x86_buffer_bounds','x86_att_narrow_immediate','x86_gfni_broadcast_detail','x86_mapping_counts','feature_mode'})
        run('cmake','--build',xonly,'--target','capstone_static','capstone_shared',*xu,'--parallel','4')
        run('ctest','--test-dir',xonly,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(xu)+')$')
        xrecords={}
        for typ in ('static','shared'):
            if os.name=='nt':
                exe=(xonly if typ=='shared' else w)/('x86-records-'+tag+'-'+typ+'.exe')
                xlib=xonly/('capstone_static.lib' if typ=='static' else 'capstone.lib')
                run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(src/'include'),r/'x86-records.c',xlib,'/Fo:'+str(w/'x86.obj'),'/Fe:'+str(exe))
            else:
                exe=w/('x86-records-'+tag+'-'+typ)
                xlib=xonly/('libcapstone.a' if typ=='static' else ('libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so'))
                run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2','-I',src/'include',r/'x86-records.c',xlib,'-Wl,-rpath,'+str(xonly),'-o',exe)
            xrecords[typ]=list(map(int,sp.check_output([exe,input],text=True).split()))
            assert xrecords[typ][0]>70000 and min(xrecords[typ][:3])>0
        assert xrecords['static']==xrecords['shared']
        if tag!='base':assert xrecords==rows['base']['x86_records']

        shared=w/'mixed-shared'
        shared_flags=[x for x in flags if not x.startswith(('-DCAPSTONE_BUILD_STATIC_LIBS=', '-DCAPSTONE_BUILD_CSTEST='))]
        run('cmake','-G','Ninja','-S',src,'-B',shared,*shared_flags,'-DCAPSTONE_BUILD_STATIC_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
        commands=json.loads((shared/'compile_commands.json').read_bytes())
        enabled=[Path(cmd['file']).name for cmd in commands if 'X86_VEX_PLAIN_DETAIL' in cmd['command']]
        expected=(tag=='records' and profile=='clang' and sys.platform.startswith('linux'))
        assert enabled==(['X86PostPrinter.c'] if expected else []),(profile,enabled)
        run('cmake','--build',shared,'--target','capstone_shared','--parallel','4')
        if os.name=='nt':
            exe=shared/('mixed-records-'+tag+'.exe')
            run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(src/'include'),r/'x86-records.c',shared/'capstone.lib','/Fo:'+str(w/'mixed-records.obj'),'/Fe:'+str(exe))
        else:
            exe=w/('mixed-records-'+tag);lib=shared/('libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so')
            run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2','-I',src/'include',r/'x86-records.c',lib,'-Wl,-rpath,'+str(shared),'-o',exe)
        mixed=list(map(int,sp.check_output([exe,input],text=True).split()))
        assert mixed==xrecords['shared'],(tag,profile,mixed,xrecords)
        if tag!='base':assert mixed==rows['base']['mixed_shared_records']
        if tag!='base':assert assertions==rows['base']['ppc_records']
        rows[tag]=dict(archive=current_hash if sys.platform.startswith('linux') else None,tree=git('write-tree'),units=units,standalone_units=xu,links=links,gfni_records=observed,ppc_records=assertions,x86_records=xrecords,mixed_shared_records=mixed,active_postprinter=enabled)
    save('complete',dict(complete=True,source=q,profile=profile,rows=rows,baseline_linux_release_archive=original_hash))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))

