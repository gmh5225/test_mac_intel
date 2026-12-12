from bisect import bisect_right
from collections import Counter
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from fixed_program import FixedProgram
from profile_dso import decode_snapshot
import hashlib,io,json,math,os,random,subprocess as sp

def check_public(r,w,base,cases,save,host):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
    rows={};files={};stages=['base','basealloc','previous','entry','entryalloc']
    def get(*args,**kw):return sp.check_output(args,text=True,**kw).strip()
    ref=rd(r/'previous-inputs.json')
    for q in rd(r/'training.json'):
        arch=q['arch']
        if arch not in ('arm64','ppc64el'):continue
        deb=w/(arch+'.deb');get('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb)
        assert sha(deb.read_bytes())==q['package_sha256']==ref[arch]['package']
        for cmd in ('ls','cat'):
            data=deb_binary(deb,cmd);sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text');raw=sec.data()
            if cmd=='ls':assert sha(raw)==ref[arch]['text'] and sha(data)==ref[arch]['binary']
            key=arch+'-'+cmd;path=w/(key+'.text');path.write_bytes(raw)
            files[key]=('aarch64' if arch=='arm64' else arch,path,sec['sh_addr'])
            rows[key]=dict(text=sha(raw),binary=sha(data),bytes=len(raw),address=sec['sh_addr'])
        deb.unlink()
    save('public-inputs',rows)
    symbols={};images={}
    for tag in stages:
        path=w/('api-'+tag)
        with path.open('rb') as f:
            elf=ELFFile(f)
            fs={s['st_value']:(s['st_size'],s.name) for s in elf.get_section_by_name('.symtab').iter_symbols() if s['st_info']['type']=='STT_FUNC' and s['st_size']}
            symbols[tag]=fs
            images[tag]={s.name:(s['sh_addr'],s.data()) for s in elf.iter_sections() if s['sh_flags'] & 2}
            index={}
            for a,(size,name) in fs.items():
                if name.startswith(('AArch64_','PPC_','cs_','MCInst_','SStream_','disasmIterOther')):
                    off=next(elf.address_offsets(a));f.seek(off);body=f.read(size)
                    index[name]=[a,size,sha(body)]
            save('functions-'+tag,index)
        save('open-'+tag,get('objdump','-d','--disassemble=cs_open',path))
    for tag in ('base','entry'):
        a,b=images[tag],images[tag+'alloc']
        assert a.keys()==b.keys() and symbols[tag]==symbols[tag+'alloc']
        diff={}
        for k,(pos,data) in a.items():
            addr,out=b[k]
            assert addr==pos and len(data)==len(out)
            if out==data or k=='.note.gnu.build-id':continue
            diff[k]=[(pos+j,x,y)for j,(x,y) in enumerate(zip(data,out))if x!=y]
        save('control-byte-diff-'+tag,diff)
        assert list(diff)==['.text'] and len(diff['.text'])<=4,diff
    del images
    tags=[t+c for t in stages for c in ('','-copy')];fixed=FixedProgram(w,'api',save,stages);timings={}
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    lib=w/'profile.so'
    get('clang','-O2','-fPIC','-shared',r/'profile-ip.c','-ldl','-o',lib)
    prof=w/'snap.txt'
    for profiling in (False,True):
     for key,(arch,path,addr) in files.items():
        for mode in ((2,) if key.endswith('ls') else (1,2,3)):
            def visit(tag,n,profile=False):
                env=['env','CS_PROFILE_OUT='+str(prof),'LD_PRELOAD='+str(lib)] if profile else []
                z=list(map(int,get('setarch',host,'-R',*env,fixed.select(tag),arch,path,str(mode),str(n),str(addr)).split()))
                assert len(z)==6 and min(z[:3])>0
                return z
            one=[visit(t,1) for t in tags];assert all(z[2:]==one[0][2:] for z in one)
            if not profiling:
                n=max(1,math.ceil(13e6/min(z[0] for z in one)));truth=visit('base',n)[2:]
                k=key+'/'+str(mode);rng=random.Random(k+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']);blocks=[]
                for _ in range(19):
                    rng.shuffle(tags);block={}
                    for t in tags+tags[::-1]:
                        z=visit(t,n);assert z[2:]==truth
                        v=block.setdefault(t,[0,0]);v[0]+=z[0];v[1]+=z[1]
                    blocks.append(block)
                timings[k]=dict(one=one[0][2:],expected=truth,reps=n,blocks=blocks);save('public-timings',timings)
                continue
            if key.endswith('cat') and mode==2:
                repeats=math.ceil(6e9/min(z[0] for z in one))
                for t in ('base','previous','entry'):
                    z=visit(t,repeats,True)
                    if t=='base':expect=z[2:]
                    assert z[2:]==expect
                    fs=symbols[t];positions=sorted(fs)
                    pcs,dsos=decode_snapshot(prof,fixed.path,positions,fs)
                    hits=Counter();bins=Counter()
                    for a in pcs:
                        i=bisect_right(positions,a)-1
                        start=positions[i];size,name=fs[start]
                        if i>=0 and a<start+size:
                            hits[name]+=1;bins[name+'+'+hex((a-start)//32*32)]+=1
                    save('profile-'+key+'-'+t,dict(ns=z[:2],records=z[2:],hits=hits.most_common(),bins=bins.most_common(180),dsos=dsos))
                    prof.unlink()
