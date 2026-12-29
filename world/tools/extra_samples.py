from pathlib import Path
import json, subprocess, hashlib
expected={'ppc64el-bash': ['ppc64el', 1180884, '94a2df6c7962f72cc8e13427e53b7df968b29a7050af015adfd4bd6ceb24e1a1'], 'ppc64el-sqlite': ['ppc64el', 1488448, '99d33d01ab8d49916db2af341d4313fb637f9c0a198c1746f70f2bb595f55751']}
subprocess.run(['python3','-I','tools/fetch_samples.py','samples','ppc64el'],check=True)
actual={row['name']:[row['arch'],row['bytes'],row['text_sha256']] for row in json.loads(Path('samples/manifest-ppc64el.json').read_bytes())}
assert expected==actual,(actual,expected)
for name, (arch,size,digest) in actual.items():
 data=Path('samples/'+name+'.text').read_bytes()
 assert len(data)==size and hashlib.sha256(data).hexdigest()==digest
Path('evidence/extra.json').write_text(json.dumps(expected,sort_keys=True,indent=2)+'\n')
