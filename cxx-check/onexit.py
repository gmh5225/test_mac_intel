from pathlib import Path
import hashlib,json,subprocess as sp
q=Path(__file__).parent
cases=json.loads((q/'onexit.json').read_text())
assert len(cases)==12
for r in cases:
 assert hashlib.sha256(r['body'].encode()).hexdigest()==r['sha'] and len(r['sources'])==4
 s=(q/'onexit.c').read_text()
 for k,v in [('GLOBAL','globalname'),('OFFSET','off'),('QUERY','query'),('REPORT','report'),('ENTRY','entry'),('BODY','body')]:
  s=s.replace(k,str(r[v]))
 key='check-'+r['n']+'-'+r['v']
 Path(key+'.c').write_text(s)
 for opt in ['Od','O2']:
  print('ONEXIT SHA',key,opt,r['sha'],flush=True)
  sp.run(['clang-cl','--target=i686-pc-windows-msvc','/nologo','/TC','/std:c11','/MD','/EHa','/guard:cf','/'+opt,'/Fe:'+key+'.exe',key+'.c','/link','/guard:cf'],check=True)
  sp.run([str(Path(key+'.exe').resolve())],check=True,timeout=12)
