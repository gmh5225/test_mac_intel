from pathlib import Path
import collections,hashlib,json,os,platform,shutil,subprocess as sp,tempfile
from hardware import probes
r=Path(__file__).resolve().parent;root=r.parent;src=root/'source';iced=root/'iced-source';ev=root/'evidence';ev.mkdir(exist_ok=True)
q=json.loads((r/'subjects.json').read_bytes())
def save(n,value):(ev/(n+'.json')).write_text(json.dumps(value,indent=2)+'\n')
def git(path,*a):return sp.check_output(['git','-C',path,*a],text=True).strip()
def run(*a,**kw):sp.run(a,check=True,**kw)
def pipe(prog,inp,out):
    with inp.open('rb') as i, out.open('wb') as o:run(*prog,stdin=i,stdout=o)
assert git(src,'rev-parse','HEAD')==q['base']['commit'] and git(iced,'rev-parse','HEAD')==q['iced']
w=Path(tempfile.mkdtemp())
try:
    save('hardware',probes(w))
    seeds={}
    for bits in (16,32,64):
        for p in sorted((iced/'src/UnitTests/Intel/Decoder').glob('DecoderTest*'+str(bits)+'.txt')):
            for row in p.read_text().splitlines():
                if not row.strip() or row.startswith('#'):continue
                raw=bytes.fromhex(row.split(',',1)[0])
                if 0<len(raw)<=15:seeds[(bits,raw.hex())]='iced'
        for lead in ('c4e3494a','c4e34d4a','c4e3494b','c4e34d4b','c4e3494c','c4e34d4c','c4e34968','c4e3c968','8fe848a2','8fe8c8a2','c4e34949','c4e3c949','c4e34d49','c4e3cd49','c4e34948','c4e3c948','c4e34d48','c4e3cd48'):
            for mr in ('d3','10','507f'):
                for x in range(256):seeds[(bits,lead+mr+f'{x:02x}')]='domain'
    words=list(seeds);inp=w/'input';inp.write_text(''.join(f'{b} {raw}\n' for b,raw in words))
    rust=w/'rust';rust.mkdir();shutil.copyfile(r/'oracle.rs',rust/'main.rs')
    (rust/'Cargo.toml').write_text('[package]\nname="is4-oracle"\nversion="0.1.0"\nedition="2021"\n[[bin]]\nname="check"\npath="main.rs"\n[dependencies]\niced-x86={path="'+str(iced/'src/rust/iced-x86')+'",default-features=false,features=["std","decoder","op_code_info","instr_info"]}\n')
    run('cargo','build','--release','--manifest-path',rust/'Cargo.toml')
    pipe([rust/'target/release/check'],inp,w/'oracle')
    oracle=[v.split() for v in (w/'oracle').read_text().lower().splitlines()];assert len(oracle)==len(words)
    req=w/'req';req.write_text(''.join(f'{bits} {v[1] if len(v)>1 else -1} {code}\n' for (bits,code),v in zip(words,oracle,strict=True)))
    save('inputs',dict(count=len(words),reg_fields=sum(len(a)>1 for a in oracle),digest=hashlib.sha256(req.read_bytes()).hexdigest()))
    build=w/'build';common=['-G','Ninja','-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF']
    run('cmake','-S',src,'-B',build,*common)
    for tag in ('base','metadata','select'):
        git(src,'restore','--source','HEAD','--staged','--worktree','--','.')
        if tag!='base':git(src,'apply','--index',r/(tag+'.patch'))
        assert git(src,'write-tree')==q[tag]['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4');lib,=build.rglob('libcapstone.a')
        run('clang++','-std=c++17','-O2','-I',src,'-I',src/'include',r/'records.cpp',lib,'-o',w/'records')
        run('clang','-O2','-I',src/'include',r/'unit.c',lib,'-o',w/'unit')
        unit=sp.run([w/'unit'],capture_output=True,text=True);save('unit-'+tag,dict(rc=unit.returncode,diagnostic=unit.stderr));assert (unit.returncode!=0 and 'byte=80' in unit.stderr) if tag!='select' else unit.returncode==0
        for api in ('bulk','iter','native'):
            for choice in (('raw','effective') if tag=='metadata' else ('raw',)):
                pipe([w/'records',api,choice],req,w/(tag+'-'+api+'-'+choice))
    reports={}
    for tag in ('select',):
        for api in ('bulk','iter','native'):
            original=(w/('metadata-'+api+'-raw')).read_text().splitlines()
            expected=(w/('metadata-'+api+'-effective')).read_text().splitlines()
            result=(w/(tag+'-'+api+'-raw')).read_text().splitlines()
            counts=collections.Counter();examples=[]
            for (bits,raw),truth,old,norm,new in zip(words,oracle,original,expected,result,strict=True):
                field=len(truth)>1
                if old!=new:counts['changed-'+str(bits)]+=1
                if field:
                    counts['iced-'+str(bits)]+=1
                    if new.split()[:3]!=[truth[0],truth[2],truth[3]]:
                        counts['iced-mismatch']+=1
                        if len(examples)<12:examples.append([bits,raw,truth,new])
                if new!=norm:
                    counts['full-record-mismatch']+=1
                    if len(examples)<12:examples.append([bits,raw,truth,old,norm,new])
            reports[tag+'/'+api]=dict(counts=counts,examples=examples)
    save('domain',reports)
    for panel in reports.values():
        z=panel['counts'];assert not panel['examples'] and z['changed-16']>1000 and z['changed-32']>1000 and z.get('changed-64',0)==0,panel
    save('complete',dict(complete=True,source=q,host=platform.machine(),platform=platform.system(),domain=reports))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))

