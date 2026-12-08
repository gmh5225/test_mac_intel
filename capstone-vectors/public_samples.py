from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from fixed_program import FixedProgram
import hashlib,io,json,math,os,random,subprocess as sp
def check_public(r,w,base,cases,save,host):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
    ref=rd(r/'arm-inputs.json');foreign=rd(r/'previous-inputs.json')
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    test=w/'foreign-check';run('clang++','-std=c++17','-O2','-I',base/'include',r/'foreign-records.cpp','-ldl','-o',test)
    rows={};files={};checks={}
    for q in rd(r/'training.json'):
        arch=q['arch'];deb=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb);assert sha(deb.read_bytes())==q['package_sha256']==foreign[arch]['package']
        for cmd in (('ls','cat','cp') if arch in ('arm','arm64','riscv64','ppc64el','mips64el') else ('ls',)):
            data=deb_binary(deb,cmd);sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text');raw=sec.data();address=sec['sh_addr'];key=arch+'-'+cmd
            if arch=='arm':assert sha(raw)==ref[cmd]['text'] and sha(data)==ref[cmd]['binary'] and address==ref[cmd]['address']
            if cmd=='ls':assert sha(raw)==foreign[arch]['text'] and sha(data)==foreign[arch]['binary']
            path=w/(key+'.text');path.write_bytes(raw);files[key]=('aarch64' if arch=='arm64' else arch,path,address);rows[key]=dict(text=sha(raw),binary=sha(data),bytes=len(raw),address=address)
            checks[key]={}
            for t in ('entry',):
                values=list(map(int,get(test,w/'base.so',w/(t+'.so'),path,arch).split()));assert len(values)==3 and min(values)>0
                checks[key][t]=values
            assert checks[key]['entry'][0] > 0
        deb.unlink()
    for name in ('putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libmvec-amd64'):
        _,f,index,bits=cases[name+'/0'];addr,={int(line.split()[2])-int(line.split()[0]) for line in index.read_text().splitlines()};files[name]=('i386' if bits=='32' else 'amd64',f,addr)
        rows[name]=dict(text=sha(f.read_bytes()),bytes=f.stat().st_size,address=addr)
    assert len(files)==19 and len(checks)==15
    save('public-records',checks);save('public-inputs',rows)
    exe=w/'riscv-domain';run('clang++','-std=c++17','-O2','-I',base/'include',r/'riscv-domain.cpp','-ldl','-o',exe);domain={}
    for tag in ('entry',):
        values=list(map(int,get(exe,w/'base.so',w/(tag+'.so'),files['riscv64-ls'][1],'riscv64').split()))
        assert len(values)==3 and values[0]>8000000 and min(values)>0
        domain[tag]=values
    save('riscv-domain',domain)
    stages=['base','entry'];tags=[t+c for t in stages for c in ('','-copy')];fixed=FixedProgram(w,'api',save,stages);timings={}
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for key,(arch,path,addr) in files.items():
        current=fixed
        for mode in range(4 if arch in ('ppc64el','mips64el','riscv64') else 3):
            def visit(tag,n):
                z=list(map(int,get('setarch',host,'-R',current.select(tag),arch,path,str(mode),str(n),str(addr)).split()));assert len(z)==6 and min(z[:3])>0;return z
            one={t:visit(t,1) for t in tags}
            allow_access_change = arch == 'amd64' and key == 'libmvec-amd64' and mode == 2
            assert all(z[2:5]==one['base'][2:5] for z in one.values())
            assert all(one[t][2:]==one[t+'-copy'][2:] for t in stages), (key, mode, one)
            assert allow_access_change or all(z[2:]==one['base'][2:] for z in one.values())
            n=max(1,math.ceil(10e6/min(z[0] for z in one.values())))
            truth={t:visit(t,n)[2:] for t in stages}
            assert truth['base'][:3]==truth['entry'][:3]
            k=key+'/'+str(mode);rng=random.Random(k+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']);blocks=[]
            for _ in range(19):
                rng.shuffle(tags);block={}
                for t in tags+tags[::-1]:
                    z=visit(t,n);assert z[2:]==truth[t.removesuffix('-copy')]
                    v=block.setdefault(t,[0,0]);v[0]+=z[0];v[1]+=z[1]
                blocks.append(block)
            timings[k]=dict(one=one['base'][2:],expected=truth,reps=n,blocks=blocks);save('public-timings',timings)
