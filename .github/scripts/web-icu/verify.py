from pathlib import Path
from xml.etree import ElementTree as ET
import hashlib,json,os,subprocess as sp,sys
root=Path.cwd();p=root/'observations';p.mkdir(exist_ok=True);w=root/'project';suite='NeverDWebArtifactTests'
def sha(f):
    with f.open('rb') as h:return hashlib.file_digest(h,'sha256').hexdigest()
def run(*a,**kw):return sp.run(list(map(str,a)),stdout=sp.PIPE,stderr=sp.STDOUT,text=True,timeout=600,**kw)
def save(n,v):(p/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
head=sp.check_output(['git','-C',w,'rev-parse','HEAD'],text=True).strip();assert head==os.environ['NEW_PROJECT']
icu=Path(os.environ['ICU_ROOT']);dist=w/'build-ci/bin';src=icu/'bin64';dlls={n:sha(dist/n) for n in ['icuuc77.dll','icudt77.dll']}
assert dlls=={n:sha(src/n) for n in dlls}
if sys.argv[1]=='quick':
    exe=dist/'check-policy.exe'
    # Use the same ICU DLLs the original tests search beside their executable.
    proc=run(exe,env={**os.environ,'PATH':str(Path(os.environ['SystemRoot'])/'System32')})
    save('runtime',dict(head=head,dlls=dlls,code=proc.returncode,text=proc.stdout,control=sha(exe)))
    assert proc.returncode==0 and proc.stdout.strip()=='77.1 16.0 1 2 00e9 0073 0073',proc.stdout
else:
    exe=dist/(suite+'.exe');xml=p/'cases.xml'
    proc=run(exe,'--gtest_filter=WebWindowsHost.*','--gtest_output=xml:'+str(xml))
    (p/'cases.log').write_text(proc.stdout,encoding='utf-8')
    rows={t.get('classname')+'.'+t.get('name'):'failed' if (t.find('failure') is not None or t.find('error') is not None) else 'skipped' if t.find('skipped') is not None or t.get('status')!='run' else 'passed' for t in ET.parse(xml).iter('testcase')}
    save('project',dict(head=head,dlls=dlls,cases=rows,xml=sha(xml),code=proc.returncode,exe=sha(exe),log=sha(p/'cases.log')))
    assert proc.returncode==0 and len(rows)>10 and all(v=='passed' for v in rows.values()) and rows['WebWindowsHost.UTF8NamesAndRelocationPreserveSnapshotIdentity']=='passed'
