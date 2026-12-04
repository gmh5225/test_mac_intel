from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from fixed_program import FixedProgram
import hashlib,io,json,math,os,random,subprocess as sp
def measure(r,w,base,save,host):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
    ref=rd(r/'arm-inputs.json');foreign=rd(r/'previous-inputs.json')
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    test=w/'foreign-check';run('clang++','-std=c++17','-O2','-I',base/'include',r/'foreign-records.cpp','-ldl','-o',test)
    rows={};files={};checks={}
    for q in rd(r/'training.json'):
        if q['arch']!='ppc64el':continue
        arch=q['arch'];deb=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb);assert sha(deb.read_bytes())==q['package_sha256']==foreign[arch]['package']
        for cmd in ('ls','cat','cp','sort','du','wc','date'):
            data=deb_binary(deb,cmd);sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text');raw=sec.data();address=sec['sh_addr'];key=arch+'-'+cmd
            if arch=='arm':assert sha(raw)==ref[cmd]['text'] and sha(data)==ref[cmd]['binary'] and address==ref[cmd]['address']
            if cmd=='ls':assert sha(raw)==foreign[arch]['text'] and sha(data)==foreign[arch]['binary']
            path=w/(key+'.text');path.write_bytes(raw);files[key]=('aarch64' if arch=='arm64' else arch,path,address);rows[key]=dict(text=sha(raw),binary=sha(data),bytes=len(raw),address=address)
            checks[key]={}
            for t in ('entry','records'):
                values=list(map(int,get(test,w/'base.so',w/(t+'.so'),path,arch).split()));assert len(values)==3 and min(values)>0
                checks[key][t]=values
            assert checks[key]['entry']==checks[key]['records']
        deb.unlink()
    assert len(files)==len(checks)==7;save('inputs',rows);save('records',checks)
    tags=['base','base-copy','entry','entry-copy','records','records-copy'];fixed=FixedProgram(w,'api',save);timings={}
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for key,(arch,path,addr) in files.items():
        current=fixed
        for mode in range(3):
            def visit(tag,n):
                z=list(map(int,get('setarch',host,'-R',current.select(tag),arch,path,str(mode),str(n),str(addr)).split()));assert len(z)==6 and min(z[:3])>0;return z
            one=[visit(t,1) for t in tags];assert all(z[2:]==one[0][2:] for z in one);n=max(1,math.ceil(10e6/min(z[0] for z in one)));truth=visit('base',n)[2:]
            k=key+'/'+str(mode);rng=random.Random(k+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']);blocks=[]
            for _ in range(19):
                rng.shuffle(tags);block={}
                for t in tags+tags[::-1]:
                    z=visit(t,n);assert z[2:]==truth
                    v=block.setdefault(t,[0,0]);v[0]+=z[0];v[1]+=z[1]
                blocks.append(block)
            timings[k]=dict(one=one[0][2:],expected=truth,reps=n,blocks=blocks);save('public-timings',timings)
