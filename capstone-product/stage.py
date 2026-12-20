from pathlib import Path
import sys,os,shutil,json,hashlib
root=Path(os.environ["NW"])
b=Path(os.getenv("BUILD",root/"build-release"))
stage=Path(os.environ['WORKER_INPUT'])/sys.argv[1]
stage.mkdir(exist_ok=True)
linux=sys.platform=='linux'
assert json.loads((b/'neverd-build-receipt.json').read_bytes())['status']=='success'
files=['neverd-worker','libneverd'+('.so' if linux else '.dylib'),'neverd-gui' if linux else 'neverd-gui.app']
for name in files:
    f=b/'bin'/name
    if f.is_dir():shutil.copytree(f,stage/name,symlinks=True)
    else:shutil.copy2(f,stage/name)
if not (stage/'signature').exists() and (b/'bin/signature').exists():(stage/'signature').symlink_to(b/'bin/signature',target_is_directory=True)
for name in ['neverd-build-receipt.json','neverd-dependency-inputs.json']:
    shutil.copy2(b/name,Path(os.environ['WORKER_EVIDENCE'])/(stage.name+'-'+name))
print(stage,[(f.name,hashlib.sha256(f.read_bytes()).hexdigest()[:12])for f in stage.rglob('*')if f.is_file() and not f.is_symlink() and f.stat().st_size>1024**2])
