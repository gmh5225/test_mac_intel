"""Run the three captured C/C++ pairs with both host tools and verify the original Google Test publications."""
from pathlib import Path
from tempfile import TemporaryDirectory
from xml.etree import ElementTree as ET
import hashlib,json,os,shutil,subprocess as sp,sys
bundle=Path(__file__).resolve().parent
project=Path('project').resolve()
obs=Path('observations').resolve();obs.mkdir(exist_ok=True)
info=json.loads((bundle/'fixtures.json').read_bytes())
def file_sha(path):
    with path.open('rb') as fp:return hashlib.file_digest(fp,'sha256').hexdigest()
def cmd(*args):return sp.check_output(list(map(str,args)),text=True).strip()
def run(*args):return sp.run(list(map(str,args)),capture_output=True,text=True,timeout=60)
def save(name,body):
    (obs/(name+'.json')).write_text(json.dumps(body,indent=2)+'\n')
head=cmd('git','-C',project,'rev-parse','HEAD')
assert head==info['head']
tools={key:Path(v) for key,v in {'selected':os.environ['NEVERD_SOURCE_CLANG'],'original':shutil.which('clang++')}.items()}
versions={key:cmd(path,'--version').splitlines()[0] for key,path in tools.items()}
if sys.argv[1]=='programs':
    rows={}
    with TemporaryDirectory(prefix='neverd objc runtime ') as tmp:
        work=Path(tmp)
        for name,spec in info['programs'].items():
            c=bundle/(spec['c']+'.c');cpp=bundle/(spec['cpp']+'.cpp')
            assert file_sha(c)==spec['c'] and file_sha(cpp)==spec['cpp']
            rows[name]={}
            for level in ('-O0','-O2'):
                obj=work/(name+'.obj');exe=work/(name+'.exe')
                build=run(tools['selected'],'-x','c','-std=gnu11','-fno-ms-compatibility','-fexceptions','-Werror','-Wno-unused-value',level,'-c',c,'-o',obj)
                assert build.returncode==0,build.stderr
                for label,tool in tools.items():
                    if exe.exists():exe.unlink()
                    opts=['--driver-mode=g++'] if label=='selected' else []
                    linked=run(tool,*opts,'-std=gnu++17','-fexceptions','-Werror',level,cpp,obj,'-o',exe)
                    code=run(exe).returncode if linked.returncode==0 else None
                    rows[name][level+'/'+label]=dict(link=linked.returncode,diagnostic=linked.stderr,execution=code)
    save('pairs',dict(head=head,fixtures=info['programs'],compilers=versions,results=rows))
    for name,rec in rows.items():
        for key,row in rec.items():
            if key.endswith('selected'):
                assert (row['link'],row['execution'])==(0,0),(name,key,row)
            elif row['link']:
                assert 'STL1000' in row['diagnostic'],(name,key,row)
            else:assert row['execution']==0
else:
    group=sys.argv[1];b=project/'build-objc';exe=b/'bin'/(group+'.exe');report=obs/(group+'.xml');log=obs/(group+'.log')
    names=info['tests']
    with log.open('wb') as out:
        cp=sp.run([exe,'--gtest_filter='+':'.join(names),'--gtest_output=xml:'+str(report)],cwd=b,stdout=out,stderr=sp.STDOUT,timeout=1800)
    tests={t.get('classname')+'.'+t.get('name'):'failed' if t.find('failure') is not None or t.find('error') is not None else 'skipped' if t.find('skipped') is not None or t.get('status')!='run' else 'passed' for t in ET.parse(report).iter('testcase')}
    save(group,dict(head=head,compilers=versions,tests=tests,exe=file_sha(exe),xml=file_sha(report),log=file_sha(log),exit=cp.returncode))
    assert cp.returncode==0 and set(tests)==set(names) and set(tests.values())=={'passed'},tests
