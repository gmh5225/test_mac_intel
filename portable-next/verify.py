from pathlib import Path
import gzip,hashlib,json,math,os,platform,random,shutil,subprocess as sp,tempfile
import corpus
from fixed_program import FixedProgram
r=Path(__file__).resolve().parent;src=r.parent/'source';out=r.parent/'evidence';out.mkdir(exist_ok=True)
def save(n,v):(out/(n+'.json')).write_text(json.dumps(v,indent=2)+'\n')
def sha(raw):return hashlib.sha256(raw).hexdigest()
def get(*a):return sp.check_output(a,text=True).strip()
def run(*a):sp.run(a,check=True)
srcs=json.loads((r/'matrix-stages.json').read_bytes());entries=json.loads((r/'kernels.json').read_bytes())['kernels']
arch=platform.machine();assert arch in ('aarch64','x86_64')
w=Path(tempfile.mkdtemp(dir=os.environ['RUNNER_TEMP']));digest=None
try:
    b=w/'build';paths={}
    for name,q in entries.items():
        path=w/name;raw=gzip.decompress((r/(name+'.text.gz')).read_bytes());assert len(raw)==q['size'] and sha(raw)==q['text_sha256'];path.write_bytes(raw);paths[name]=path
    gnu=json.loads((r/'gnu-input.json').read_bytes());package=w/'arm.deb'
    run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','180',gnu['url'],'-o',package)
    assert sha(package.read_bytes())==gnu['package_sha256']
    raw=corpus.elf_text(corpus.deb_binary(package,'ls'));assert sha(raw)==gnu['text_sha256']
    path=w/'arm64-ls';path.write_bytes(raw);paths['arm64-ls']=path
    images={};records={};members={}
    for stage,target in [('base','base'),('miss','stack'),('classified','token')]:
        node=srcs[target];run('git','-C',src,'read-tree','--reset','-u',srcs['base']['commit'])
        if stage!='base':
            patch=r/(target+'.patch');assert sha(patch.read_bytes())==node['sha256'];run('git','-C',src,'apply','--index',patch)
        assert get('git','-C',src,'write-tree')==node['tree']
        run('cmake','-G','Ninja','-S',src,'-B',b,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_AARCH64_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=ON','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF')
        run('cmake','--build',b,'--parallel','4','--target','capstone_static','aarch64_postprocess','aarch64_scan')
        tests=get('ctest','--test-dir',b,'--output-on-failure','-R','^unit_(aarch64_postprocess|aarch64_scan)$');assert '100% tests passed' in tests and 'out of 2' in tests
        lib=b/'libcapstone.a';obj={n:sha(sp.check_output(['ar','p',lib,n])) for n in get('ar','t',lib).splitlines()};members[stage]=obj;delta=sorted(k for k in members['base'] if obj.get(k)!=members['base'][k]);assert obj.keys()==members['base'].keys() and delta==([] if stage=='base' else ['AArch64InstPrinter.c.o']),delta
        prog=w/('kernels-'+stage);run('clang','-std=gnu11','-O3','-I',src/'include',r/'tile-records.c',lib,'-lm','-o',prog);shutil.copyfile(prog,w/(prog.name+'-copy'))
        images[stage]={'changed_members':delta,'program':sha(prog.read_bytes()),'library':sha(lib.read_bytes()),'tests':tests}
        rows=records[stage]={}
        for name,path in paths.items():
            for mode in (0,1,2):
                if name=='arm64-ls':
                    row=get(prog,'timed',str(mode),'0','1','0',path,'-').split()[2:]
                else:
                    rawfile=w/'check.raw';row=get(prog,'check',str(mode),'0','1','0',path,rawfile).split()[2:]+[sha(rawfile.read_bytes())];rawfile.unlink()
                rows[name+'/'+str(mode)]=row
        assert rows==records['base']
    save('images',images);save('records',records)
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});fixed=FixedProgram(w,'kernels',save)
    def visit(tag,path,mode,reps):
        return list(map(int,get('setarch',arch,'-R',fixed.select(tag),'timed',str(mode),'0',str(reps),'0',path,'-').split()))
    scores={}
    for name,path in paths.items():
        for mode in (0,1,2):
            key=name+'/'+str(mode);one=visit('base',path,mode,1);assert one[2]+one[3]==path.stat().st_size//4 and len(one)==10
            reps=max(1,math.ceil(8e6/min(one[:2])));truth=visit('base',path,mode,reps)[2:];tags=[tag+s for tag in images for s in ('','-copy')];rng=random.Random(key+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID']);blocks=[]
            for _ in range(19):
                rng.shuffle(tags);blk={}
                for tag in tags+tags[::-1]:
                    row=visit(tag,path,mode,reps);assert row[2:]==truth and min(row[:2])>0;total=blk.setdefault(tag,[0,0]);total[0]+=row[0];total[1]+=row[1]
                blocks.append(blk)
            scores[key]=dict(blocks=blocks,reps=reps,output=one[2:]);save('timings',scores)
    save('complete',dict(complete=True,host=arch,stages=srcs,inputs={name:sha(path.read_bytes()) for name,path in paths.items()},images=images,samples=len(paths),timed=len(scores)))
finally:
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=size))

