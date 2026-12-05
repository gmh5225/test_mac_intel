from pathlib import Path
import hashlib,json,platform,shutil,subprocess as sp,tempfile,resource
r=Path(__file__).resolve().parent;src=r.parent/'source';out=r.parent/'evidence';out.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes());m=rd(r/'source.json');v=rd(r/'vectors.json');sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest();w=Path(tempfile.mkdtemp());b=w/'build'
def save(k,val):(out/(k+'.json')).write_text(json.dumps(val,indent=2)+'\n')
def get(*a):return sp.check_output(a,text=True).strip()
try:
    assert get('git','-C',src,'rev-parse','HEAD')==m['base']['commit'] and sha(r/'inputs.inc')==v['inputs_sha256']
    for tag,node in m.items():
        if tag!='base':
            patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',src,'write-tree')==node['from_tree'];sp.run(['git','-C',src,'apply','--index',patch],check=True)
        assert get('git','-C',src,'write-tree')==node['tree']
        if tag=='base':sp.run(['cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCAPSTONE_ARCHITECTURE_DEFAULT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=OFF','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF'],check=True)
        sp.run(['cmake','--build',b,'--target','capstone_shared','--parallel','4'],check=True);lib,=[f for f in b.glob('libcapstone.so*') if not f.is_symlink() and f.is_file()];shutil.copyfile(lib,w/(tag+'.so'))
    sp.run(['clang++','-std=c++17','-O2','-I',src/'include',r/'corpus.cpp','-ldl','-o',w/'compare'],check=True)
    rows={}
    for tag in ('guard','safe'):
        for opt in ('0','1'):
            for a in range(32):
                q=sp.run([w/'compare',w/'base.so',w/(tag+'.so'),str(a),opt],capture_output=True,text=True,preexec_fn=lambda:resource.setrlimit(resource.RLIMIT_CORE,(0,0)))
                if q.returncode==0:
                    val=list(map(int,q.stdout.splitlines()[-1].split()[1:]))
                    if val[1]==0:continue
                else:val=[]
                rows[f'{tag}/{opt}/{a}']=dict(exit=q.returncode,counts=val,diagnostic=q.stderr.strip()[-1000:]);save('comparisons',rows)
    assert len(rows)==23*4,len(rows)
    save('complete',dict(complete=True,source=m,isa=platform.machine(),fixtures=v['fixtures']))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))

