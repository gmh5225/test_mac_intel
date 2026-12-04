from pathlib import Path
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from public_clients import link
from fixed_program import FixedProgram
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
def group(r,w,base,build,lib,ice,flags,save,m,cases):
    host=platform.machine();rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest();src=rd(r/'source.json');control=rd(r/'base-images.json')[host];ref=rd(r/'arm-inputs.json');foreign=rd(r/'previous-inputs.json');images={}
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    for tag in ('base','records'):
        if tag=='records':
            patch=r/'records.patch';assert sha(patch.read_bytes())==src[tag]['sha256'];run('git','-C',base,'apply','--index',patch);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==src[tag]['tree']
        objs={s:sha(sp.check_output(['ar','p',lib,s])) for s in get('ar','t',lib).splitlines()}
        if tag=='base':original=objs
        diff=sorted(s for s,h in objs.items() if original[s]!=h);assert objs.keys()==original.keys() and diff==(['ARMFormattedChar.c.o','ARMInstPrinter.c.o'] if tag=='records' and host=='x86_64' else []),(tag,diff)
        link(r,w,base,lib,flags,tag,save);images[tag]=dict(archive=sha(lib.read_bytes()),api=sha((w/('api-'+tag)).read_bytes()),changed=diff)
        if tag=='base':assert all(images[tag][k]==control[k] for k in ('archive','api'))
        run('clang','-shared','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
        solo=w/'arm-only'
        run('cmake','-G','Ninja','-S',base,'-B',solo,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_ARM_SUPPORT=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF')
        run('cmake','--build',solo,'--parallel','4','--target','capstone_static');arm,=solo.rglob('libcapstone.a')
        arm_objs={n:sha(sp.check_output(['ar','p',arm,n])) for n in get('ar','t',arm).splitlines()}
        if tag=='base':solo_orig=arm_objs
        delta=sorted(n for n in arm_objs if arm_objs[n]!=solo_orig[n]);assert delta==(['ARMInstPrinter.c.o'] if tag=='records' else [])
        exe=w/('solo-'+tag);run('clang++','-O3','-std=c++17','-I',base/'include',r/'split-timing.cpp',arm,'-lm','-o',exe);shutil.copy2(exe,w/(exe.name+'-copy'));images[tag].update(solo_archive=sha(arm.read_bytes()),solo=sha(exe.read_bytes()),solo_changed=delta)
        if tag=='base':assert all(images[tag][k]==control[k] for k in ('solo_archive','solo'))
        run('clang','-shared','-Wl,--whole-archive',arm,'-Wl,--no-whole-archive','-lm','-o',w/('solo-'+tag+'.so'))
        if tag=='records' and host=='x86_64':
            exe=w/'numbers';run('clang','-std=c11','-O2','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',r/'number-contract.c',lib,'-lm','-o',exe)
            z=list(map(int,get(exe).split()));assert z[0]==1052160 and z[1]>0;save('number-contract',z)
    save('images',images);test=w/'foreign-check';run('clang++','-std=c++17','-O2','-I',base/'include',r/'foreign-records.cpp','-ldl','-o',test)
    rows={};files={};checks={}
    for q in rd(r/'training.json'):
        arch=q['arch'];deb=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb);assert sha(deb.read_bytes())==q['package_sha256']==foreign[arch]['package']
        for cmd in (('ls','cat','cp') if arch=='arm' else ('ls',)):
            data=deb_binary(deb,cmd);sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text');raw=sec.data();address=sec['sh_addr'];key=arch+'-'+cmd
            if arch=='arm':assert sha(raw)==ref[cmd]['text'] and sha(data)==ref[cmd]['binary'] and address==ref[cmd]['address']
            if cmd=='ls':assert sha(raw)==foreign[arch]['text'] and sha(data)==foreign[arch]['binary']
            path=w/(key+'.text');path.write_bytes(raw);files[key]=('aarch64' if arch=='arm64' else arch,path,address);rows[key]=dict(text=sha(raw),binary=sha(data),bytes=len(raw),address=address)
            checks[key]=list(map(int,get(test,w/'base.so',w/'records.so',path,arch).split()));assert len(checks[key])==3 and min(checks[key])>0
            if arch=='arm':
                solo=list(map(int,get(test,w/'solo-base.so',w/'solo-records.so',path,arch).split()));assert solo==checks[key];checks['solo-'+key]=solo
        deb.unlink()
    for name in ('putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libmvec-amd64'):
        _,f,index,bits=cases[name+'/0'];addr,={int(line.split()[2])-int(line.split()[0]) for line in index.read_text().splitlines()};files[name]=('i386' if bits=='32' else 'amd64',f,addr)
        rows[name]=dict(text=sha(f.read_bytes()),bytes=f.stat().st_size,address=addr)
    assert len(files)==11 and len(checks)==10;save('inputs',rows);save('differential',checks)
    tags=['base','base-copy','records','records-copy'];fixed=FixedProgram(w,'api',save);os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});timings={}
    single=FixedProgram(w,'solo',save)
    files.update({'solo-'+k:v for k,v in list(files.items()) if k in ('arm-ls','arm-cat','arm-cp')})
    for key,(arch,path,addr) in files.items():
        current=single if key.startswith('solo-') else fixed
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
            timings[k]=dict(one=one[0][2:],expected=truth,reps=n,blocks=blocks);save('timings',timings)
    save('complete',dict(complete=True,isa=host,source=src,images=images,checks=checks,cases=len(timings)))

