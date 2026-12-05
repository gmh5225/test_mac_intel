"""Verify every named image, both copies and the timing selector before building LLVM."""
from pathlib import Path
import hashlib,json,os,shutil,subprocess,tempfile
from fixed_program import FixedProgram
r=Path(__file__).resolve().parent
keys=tuple(json.loads((r/'source.json').read_bytes())['variants'])
with tempfile.TemporaryDirectory() as tmp:
    work=Path(tmp)
    cc=os.getenv('CC','cc')
    src=work/'test.c';src.write_text('int cs_disasm_iter(void) { return 0; }\nint main(void) { return cs_disasm_iter(); }\n')
    exe=work/'sample'
    subprocess.run([cc,'-g','-O0',src,'-o',exe],check=True)
    for stage in keys:
        data=exe.read_bytes()+stage.encode()
        for suffix in ('','-copy'):
            (work/('product-'+stage+suffix)).write_bytes(data)
    saved={}
    selector=FixedProgram(work,'product',lambda n,x:saved.update({n:x}),keys)
    for stage in reversed(keys):
        for suffix in ('','-copy'):
            path=selector.select(stage+suffix)
            assert path.stat().st_ino==selector.inode and path.read_bytes().startswith((work/('product-'+stage)).read_bytes())
    assert set(saved['fixed-path-product']['verified'])=={tag+suffix for tag in keys for suffix in ('','-copy')}
print('Timing selector preflight passed for',keys)

subprocess.run([__import__('sys').executable,'-B',r/'check-member.py'],check=True)
