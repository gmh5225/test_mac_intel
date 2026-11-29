from pathlib import Path
import hashlib,json,os,platform,shlex,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;root=r.parent;cs=root/'source';nd=root/'neverd-config';e=root/'evidence';e.mkdir(exist_ok=True);q=json.loads((r/'subjects.json').read_bytes())
w=Path(tempfile.mkdtemp());src=w/'project';b=w/'build'
def get(*a,cwd=None):return sp.check_output(a,text=True,cwd=cwd).strip()
def run(*a,cwd=None):sp.run(a,cwd=cwd,check=True)
def save(n,v):(e/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
try:
    (src/'third_party').mkdir(parents=True);(src/'third_party/capstone').symlink_to(cs);(src/'cmake').mkdir()
    copy='cmake/NeverDCapstoneCompilerOptions.inc';shutil.copyfile(nd/copy,src/copy)
    v=(nd/'CMakeLists.txt').read_text();(src/'CMakeLists.txt').write_text('cmake_minimum_required(VERSION 3.22)\nproject(Decoder LANGUAGES C CXX)\n'+v[v.index('# --- Capstone (our fork'):v.index('# --- NeverD CMake helpers')]);rows={}
    for tag,spec in q.items():
        run('git','-C',cs,'restore','--source=HEAD','--staged','--worktree','--','.')
        patch=r/(tag+'.patch');assert hashlib.sha256(patch.read_bytes()).hexdigest()==spec['sha256'];run('git','-C',cs,'apply','--index',patch)
        assert get('git','-C',cs,'write-tree')==spec['tree']
        run('cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
        row,=[a for a in json.loads((b/'compile_commands.json').read_bytes()) if Path(a['file']).name=='PPCDisassembler.c']
        args=shlex.split(row['command']);dest=w/'inspect.o';args[args.index('-o')+1]=str(dest);run(*args,cwd=row['directory'])
        syms={}
        for line in get('readelf','-sW',dest).splitlines():
            rec=line.split()
            if len(rec)==8 and rec[3]=='FUNC' and rec[6]!='UND':syms[rec[7]]=[int(rec[1],16),int(rec[2],0)]
        assert 'getInstruction' in syms and 'PPC_LLVM_getInstruction' in syms
        sections=get('readelf','-SW',dest);(e/(tag+'-assembly.txt')).write_text(get('objdump','-dr','--disassemble=getInstruction',dest)+'\n')
        rows[tag]=dict(sha=hashlib.sha256(dest.read_bytes()).hexdigest(),symbols=syms,sections=sections,command=row['command'])
    assert all(set(row['symbols'])==set(rows['shipping']['symbols']) for row in rows.values())
    save('complete',dict(complete=True,source=q,host=platform.machine(),compiler=get('clang','--version'),rows=rows))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))

