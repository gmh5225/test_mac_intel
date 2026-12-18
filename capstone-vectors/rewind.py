from pathlib import Path
import subprocess as sp,json,hashlib
root=Path(__file__).resolve().parent
src=root.parent/'source'
def tree():return sp.check_output(['git','-C',src,'write-tree'],text=True).strip()
for tag,node in reversed(list(json.loads((root/'source.json').read_bytes()).items())):
    patch=root/(tag+'.patch')
    assert tree()==node['tree'] and hashlib.sha256(patch.read_bytes()).hexdigest()==node['sha256']
    if patch.stat().st_size:sp.run(['git','-C',src,'apply','--index','--reverse',patch],check=True)
    assert tree()==node['from_tree']
assert tree()==sp.check_output(['git','-C',src,'rev-parse','HEAD^{tree}'],text=True).strip()
