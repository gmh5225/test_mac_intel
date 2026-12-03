from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,sys,tempfile,zlib
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes());manifest=rd(r/'source.json');profile=os.environ['SCAN_PROFILE'];host=platform.machine()
def get(*a,env=None):return sp.check_output(a,text=True,env=env).strip()
def run(*a):sp.run(a,check=True)
def save(n,v):(ev/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
assert get('git','-C',src,'rev-parse','HEAD')==manifest['checkout']
spec=rd(r/'fixtures.json');packed=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/x86-text.zlib']);assert hashlib.sha256(packed).hexdigest()==spec['packed_sha256']
w=Path(tempfile.mkdtemp());results={};observed_indirect={};real_reference={}
eligible=profile=='clang' and host=='x86_64' and sys.platform.startswith('linux')
cache=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
cache+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'])[profile]
def clients(directory,kind,sample):
    answers={}
    for inputfile,name in [('prefix-contract.c','prefix'),('option-contract.c','options'),('accumulator-contract.c','accumulator'),('ifma-contract.c','ifma'),('indirect-contract.c','indirect'),('x86-records.c','real')]:
        if os.name=='nt':
            folder=directory if kind=='shared' else w
            exe=folder/(name+'-'+kind+'.exe')
            runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (directory/'CMakeCache.txt').read_text() else '/MD'
            library=directory/('capstone_static.lib' if kind=='static' else 'capstone.lib')
            run('cl','/nologo','/std:c11','/O2',runtime,'/I'+str(src/'include'),r/inputfile,library,'/Fo:'+str(w/(name+'.obj')),'/Fe:'+str(exe))
        else:
            exe=w/(name+'-'+kind)
            library=directory/('libcapstone.a' if kind=='static' else 'libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so')
            run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2','-I',src/'include',r/inputfile,library,'-lm','-Wl,-rpath,'+str(directory),'-o',exe)
        out=get(exe,*([sample] if name=='real' else []))
        if name=='indirect':
            result=list(map(int,out.split()))
            mask=sum(1<<i for i in (3,5,7,8,9,11))
            # One memory row covers three memory ModR/M classes. Each register row covers eight registers.
            want=[192,mask,64] if profile=='reduced' and tag=='base' else [192,0,0]
            assert result==want,(profile,tag,kind,result,want)
            observed_indirect.setdefault(tag,{}).setdefault(shape,{})[kind]=result
            save('indirect-measurements',observed_indirect)
            answers[name]=True
        elif name=='real':
            values=list(map(int,out.split()));assert values[0]>70000 and min(values[:3])>0
            if profile=='reduced':
                if tag=='base':
                    expected=sp.run([exe,sample,'expected-access'],capture_output=True,text=True,check=True)
                    reference=list(map(int,expected.stdout.split()))
                    assert reference[:3]==values[:3] and reference[3]!=values[3]
                    prefix='expected access updates='
                    assert expected.stderr.strip().startswith(prefix)
                    count=int(expected.stderr.strip()[len(prefix):]);assert 0<count<=values[2]
                    real_reference[kind]=dict(raw=values,expected=reference,corrected=count)
                else:assert values==real_reference[kind]['expected'],(tag,kind,values,real_reference[kind])
                save('reduced-real-reference',real_reference)
            answers[name]=values
        else:answers[name]=True
    return answers
try:
    sample=w/'real-functions';sample.write_bytes(zlib.decompress(packed));assert hashlib.sha256(sample.read_bytes()).hexdigest()==spec['sha256']
    for tag,z in manifest['stages'].items():
        patch=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
        assert hashlib.sha256(patch).hexdigest()==z['sha256'] and get('git','-C',src,'write-tree')==z['from_tree']
        sp.run(['git','-C',src,'apply','--index','-'],input=patch,check=True)
        assert get('git','-C',src,'write-tree')==z['tree']
        for checker in ('suite/synctools/x86_operand_specializations.py','suite/synctools/operand_writeback.py'):
            run(sys.executable,'-B',src/checker,'--check')
        current={}
        for shape in (('mixed','shared','solo','adapter') if eligible else ('mixed','shared','solo') if sys.platform.startswith('linux') else ('solo',)):
            b=w/shape;both=shape in ('mixed','solo')
            archs=['X86'] if shape=='solo' else ['ARM','AARCH64','MIPS','PPC','RISCV','X86']
            run('cmake','-S',src,'-B',b,'-G','Ninja',*cache,'-DCAPSTONE_BUILD_STATIC_LIBS='+('ON' if both else 'OFF'),'-DCAPSTONE_BUILD_CSTEST='+('ON' if shape=='mixed' else 'OFF'),'-DCAPSTONE_X86_SCAN_ADAPTER='+('ON' if shape=='adapter' else 'OFF'),*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in archs])
            cmds=rd(b/'compile_commands.json')
            def carries(macro):return sorted(Path(c['file']).name for c in cmds if macro in c['command'])
            assert not carries('X86_I386_SHARED_IMMEDIATE'),(tag,shape)
            native=carries('CAPSTONE_SHARED_X86_READERS')
            scan=carries('X86_SHARED_PACKED_SCAN');memory=carries('X86_VEX3_MEMORY_RECORD');register=carries('X86_VEX3_SIGN_MASK_RECORD')
            active=eligible and shape in ('shared','adapter')
            assert bool(native)==active
            assert scan==(['X86BatchScan.c','X86DisassemblerDecoder.c'] if active and shape=='shared' else []),(tag,shape,scan)
            assert memory==(['X86VectorFallback64.c'] if active else []) and register==(['X86VexRegisterImmediate.c'] if active else []),(tag,shape,memory,register)
            units=[]
            if shape=='mixed':
                registry=json.loads(get('ctest','--test-dir',b,'--show-only=json-v1'))
                registered={x['name'][5:] for x in registry['tests'] if x['name'].startswith('unit_')}
                units=sorted({'x86_vex_legacy_prefix','x86_reg_access','x86_vex_ifma','text_option','detail_views','riscv_scan_options','aarch64_scan'}&registered)
                assert {'x86_vex_legacy_prefix','riscv_scan_options'}<=set(units)
            run('cmake','--build',b,'--parallel','4','--target','capstone_shared',*(['capstone_static'] if both else []),*units)
            if units:
                out=get('ctest','--test-dir',b,'--output-on-failure','--no-tests=error','-R','^unit_('+'|'.join(units)+')$')
                assert '100% tests passed' in out
            answers={kind:clients(b,kind,sample) for kind in (('static','shared') if both else ('shared',))}
            assert all(a==answers['shared'] for a in answers.values())
            if tag!='base':
                baseline=results['base'][shape]['answers']
                expected={k:dict(a,real=real_reference[k]['expected']) if profile=='reduced' else a for k,a in baseline.items()}
                assert answers==expected,(tag,shape,answers,expected)
            current[shape]=dict(active=active,scan=scan,memory=memory,register=register,units=units,answers=answers)
        results[tag]=current;save('verified-'+tag,current)
    save('complete',dict(complete=True,source=manifest,profile=profile,host=host,eligible=eligible,rows=results))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))
