from pathlib import Path
import hashlib,json,os,platform,re,shutil,subprocess as sp,tempfile,xml.etree.ElementTree as ET
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes())
m=rd(r/'variants.json');base=m['base']['original']['commit'];profile=os.environ['SCAN_PROFILE'];linux=platform.system()=='Linux';x64=platform.machine()=='x86_64'
def run(*a):
    z=sp.run(a,capture_output=True,text=True)
    if z.returncode:raise RuntimeError(str(tuple(str(x) for x in a[:5]))+' '+(z.stdout+z.stderr)[-2800:])
    return z.stdout
def git(*a):return run('git','-C',src,*a).strip()
def save(k,v):(ev/(k+'.json')).write_text(json.dumps(v,indent=2)+'\n')
assert git('rev-parse','HEAD')==base
w=Path(tempfile.mkdtemp());b=w/'build';results={}
try:
    for tag,nodes in m.items():
        git('reset','--hard','-q',base)
        if tag!='base':git('apply','--index',r/(tag+'.patch'))
        assert git('write-tree')==nodes['original']['tree']
        run('cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON',*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in ('ARM','AARCH64','MIPS','PPC','RISCV','X86')])
        opts=rd(b/'compile_commands.json');get=lambda macro:sorted(Path(f['file']).name for f in opts if '-D'+macro in f['command'])
        marked=get('X86_PRINTER_OPCODE_ACCESS')+get('X86_PREORDERED_ATT_ACCESS')+get('X86_SHARED_OPCODE_ACCESS')
        expected={'base':[],'memory':['X86ATTInstPrinter.c','X86Mapping.c'],'shift':['X86ATTInstPrinter.c','X86IntelInstPrinter.c','X86Mapping.c']}
        assert marked==(expected[tag] if linux and x64 else []),(tag,marked)
        run('cmake','--build',b,'--parallel','4','--target','capstone_static');lib,=b.rglob('libcapstone.a');digest=lambda:hashlib.sha256(lib.read_bytes()).hexdigest();before=digest()
        git('apply','--index',r/'test.patch');assert git('write-tree')==nodes['fixed']['tree']
        run('cmake','--build',b,'--parallel','4');assert before==digest()
        xml=w/(tag+'.xml');z=sp.run(['ctest','--test-dir',b,'--parallel','4','--output-junit',xml,'--no-tests=error'],capture_output=True,text=True)
        cases=ET.parse(xml).findall('.//testcase');tests={};notes={}
        listings={v['name']:v['command'] for v in json.loads(run('ctest','--test-dir',b,'--show-only=json-v1'))['tests']}
        for t in cases:
            name=t.attrib['name'];st=next((k for k in ('failure','error','skipped') if t.find(k) is not None),'pass');tests[name]=st;log=t.findtext('system-out','')
            if name in ('MCTests','IssueTests','DetailTests','FeaturesTests'):
                if 'Successful:' not in log:
                    log=run(*listings[name])
                notes[name]={k:int(v) for k,v in re.findall(r'^\s*(Total|Successful|Skipped|Failed|Decoded instructions): (\d+)',log,re.M)}
                assert notes[name]['Successful'] and notes[name]['Failed']==0 and st=='pass',(tag,name,notes[name])
            if st in ('failure','error'):save('failure-'+tag,dict(test=name,log=log[-6500:]))
        skip=[name for name,s in tests.items() if s=='skipped']
        assert z.returncode==0 and all(s not in ('failure','error') for s in tests.values()),(tag,z.stdout[-1500:])
        for k in ('unit_x86_simple_output','unit_detail_option','integration_c_compat_headers'):assert tests[k]=='pass'
        if tag!='base':assert tests['unit_x86_opcode_access_rows']=='pass'
        hardware=None
        if x64:
            exe,=[f for f in b.rglob('x86_x87_environment_hardware') if f.is_file()]
            hardware=run(exe).strip();assert 'translated=0' in hardware and '608 x87 CPU memory-boundary/access observations' in hardware
        else:assert 'unit_x86_x87_environment_hardware' in skip
        results[tag]=dict(archive_before=before,archive_after=digest(),hardware=hardware,tests=tests,skipped=skip,aggregates=notes);save('verified-'+tag,results[tag])
    assert all(v['aggregates']==results['base']['aggregates'] for v in results.values())
    save('complete',dict(complete=True,source=m,profile=profile,isa=platform.machine(),system=platform.system(),results=results))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=size,removed=not w.exists()))

