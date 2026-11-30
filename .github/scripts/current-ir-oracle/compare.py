"""Compile the actual fork's textual IR, then link and execute the same C caller on Windows."""
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,os,shutil,subprocess as sp,sys
p=Path(__file__).resolve().parent;out=Path('observations');out.mkdir(exist_ok=True)
module=sp.check_output(['git','show','HEAD:.github/scripts/current-ir-oracle/current.ll'])
assert os.name=='nt' and hashlib.sha256(module).hexdigest()=='9d682f42497def41643f7d964a47beaa00c6f23b64e23986861c0aa7504544fe'
harness='''extern int bounded(int *, int);
void adjust(int *p) { *p += 7; }
int main(void) {
  for (int i=0; i<32; ++i) {
    int initial=i*3, value=initial;
    if (bounded(&value,i)!=initial+7+(i<16?i:0) || value!=initial+7) return 1;
  }
  return 0;
}
'''
compilers={'runner':Path(shutil.which('clang')),'current':Path(sys.argv[1]).resolve()}
def go(args,**kw):return sp.run(args,text=True,capture_output=True,**kw)
def sha(f):
    with f.open('rb') as s:return hashlib.file_digest(s,'sha256').hexdigest()
data={}
with TemporaryDirectory() as temp:
    b=Path(temp);ir=b/'current.ll';ir.write_bytes(module);src=b/'caller.c';src.write_text(harness,encoding='ascii')
    old=b/'old.ll';old.write_text('define i1 @f(ptr captures(none) %p, i32 %a) {\n  %c = icmp samesign ult i32 %a, 1\n  ret i1 %c\n}\n',encoding='ascii')
    for role,compiler in compilers.items():
        version=go([compiler,'--version'],check=True).stdout.splitlines()[0]
        obj=b/'current.obj';exe=b/'caller.exe'
        oldtest=go([compiler,'-c',old,'-Wno-override-module','-o',obj])
        rows={}
        for opt in ('-O0','-O2'):
            obj.unlink(missing_ok=True);exe.unlink(missing_ok=True)
            parsed=go([compiler,'-c',ir,'-Wno-override-module',opt,'-o',obj])
            record=dict(parsed=parsed.returncode,diagnostic=parsed.stderr)
            if parsed.returncode==0:
                linked=go([compiler,opt,src,obj,'-o',exe])
                record.update(linked=linked.returncode,link_diagnostic=linked.stderr)
                if linked.returncode==0:record.update(exit=go([exe]).returncode,coff=sha(obj),program=sha(exe))
            rows[opt]=record
        data[role]=dict(version=version,binary=sha(compiler),prior_probe=oldtest.returncode,probes=rows)
    report=dict(llvm='0ccdf2738499c52055a83cc962cd71bc2356b499',module=sha(ir),caller=sha(src),results=data)
(out/'windows-ir-reader.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print(json.dumps(report))
assert data['current']['version'].startswith('clang version 23.1.6') and data['current']['prior_probe']==0
assert all(x['parsed']==x['linked']==x['exit']==0 for x in data['current']['probes'].values())
