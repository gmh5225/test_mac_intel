from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,sys,tempfile,xml.etree.ElementTree as ET
r=Path(__file__).resolve().parent;s=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
manifest=json.loads((r/'variants.json').read_bytes());rd=lambda f:json.loads(f.read_bytes())
def run(*a):
    z=sp.run(a,capture_output=True)
    if z.returncode:raise RuntimeError(str([str(x) for x in a[:5]])+' '+(z.stdout+z.stderr).decode(errors='replace')[-3200:])
    return z.stdout.decode()
def git(*a):return run('git','-C',s,*a).strip()
def save(k,j):(ev/(k+'.json')).write_text(json.dumps(j,indent=2)+'\n')
assert platform.machine()=='x86_64' and git('rev-parse','HEAD')==manifest['base']['commit']
w=Path(tempfile.mkdtemp());b=w/'b';result={};linux=platform.system()=='Linux'
try:
    for stage,node in manifest.items():
        if stage!='base':run('git','-C',s,'apply','--index',r/(stage+'.patch'))
        assert git('write-tree')==node['tree']
        run('cmake','-G','Ninja','-S',s,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON',*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in ('ARM','AARCH64','MIPS','PPC','RISCV','X86')])
        double=rd(b/'compile_commands.json')
        def marked(flag):return {Path(v['file']).name for v in double if '-D'+flag in v['command']}
        assert marked('X86_SHARED_OPCODE_ACCESS')==({'X86Mapping.c'} if linux and stage!='base' else set())
        assert marked('X86_PREORDERED_ATT_ACCESS')==({'X86ATTInstPrinter.c'} if linux and stage=='records' else set())
        run('cmake','--build',b,'--parallel','4')
        exe,=[f for f in b.rglob('x86_x87_environment_hardware') if f.is_file()]
        log=run(exe).strip();assert 'translated=0' in log and '608 x87 CPU memory-boundary/access observations' in log,log
        junit=w/(stage+'.xml')
        t=sp.run(['ctest','--test-dir',b,'--output-on-failure','--no-tests=error','--parallel','4','--output-junit',junit],capture_output=True,text=True)
        cases=ET.parse(junit).findall('.//testcase')
        tests={v.attrib['name']:next((k for k in ('skipped','failure','error') if v.find(k) is not None),'pass') for v in cases}
        row=dict(tests=tests,hardware=log,returncode=t.returncode,failed={a:b0 for a,b0 in tests.items() if b0 in ('failure','error')})
        if t.returncode:row['log']=t.stdout[-2500:]
        for key in ('unit_x86_x87_environment','unit_x86_x87_environment_hardware','unit_x86_simple_output','unit_x86_reg_access','unit_detail_option'):assert tests[key]=='pass',(stage,key)
        if stage!='base':
            assert tests['unit_x86_opcode_access_rows']=='pass'
            assert {k:v for k,v in tests.items() if k!='unit_x86_opcode_access_rows'}==result['base']['tests']
        result[stage]=row;save('units-'+stage,row)
    save('complete',dict(complete=True,source=manifest,system=platform.system(),profile=os.environ['SCAN_PROFILE'],stages=result))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=size,removed=not w.exists()))

