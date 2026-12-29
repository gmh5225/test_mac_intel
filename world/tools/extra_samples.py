from pathlib import Path
import json, subprocess, hashlib
expected={'riscv64-bash': ['riscv64', 615740, 'caebbd378de9f9686f63b997903d1894d07f580198a924fd71b0b47f1591f9a4'], 'riscv64-sqlite': ['riscv64', 767910, '1c9c8fa40d602d66226981acab245b14e2cad0af0836ed06da95d2e11552adf6']}
subprocess.run(['python3','-I','tools/fetch_samples.py','samples','riscv64'],check=True)
actual={row['name']:[row['arch'],row['bytes'],row['text_sha256']] for row in json.loads(Path('samples/manifest-riscv64.json').read_bytes())}
assert expected==actual,(actual,expected)
for name, (arch,size,digest) in actual.items():
 data=Path('samples/'+name+'.text').read_bytes()
 assert len(data)==size and hashlib.sha256(data).hexdigest()==digest
Path('evidence/extra.json').write_text(json.dumps(expected,sort_keys=True,indent=2)+'\n')
