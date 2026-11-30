from pathlib import Path
from tempfile import TemporaryDirectory
from xml.etree import ElementTree as ET
import hashlib,json,os,subprocess as sp,sys
test=Path(__file__).resolve().parent;project=Path('project').resolve();build=project/'build-joined';out=Path('observations').resolve();out.mkdir(exist_ok=True)
def cmd(*a):return sp.check_output(list(map(str,a)),text=True).strip()
def file(f):
 with f.open('rb') as h:return hashlib.file_digest(h,'sha256').hexdigest()
head=cmd('git','-C',project,'rev-parse','HEAD');assert head=='0bfec56bb4f1b82698b00f3c171f74ae63a79eb7'
fork=cmd('git','-C',project,'rev-parse','HEAD:third_party/llvm-project');assert fork=='0ccdf2738499c52055a83cc962cd71bc2356b499'
cases=json.loads((test/'cases.json').read_bytes());mode=sys.argv[1]
if mode=='headers':
 with TemporaryDirectory(prefix='neverd x64 headers ') as scratch:
  root=Path(scratch);script=project/'unittests/lift/fixtures/PrepareLinuxX64Headers.cmake';args=['cmake','-DSYSROOT='+str(root),'-P',script]
  sp.run(args,check=True,timeout=300);sources=sorted(test.glob('*.c'));assert len(sources)==9;rows={}
  for f in sources:
   args=['clang','-std=c11','-fsyntax-only',f];native=sp.run(args,capture_output=True);selected=sp.run([args[0],'--target=x86_64-linux-gnu','--sysroot='+str(root),*args[1:]],capture_output=True)
   rows[f.name]=dict(source=file(f),native=native.returncode,native_diagnostic=native.stderr.decode(errors='replace'),linux=selected.returncode,linux_diagnostic=selected.stderr.decode(errors='replace'))
  pkg={f.name:file(f) for f in (root/'archives').glob('*.deb')};headers=len([f for f in (root/'usr/include').rglob('*') if f.is_file()])
  data=dict(head=head,fork=fork,clang=cmd('clang','--version').splitlines()[0],cmake=cmd('cmake','--version').splitlines()[0],headers=headers,packages=pkg,sources=rows)
  (out/'headers.json').write_text(json.dumps(data,indent=2))
  assert headers==575 and all(x['native']!=0 and x['linux']==0 for x in rows.values())
else:
 rows={}
 groups=['NeverDDyldSharedCacheTests'] if mode=='dyld' else [k for k in cases if k!='NeverDDyldSharedCacheTests']
 for group in groups:
  exe=build/'bin'/(group+'.exe');report=out/(group+'.xml');log=out/(group+'.log');names=cases[group]
  with log.open('wb') as o:proc=sp.run([exe,'--gtest_filter='+':'.join(names),'--gtest_output=xml:'+str(report)],cwd=build,stdout=o,stderr=sp.STDOUT,timeout=2100)
  result={t.get('classname')+'.'+t.get('name'):'failed' if t.find('failure') is not None or t.find('error') is not None else 'skipped' if t.find('skipped') is not None or t.get('status')!='run' else 'passed' for t in ET.parse(report).iter('testcase')}
  assert set(result)==set(names)
  rows[group]=dict(tests=result,status=proc.returncode,xml=file(report),log=file(log),executable=file(exe))
  print(group,result,flush=True)
 receipt=build/'neverd-build-receipt.json';assert json.loads(receipt.read_bytes())['status']=='success'
 (out/(mode+'.json')).write_text(json.dumps(dict(head=head,fork=fork,build=file(receipt),suites=rows),indent=2))
 assert all(v['status']==0 and set(v['tests'].values())=={'passed'} for v in rows.values())
