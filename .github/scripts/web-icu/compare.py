from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib,json,os,shutil,subprocess as sp,sys
p=Path(__file__).resolve().parent;w=Path(sys.argv[1]).resolve();out=Path(sys.argv[2]).resolve();out.parent.mkdir(parents=True,exist_ok=True)
c=Path(os.environ.get('NEVERD_SOURCE_CLANG') or shutil.which('clang'));windows=os.name=='nt'
preamble='#include <stdint.h>\n#include <stdlib.h>\n#define __security_check_cookie neverd_fixture_check_cookie\n'
s=(w/'unittests/lift/x86_64/Win64CallContractTests.cpp').read_text();assert '\\n#define __security' not in s
assert '#define __security_check_cookie neverd_fixture_check_cookie' in s and 'TargetFlags = {"-mlong-double-80"};' in (w/'unittests/lift/core/I386CallContractTests.cpp').read_text()
u=json.loads((p/'units.json').read_bytes());result=dict(compiler=sp.check_output([c,'--version'],text=True).splitlines()[0],host=sys.platform,cases={})
def check(args):return sp.run(list(map(str,args)),capture_output=True,text=True,timeout=60)
with TemporaryDirectory(prefix='neverd native C source ') as temp:
    root=Path(temp)
    for digest,spec in u['sources'].items():
        orig=(p/(digest+'.c')).read_bytes();assert hashlib.sha256(orig).hexdigest()==digest
        kind=spec['kind'];res={};result['cases'][digest]=res
        for phase in ['baseline','candidate']:
            src=root/'sample.c';exe=root/('sample.exe' if windows else 'sample')
            src.write_bytes((preamble.encode() if kind=='cookie' and phase=='candidate' else b'')+orig)
            common=['-std=c11','-fno-strict-aliasing','-fno-inline','-fblocks','-Werror=implicit-function-declaration','-Werror=return-type']
            target=[] if windows else ['-arch','x86_64']
            if windows and phase=='candidate' and kind=='x87':target+=['-mlong-double-80']
            opts=['-fsanitize=undefined','-fsanitize-trap=all','-fno-sanitize=function'] if kind=='cookie' else []
            for level in (['-O0','-O2'] if kind=='cookie' else ['-O0','-O1','-O2']):
                if exe.exists():exe.unlink()
                cp=check([c,*common,*target,level,*opts,src,'-o',exe]);xp=check([exe]) if cp.returncode==0 else None
                res[phase+'/'+level]=dict(link=cp.returncode,execute=xp.returncode if xp else None,diagnostic=cp.stderr)
result['head']=sp.check_output(['git','-C',w,'rev-parse','HEAD'],text=True).strip()
out.write_text(json.dumps(result,indent=2)+'\n')
for digest,entries in result['cases'].items():
    for key,row in entries.items():
        if key.startswith('candidate') or not windows:assert (row['link'],row['execute'])==(0,0),(digest,key,row)
        elif row['link']:
            assert ('__security_check_cookie' if u['sources'][digest]['kind']=='cookie' else '__LDBL_MANT_DIG__') in row['diagnostic'],row
print(result['compiler'],sum(len(v) for v in result['cases'].values()),'compiler / execution pairs')
