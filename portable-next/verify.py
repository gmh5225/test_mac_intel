from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,tempfile,xml.etree.ElementTree as ET
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
v=json.loads((r/'variants.json').read_bytes());h=platform.machine();profile=os.environ['SCAN_PROFILE'];assert profile in ('full','diet')
def git(*a):return sp.check_output(['git','-C',src,*a],text=True).strip()
def save(k,z):(ev/(k+'.json')).write_text(json.dumps(z,indent=2)+'\n')
def run(*a):
    result=sp.run(a,capture_output=True,text=True)
    if result.returncode:raise RuntimeError(str(a[:4])+' '+(result.stdout+result.stderr)[-2400:])
    return result.stdout
assert git('rev-parse','HEAD')==v['base']
w=Path(tempfile.mkdtemp())
try:
    b=w/'build';test=src/'tests/unit/x86_simple_output.c'
    run('cmake','-S',src,'-B',b,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_ARM_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_DIET='+('ON' if profile=='diet' else 'OFF'))
    run('cmake','--build',b,'--parallel','4','--target','capstone_static')
    lib,=b.rglob('libcapstone.a');digest=lambda:hashlib.sha256(lib.read_bytes()).hexdigest()
    before=digest()
    run('git','-C',src,'apply','--index',r/'test.patch');assert git('write-tree')==v['candidate']['tree']
    assert git('diff','--cached','--name-only','HEAD')=='tests/unit/x86_simple_output.c'
    targets=['detail_option']+(['x86_simple_output'] if profile=='full' else ['x86_diet_feature_details'])
    run('cmake','--build',b,'--parallel','4','--target',*targets)
    tests='^unit_('+'|'.join(targets)+')$'
    xml=w/'units.xml'
    log=run('ctest','--test-dir',b,'--no-tests=error','--output-on-failure','--output-junit',xml,'-R',tests)
    cases=ET.parse(xml).findall('.//testcase')
    assert {t.attrib['name'] for t in cases}=={'unit_'+t for t in targets} and all(all(t.find(status) is None for status in ('skipped','failure','error')) for t in cases),log
    assert digest()==before
    negative=None
    if profile=='full':
        f=src/'arch/X86/X86Vex32Output.c';z=f.read_text()
        a='\t    handle->mode == CS_MODE_32 && !handle->no_text)\n\t\treturn cs_disasm_iter_core(ud, code, size, address, insn);'
        assert z.count(a)==1
        f.write_text(z.replace(a,'''	    handle->mode == CS_MODE_32 && !handle->no_text) {
		bool ok = cs_disasm_iter_core(ud, code, size, address, insn);
		if (ok && insn->detail && insn->id == X86_INS_PMADDWD)
			insn->detail->x86.addr_size = 8;
		return ok;
	}'''))
        code=test.read_text();assert code.count('int main(void)')==1
        test.write_text(code.replace('int main(void)','static int full_suite(void)')+(r/'negative-main.c').read_text())
        run('cmake','--build',b,'--parallel','4','--target','x86_simple_output')
        exe,=[f for f in b.rglob('x86_simple_output') if f.is_file()]
        bad=sp.run([exe],capture_output=True,text=True);negative=dict(code=bad.returncode,stderr=bad.stderr.strip())
        assert bad.returncode==1 and 'mismatch at length 8 bytes 66 0f f5 05' in bad.stderr,negative
    save('complete',dict(complete=True,source=v,host=h,profile=profile,baseline_archive=before,test_archive=before,units=targets,log=log,negative=negative))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

