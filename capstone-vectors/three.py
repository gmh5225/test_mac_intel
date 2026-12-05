from pathlib import Path
import hashlib,json,math,os,platform,random,shlex,shutil,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*a,**kw):sp.run(a,check=True,**kw)
    def get(*a):return sp.check_output(a,text=True).strip()
    spec=rd(r/'source.json');known=rd(r/'known-images.json');img={};counts={};verified={}
    names=('cpython-pe32','libssl3t64-i386','jpeg-avx2-i386','libmvec-amd64','putty-64-0.85')
    data={k:cases[k+'/0'] for k in names if k+'/0' in cases}
    if 'cpython-pe32' not in data:
        import io,struct,zipfile
        ref=rd(r/'extensions.json');raw=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url']]);assert hashlib.sha256(raw).hexdigest()==ref['package']
        q=ref['modules']['python312.dll']
        with zipfile.ZipFile(io.BytesIO(raw)) as zp:member=zp.read('python312.dll')
        assert hashlib.sha256(member).hexdigest()==q['file_sha256'];pe=struct.unpack_from('<I',member,60)[0];n=struct.unpack_from('<H',member,pe+6)[0];beg=pe+24+struct.unpack_from('<H',member,pe+20)[0];ent,=[k for k in range(beg,beg+n*40,40) if member[k:k+8].rstrip(bytes(1))==b'.text'];size,_,_,at=struct.unpack_from('<IIII',member,ent+8);f=w/'whole-python312.text';f.write_bytes(member[at:at+size]);assert sha(f)==q['text_sha256'] and size==q['bytes'];ix=w/'whole-python312.tsv';ix.write_text('0 %d %d'%(size,q['base'])+chr(10));assert ix.read_bytes().splitlines()==[b'0 %d %d'%(size,q['base'])];data['cpython-pe32']=(0,f,ix,'32')
    assert set(data)==set(names),data.keys()
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'controlled-driver.cpp','-o',w/'controlled-driver.o')
    control=w/'measured.c';control.write_text('int measured_route(unsigned long h,int force){(void)h;(void)force;return 0;}')
    run('clang','-O2','-c',control,'-o',w/'control.o')
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        objs={s:hashlib.sha256(sp.check_output(['ar','p',lib,s])).hexdigest() for s in get('ar','t',lib).splitlines()}
        if tag=='entry':reference=objs
        if tag=='records':
            changed=sorted(s for s in objs if objs[s]!=reference.get(s))
            assert changed==['X86DisassemblerDecoder.c.o'],changed
        target=w/('score-'+tag);run('clang++',w/'controlled-driver.o',w/'control.o',lib,ice_lib,*flags,'-o',target);shutil.copyfile(target,w/(target.name+'-copy'))
        if tag!='base':
            run('clang','-O2','-I',base/'include','-c',r/'count-packed.c','-o',w/'count.o')
            run('clang++',w/'controlled-driver.o',w/'control.o',w/'count.o',lib,ice_lib,*flags,'-Wl,--wrap,X86_readPackedScanRecord','-o',w/('count-'+tag))
    from firmware_inputs import firmware
    bios,spans,report=firmware(w,spec)
    ref=rd(r/'firmware-reference.json')
    assert all(report[k]==ref[k] for k in ('source','extents','code_bytes','code_sha256','extent_sha256','records')),(report,ref)
    data['seabios16']=(0,bios,spans,'16');save('firmware',report)
    trace={}
    for key,(_,f,idx,bits) in data.items():
        detail={}
        for tag in ('entry','records'):
            result=sp.run([w/('count-'+tag),'capstone','0','1',f,idx,str(bits)],check=True,text=True,capture_output=True)
            v=list(map(int,result.stdout.split()));assert len(v)==6
            detail[tag]=dict(calls=int(result.stderr.strip()),rows=v[2:])
        assert detail['entry']['rows']==detail['records']['rows']
        assert detail['entry']['calls']>0
        if bits=='16':
            assert detail['records']['calls']==0 and detail['entry']['calls']==2*sum(detail['entry']['rows'][:2]),(key,detail)
        else:
            assert detail['entry']['calls']==detail['records']['calls']
        trace[key]=detail
    save('packed-reader-edges',trace)
    isa=platform.machine();os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});fixed=FixedProgram(w,'score',save);timings={}
    for key,(_,f,idx,bits) in data.items():
        for mode in (0,):
            labels=[(tag,eng,copy) for tag in ('base','entry','records') for eng in ('capstone','private','iced','fast') if eng!='fast' or mode for copy in ('','-copy')]
            def pick(t,n):
                tag,eng,copy=t;v=list(map(int,get('setarch',isa,'-R',fixed.select(tag+copy),eng,str(mode),str(n),f,idx,str(bits)).split()));assert len(v)==6 and min(v[:2])>0;return v
            first={t:pick(t,1) for t in labels};domain=first[labels[0]][2:5];assert all(v[2:5]==domain for v in first.values()),(key,mode,domain)
            reps=max(1,math.ceil(5e6/min(v[0] for v in first.values())));truth={t:pick(t,reps)[2:] for t in labels}
            for t,q in truth.items():
                assert q==truth[('entry',t[1],'')] and (t[1]!='generic' or q==truth[('entry','capstone','')])
            blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key+str(mode))
            for _ in range(15):
                rng.shuffle(labels);z={}
                for t in labels+labels[::-1]:
                    v=pick(t,reps);assert v[2:]==truth[t];slot=z.setdefault(t[0]+'/'+t[1]+t[2],[0,0]);slot[0]+=v[0];slot[1]+=v[1]
                blocks.append(z)
            timings[key+'/'+str(mode)]=dict(reps=reps,blocks=blocks);save('timings',timings)
    save('complete',dict(complete=True,source=spec,changed=changed,workloads=len(timings),iced=m['iced_revision']))
