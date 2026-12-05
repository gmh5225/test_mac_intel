from pathlib import Path
import hashlib,json,os,platform,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes());m=rd(r/'source.json');v=rd(r/'vectors.json');sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest();w=Path(tempfile.mkdtemp());b=w/'build'
def save(k,z):(ev/(k+'.json')).write_text(json.dumps(z,indent=2)+'\n')
def get(*a):return sp.check_output(a,text=True).strip()
try:
    assert get('git','-C',src,'rev-parse','HEAD')==m['base']['commit']
    assert sha(r/'inputs.inc')==v['inputs_sha256'] and all(sha(src/k)==val for k,val in v['files'].items())
    for tag,node in m.items():
        if tag!='base':
            assert sha(r/'context.patch')==node['patch'];sp.run(['git','-C',src,'apply','--index',r/'context.patch'],check=True)
        assert get('git','-C',src,'write-tree')==node['tree']
        if tag=='base':sp.run(['cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCAPSTONE_ARCHITECTURE_DEFAULT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=OFF','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF'],check=True)
        sp.run(['cmake','--build',b,'--target','capstone_shared','--parallel','4'],check=True);libs=[x for x in b.glob('libcapstone.so*') if x.is_file() and not x.is_symlink()];assert len(libs)==1,libs;shutil.copyfile(libs[0],w/(tag+'.so'))
    sp.run(['clang++','-std=c++17','-O2','-I',src/'include',r/'corpus.cpp','-ldl','-o',w/'compare'],check=True)
    # Report stdout and stderr on a mismatch so a single failing fixture can be replayed.
    row=sp.run([w/'compare',w/'base.so',w/'context.so'],text=True,capture_output=True);save('comparison',dict(exit=row.returncode,output=row.stdout,errors=row.stderr))
    print(row.stdout,row.stderr,flush=True);row.check_returncode();lines=row.stdout.splitlines();total=list(map(int,lines[-1].split()[1:]));by_arch={int(a):int(c) for a,c in (ln.split() for ln in lines[:-1])};assert len(by_arch)==len(v['architectures']) and sum(by_arch.values())==total[1] and total[0]==v['fixtures'] and total[2]>0 and total[3]>0
    save('complete',dict(complete=True,source=m,counts=total,by_arch=by_arch,isa=platform.machine(),inputs=v['inputs_sha256'],libraries={k:sha(w/(k+'.so')) for k in m}))
finally:
    amount=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=amount))

