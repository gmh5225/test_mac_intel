from pathlib import Path
import hashlib,json,os,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent
src=r.parent/'source'
nd=r.parent/'neverd-config'
out=r.parent/'evidence';out.mkdir(exist_ok=True)
spec=json.loads((r/'combination.json').read_bytes())
def run(*args,**kw):return sp.check_output(args,text=True,**kw)
def save(name,data):(out/(name+'.json')).write_text(json.dumps(data,indent=2)+'\n')
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def git(*args):return run('git','-C',src,*args).strip()
assert git('rev-parse','HEAD')==spec['checkout'] and run('git','-C',nd,'rev-parse','HEAD').strip()==spec['neverd']
tmp=Path(tempfile.mkdtemp());results={};base=spec['checkout']
try:
    for scope in ('mixed','riscv','x86'):
        project=tmp/scope;project.mkdir()
        (project/'third_party').mkdir();(project/'third_party/capstone').symlink_to(src)
        (project/'cmake').mkdir();cm='cmake/NeverDCapstoneCompilerOptions.inc'
        shutil.copyfile(nd/cm,project/cm)
        if scope=='mixed':
            v=(nd/'CMakeLists.txt').read_text();recipe=v[v.index('# --- Capstone (our fork'):v.index('# --- NeverD CMake helpers')]
        else:
            recipe='\n'.join(('set(CAPSTONE_ARCHITECTURE_DEFAULT OFF CACHE BOOL "")','set(CAPSTONE_'+scope.upper()+'_SUPPORT ON CACHE BOOL "")','set(CAPSTONE_BUILD_CSTEST OFF CACHE BOOL "")','set(CAPSTONE_BUILD_CSTOOL OFF CACHE BOOL "")','set(CAPSTONE_BUILD_LEGACY_TESTS OFF CACHE BOOL "")','set(CAPSTONE_BUILD_STATIC_LIBS ON CACHE BOOL "")','set(CAPSTONE_BUILD_SHARED_LIBS ON CACHE BOOL "")','add_subdirectory(third_party/capstone)', ''))
        (project/'CMakeLists.txt').write_text('cmake_minimum_required(VERSION 3.22)\nproject(Verify LANGUAGES C CXX)\n'+recipe+'\nadd_executable(client reader.cpp retained.c)\ntarget_link_libraries(client PRIVATE capstone_static)\n')
        shutil.copyfile(r/'reader.cpp',project/'reader.cpp')
        (project/'retained.c').write_text(('#include "third_party/capstone/arch/X86/X86ScanAdapter.h"\n__attribute__((used)) static __typeof__(&X86_disasmIterText) const retain=X86_disasmIterText;\n') if scope=='mixed' else 'int verified_consumer;\n')
        b=project/'build';data={}
        tags=('base','x86','riscv','combined')
        for t in tags:
            run('git','-C',src,'restore','--source='+base,'--staged','--worktree','--','.')
            z=spec[t]
            if t!='base':
                p=r/(t+'.patch');assert sha(p)==z['patch_sha256']
                run('git','-C',src,'apply','--index',p)
            assert git('write-tree')==z['tree']
            run('cmake','-S',project,'-B',b,'-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
            targets=['client']+(['capstone_shared']if scope!='mixed'else[])
            run('cmake','--build',b,'--parallel','4','--target',*targets)
            objs={str(f.relative_to(b)):sha(f)for f in b.rglob('*.o')}
            lib,=b.rglob('libcapstone.a')
            cmd=json.loads((b/'compile_commands.json').read_bytes())
            selected=any('CAPSTONE_RISCV_SCAN_COMPRESSED_UPPER' in row['command']for row in cmd)
            expected=scope=='riscv' and os.environ['CC']=='clang' and os.uname().machine=='aarch64' and t in ('riscv','combined')
            assert selected==expected,(scope,t,selected,expected)
            data[t]=dict(objects=objs,archive=sha(lib),consumer=sha(b/'client'),selected=selected)
            if scope!='mixed':
                so,=b.rglob('libcapstone.so');data[t]['shared']=sha(so)
            if scope=='mixed':
                ns=run('nm','--defined-only',b/'client')
                assert ' X86_disasmIterText' in ns and ' Mips_getInstruction'in ns
            save('stages-'+scope,data)
        if scope=='riscv':
            assert data['base']==data['x86'] and data['riscv']==data['combined']
        else:
            assert data['base']==data['riscv'] and data['x86']==data['combined']
        deltas={t:sorted(n for n,k in data['base']['objects'].items()if data[t]['objects'][n]!=k) for t in tags}
        results[scope]=dict(deltas=deltas,objects=len(data['base']['objects']),binaries={t:{k:v for k,v in z.items()if k!='objects'}for t,z in data.items()})
    save('complete',dict(complete=True,spec=spec,compiler=run(os.environ['CC'],'--version'),machine=os.uname().machine,scopes=results))
finally:
    size=sum(f.stat().st_size for f in tmp.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(tmp);save('cleanup',dict(removed=not tmp.exists(),bytes=size))

