"""Exercise the checked-in public tests and inspect the CLI's output bytes."""
from pathlib import Path
from tempfile import TemporaryDirectory
from xml.etree import ElementTree as ET
import hashlib,json,os,subprocess as sp,sys
w=Path(sys.argv[1]).resolve();b=Path(sys.argv[2]).resolve();out=Path(sys.argv[3]).resolve();phase=sys.argv[4]
info=json.loads(Path(sys.argv[5]).read_bytes());out.mkdir(parents=True,exist_ok=True)
def git(*a):return sp.check_output(['git','-C',w,*a],text=True).strip()
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
assert git('rev-parse','HEAD')==info['head' if phase=='candidate' else 'base']
prefix=b/'bin'
def exe(n):return prefix/(n+('.exe' if os.name=='nt' else ''))
def run(name,args):
    cp=sp.run(list(map(str,args)),cwd=b,stdout=sp.PIPE,stderr=sp.STDOUT,timeout=900)
    (out/(name+'.log')).write_bytes(cp.stdout);return cp
d=dict(platform=sys.platform,phase=phase,head=git('rev-parse','HEAD'),fork=git('rev-parse','HEAD:third_party/llvm-project'),binaries={n:sha(exe(n)) for n in ('neverd-bytecode-observe','neverd-bytecode','NeverDSessionSignatureProfileTests','NeverDSignatureTests')})
test=w/'scripts/tests/test_bytecode_observer.py';assert sum(line.startswith('    def test_') for line in test.read_text().splitlines())==15
obs=run('observation',[sys.executable,'-B',test,exe('neverd-bytecode-observe'),'-v']);ol=obs.stdout.decode('utf-8','replace')
d['observation']=dict(code=obs.returncode,ran15='Ran 15 tests' in ol,log=sha(out/'observation.log'))
d['endings']={}
with TemporaryDirectory(prefix='neverd line endings ') as tmp:
    root=Path(tmp);report=root/'report.json';src=root/'source.c';dst=root/'annotated.c'
    report.write_text(json.dumps({'functions':[{'name':'decode_loop','calls':[{'pc':'1','name':'sample','string':'name*/sample'}]}]}))
    for label,sep in [('lf',(b'\n',)*3),('crlf',(b'\r\n',)*3),('mixed-a',(b'\n',b'\r\n',b'')),('mixed-b',(b'\r\n',b'\n',b''))]:
        body=b'uint64_t decode_loop(void *state) {'+sep[0]+b'    return 17;'+sep[1]+b'}'+sep[2];src.write_bytes(body)
        cp=run('annotation-'+label,[exe('neverd-bytecode-observe'),'--annotate-c',src,report,dst])
        data=dst.read_bytes() if dst.is_file() else b''; offset=data.find(b'uint64_t decode_loop')
        d['endings'][label]=dict(code=cp.returncode,expected=hashlib.sha256(body).hexdigest(),observed=hashlib.sha256(data[offset:]).hexdigest() if offset>=0 else None,body_matches=data.endswith(body),escaped=(b'name* /sample' in data and b'name*/sample' not in data),crcrlf=data.count(b'\r\r\n'))
for group,pattern in [('NeverDSessionSignatureProfileTests','SessionSignatureProfile.*'),('NeverDSignatureTests','SignatureDirectoryTest.*:SignatureDBTransactions.*')]:
    path=out/(group+'.xml');cp=run(group,[exe(group),'--gtest_filter='+pattern,'--gtest_output=xml:'+str(path)])
    cases={t.get('classname')+'.'+t.get('name'):'failed' if (t.find('failure') is not None or t.find('error') is not None) else 'skipped' if (t.get('status')!='run' or t.find('skipped') is not None) else 'passed' for t in ET.parse(path).iter('testcase')}
    d[group]=dict(code=cp.returncode,xml=sha(path),log=sha(out/(group+'.log')),tests=cases)
(out/'results.json').write_text(json.dumps(d,indent=2)+'\n')
print(phase,d['head'],d['observation'],{k:(v['body_matches'],v['crcrlf']) for k,v in d['endings'].items()},[(n,v['code'],len(v['tests'])) for n,v in d.items() if n.startswith('NeverD')],flush=True)
assert d['observation']['ran15']
sess=d['NeverDSessionSignatureProfileTests'];sig=d['NeverDSignatureTests'];assert len(sess['tests'])==5
new='SignatureDirectoryTest.ReloadingAFileReplacesItsDirectoryEntry'
if phase=='candidate':
    assert obs.returncode==0 and sess['code']==0 and sig['code']==0
    assert all(v['body_matches'] and not v['crcrlf'] and v['escaped'] and v['code']==0 for v in d['endings'].values())
    assert sig['tests'].get(new)=='passed' and all(x=='passed' for v in (sig,sess) for x in v['tests'].values())
elif os.name=='nt':
    assert obs.returncode!=0 and 'FAIL: test_annotation_preserves_body_and_escapes_comment_terminators' in ol and 'failures=1' in ol,ol[-3000:]
    assert all(not v['body_matches'] and v['escaped'] and v['code']==0 for v in d['endings'].values())
    assert d['endings']['crlf']['crcrlf']>=3
    assert [k for k,v in sess['tests'].items() if v!='passed']==['SessionSignatureProfile.DriverSelectionAndManualResetAreVisible']
    assert sess['code']!=0 and new not in sig['tests'] and sig['code']==0
