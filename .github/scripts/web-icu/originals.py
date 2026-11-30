from pathlib import Path
from xml.etree import ElementTree as ET
import hashlib,json,os,subprocess as sp
here=Path(__file__).resolve().parent;groups=json.loads((here/'originals.json').read_bytes());w=Path('project').resolve();b=w/'build-ci';out=Path('observations').resolve();out.mkdir(exist_ok=True)
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
head=sp.check_output(['git','-C',w,'rev-parse','HEAD'],text=True).strip();assert head==os.environ['NEW_PROJECT']
rows={}
for n,names in groups.items():
    exe=b/'bin'/(n+'.exe');xml=out/(n+'.xml');log=out/(n+'.log')
    with log.open('wb') as stream:cp=sp.run([exe,'--gtest_filter='+':'.join(names),'--gtest_output=xml:'+str(xml)],cwd=b,stdout=stream,stderr=sp.STDOUT,timeout=1800)
    tests={t.get('classname')+'.'+t.get('name'):'failed' if (t.find('failure') is not None or t.find('error') is not None) else 'skipped' if t.get('status')!='run' or t.find('skipped') is not None else 'passed' for t in ET.parse(xml).iter('testcase')}
    rows[n]=dict(requested=names,tests=tests,code=cp.returncode,exe=sha(exe),xml=sha(xml),log=sha(log))
    (out/'originals.json').write_text(json.dumps(dict(head=head,groups=rows),indent=2)+'\n')
for n,d in rows.items():
    assert set(d['tests'])==set(d['requested']) and set(d['tests'].values())=={'passed'} and d['code']==0,(n,d)
print(sum(len(v['tests']) for v in rows.values()),'original tests passed.')
