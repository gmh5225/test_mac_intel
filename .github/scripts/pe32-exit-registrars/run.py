from pathlib import Path
import hashlib,json,os,re,subprocess as sp
r=Path(__file__).resolve().parent;p=Path('evidence');p.mkdir(exist_ok=True)
def sha(f):
    with f.open('rb') as stream:return hashlib.file_digest(stream,'sha256').hexdigest()
def invoke(args):
    result=sp.run(list(map(str,args)),text=True,stdout=sp.PIPE,stderr=sp.STDOUT)
    if result.returncode:raise RuntimeError((args,result.returncode,result.stdout))
    return result.stdout
source=r/'registrars.cpp';results={}
for name,opt in [('O0','/Od'),('O2','/O2')]:
    exe=p/('registrars-'+name+'.exe')
    cc=invoke(['cl.exe','/nologo','/std:c++17','/MD','/Gz',opt,'/W4','/EHsc',source,'/Fo'+str(p/(name+'.obj')),'/Fe'+str(exe)])
    (p/(name+'-compile.txt')).write_text(cc)
    imports=invoke(['dumpbin.exe','/nologo','/imports',exe]);(p/(name+'-imports.txt')).write_text(imports)
    modules={};module=None
    for line in imports.splitlines():
        cell=line.strip()
        if re.fullmatch(r'\S+\.dll',cell,re.I):module=cell.lower();continue
        f=cell.split()
        if module and f and f[-1] in ('_initialize_onexit_table','_register_onexit_function','_execute_onexit_table','_crt_atexit'):
            modules[f[-1]]=module
    assert len(modules)==4 and set(modules.values())<={'api-ms-win-crt-runtime-l1-1-0.dll','ucrtbase.dll'},modules
    raw=invoke([exe.resolve()]);(p/(name+'-stdout.txt')).write_text(raw)
    lines=raw.splitlines()
    assert len(lines)==5 and lines[0].startswith('provider=') and lines[2:]==['main-return','default-second','default-first'],lines
    numbers=re.fullmatch(r'registrations=(\d+) full=(\d+) room=(\d+) reverse=(\d+)',lines[1]);assert numbers
    total,full,room,reverse=map(int,numbers.groups());assert total==reverse==97 and full+room==total and full>=2 and room>0
    dll=Path(lines[0].removeprefix('provider='));assert dll.name.lower()=='ucrtbase.dll'
    # A 32-bit program can report the redirected system directory, while the runner Python is 64-bit.
    if dll.parent.name.lower()=='system32':dll=Path(os.environ['SystemRoot'])/'SysWOW64'/dll.name
    dll_header=dll.read_bytes();pe=int.from_bytes(dll_header[60:64],'little');assert dll_header[pe:pe+6]==b'PE\x00\x00\x4c\x01'
    results[name]=dict(exe=sha(exe),provider=sha(dll),imports=modules,registrations=total,full=full,room=room,reverse=reverse)
for f in p.glob('*.obj'):f.unlink()
record=dict(controller=os.environ['GITHUB_SHA'],arch=os.environ['VSCMD_ARG_TGT_ARCH'],compiler=os.environ['VCToolsVersion'],source=sha(source),profiles=results)
assert record['arch']=='x86'
(p/'result.json').write_text(json.dumps(record,indent=2)+'\n')
print(json.dumps(record))
