"""Run the seven original Google Tests and retain their precise outcomes."""
from pathlib import Path
from xml.etree import ElementTree as ET
import hashlib,json,subprocess as sp
cases={'NeverDX64ContinuationExportTests': ['X64CallSiteHandlerTest.DirectDriverUsesTheSameReturnBoundary', 'X64CallSiteHandlerTest.ProvesReturnsAndPendingRetries', 'X64Cr8WriteNotificationTest.ProvesCompletionAndCallComposition', 'X64ScheduledCallTest.ProvesOriginalCallsAndScheduledResumption', 'X64StackObserverTest.CompileAndProveOriginalMemoryObservers'], 'NeverDLiftTests': ['X86_64_CallAbi.ALiftedVariadicCalleeTakesItsStackArguments'], 'NeverDX86VirtualizationSourceTests': ['X86MaskedStoreSource.AllFourStoreFamiliesCompileThroughEveryRoute']}
project=Path('project').resolve();build=project/'build-current-ir';out=Path('observations').resolve();out.mkdir(exist_ok=True)
def file(f):
    with f.open('rb') as data:return hashlib.file_digest(data,'sha256').hexdigest()
head=sp.check_output(['git','-C',project,'rev-parse','HEAD'],text=True).strip();assert head=='1d8dd37bd89d31302d13017f166e2e52255e1711'
receipt=build/'neverd-build-receipt.json';assert json.loads(receipt.read_bytes())['status']=='success'
cache=(build/'CMakeCache.txt').read_text(encoding='utf8').splitlines()
driver=Path(next(line.split('=',1)[1] for line in cache if line.startswith('NEVERD_IR_TEST_CLANG_EXECUTABLE:FILEPATH=')))
version=sp.check_output([driver,'--version'],text=True).splitlines()[0];assert version.startswith('clang version 23.1.6')
rows={}
for group,names in cases.items():
    binary=build/'bin'/(group+'.exe');xml=out/(group+'.xml');log=out/(group+'.log')
    with log.open('wb') as f:proc=sp.run([binary,'--gtest_filter='+':'.join(names),'--gtest_output=xml:'+str(xml)],cwd=build,stdout=f,stderr=sp.STDOUT,timeout=2400)
    cases_out={}
    for t in ET.parse(xml).iter('testcase'):
        name=t.get('classname')+'.'+t.get('name')
        cases_out[name]='failed' if t.find('failure') is not None or t.find('error') is not None else 'skipped' if t.find('skipped') is not None or t.get('status')!='run' else 'passed'
    assert set(cases_out)==set(names)
    rows[group]=dict(tests=cases_out,status=proc.returncode,xml=file(xml),log=file(log),binary=file(binary))
    print(group,cases_out,flush=True)
data=dict(head=head,fork=sp.check_output(['git','-C',project,'rev-parse','HEAD:third_party/llvm-project'],text=True).strip(),compiler=version,driver=file(driver),receipt=file(receipt),suites=rows)
(out/'current-ir-cases.json').write_text(json.dumps(data,indent=2)+'\n',encoding='utf-8')
assert all(x['status']==0 and set(x['tests'].values())=={'passed'} for x in rows.values())
