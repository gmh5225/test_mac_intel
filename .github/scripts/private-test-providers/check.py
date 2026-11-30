"""Compile the archived test oracle inputs and run the corresponding private-provider programs."""
from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,os,subprocess as sp,sys
p=Path(__file__).resolve().parent
inputs=json.loads((p/'cases.json').read_bytes());windows=sys.platform=='win32'
def sha(b):return hashlib.sha256(b).hexdigest()
def info(f):return sha(f.read_bytes())
opts=['-std=c11','-O1','-fno-strict-aliasing','-fno-inline','-fblocks','-Werror=implicit-function-declaration','-Werror=return-type']
extra={'strings':['-fno-builtin','-fshort-wchar','-Werror=incompatible-pointer-types'],'seh':['-fsanitize=undefined','-fsanitize-trap=all','-fno-sanitize=function'],'cleanup':['--driver-mode=g++','-x','c++','-std=c++20'],'variadic':[]}
matrix={};passed=True;compiler=os.environ.get('FIXTURE_COMPILER','clang')
for base,row in inputs['sources'].items():
 group=row['group'];levels=['-O1'] if group=='cleanup' else ['-O0','-O2'];records={}
 for rev,h in [('original',base),('private',row['candidate'])]:
  data=(p/(h+'.c')).read_bytes().replace(b'\r\n',b'\n');assert sha(data)==h
  with TemporaryDirectory(prefix='neverd-c-oracle-') as tmp:
   tmp=Path(tmp);src=tmp/'source.c';src.write_bytes(data);exe=tmp/'guest.exe'
   for level in levels:
    linker=os.environ.get('FIXTURE_LINKER')
    args=[compiler,*opts,*extra[group],*(['-fuse-ld='+linker] if linker else []),level,str(src),'-o',str(exe)]
    proc=sp.run(args,cwd=tmp,capture_output=True,timeout=120);diag=(proc.stdout+proc.stderr).decode(errors='replace');exitcode=sp.run([exe],cwd=tmp,capture_output=True,timeout=30).returncode if not proc.returncode else None
    previous_diagnostic={'strings':'wcslen','seh':'RaiseException','cleanup':'putchar','variadic':'fixture_printf'}[group]
    correct=proc.returncode==0 and exitcode==0 if rev=='private' or not windows else proc.returncode!=0 and previous_diagnostic in diag
    records[rev+'/'+level]=dict(source=h,compile=proc.returncode,run=exitcode,diagnostic=diag,expected=correct)
    passed=passed and correct
  print(group,rev,base[:12],[(n,x['compile'],x['run']) for n,x in records.items() if n.startswith(rev+'/')],flush=True)
 matrix[base]=records
out=Path(os.environ.get('OBSERVATIONS',str(Path.cwd()/'observed.json')))
out.write_text(json.dumps(dict(compiler=sp.check_output([compiler,'--version'],text=True).splitlines()[0],platform=sys.platform,manifest=sha((p/'cases.json').read_bytes().replace(b'\r\n',b'\n')),source_archive=inputs['archive'],cases=inputs['cases'],results=matrix,passed=passed),indent=2)+'\n')
if not passed:sys.exit(1)
