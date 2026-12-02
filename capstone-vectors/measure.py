from pathlib import Path
import hashlib,itertools,json,math,os,platform,random,shutil,statistics,subprocess as sp,sys,tempfile
r=Path(__file__).resolve().parent;p=r.parent
e=p/'evidence';e.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_text())
q=rd(r/'tree.json');m=rd(r/'experiment.json');dev=m['neverd'];base=p/'source';root=p/'neverd-config';ice=p/'iced-source'
def save(name,value):
    f=e/(name+'.json');temp=f.with_suffix('.tmp');temp.write_text(json.dumps(value,indent=2)+'\n');temp.replace(f)
def get(*args,**kwargs):return sp.check_output(args,text=True,**kwargs)
def run(*args,**kwargs):sp.run(args,check=True,**kwargs)
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def interval(values):
    x=sorted(values);n=len(x)
    def rank(q):
        return next(k for k in range(1,n+1) if 40*sum(math.comb(n,i)*k**i*(n-k)**(n-i) for i in range(n//2+1,n+1))>=q*n**n)-1
    return [statistics.median(x),x[rank(1)],x[rank(39)]]
w=Path(tempfile.mkdtemp());project=w/'project';build=w/'build';ad=w/'adapter'
try:
    assert get('git','-C',base,'rev-parse','HEAD').strip()==m['checkout_commit'] and get('git','-C',base,'write-tree').strip()==m['checkout_tree']
    assert get('git','-C',root,'rev-parse','HEAD').strip()==dev
    assert q==rd(r/'initial.json')['base'] and q['commit']==m['base_commit']
    assert get('git','-C',root,'rev-parse',dev+':third_party/capstone').strip()==m['checkout_commit']
    patch=r/'source-parent.patch';assert sha(patch)==m['source_patch_sha256']
    if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
    assert get('git','-C',base,'write-tree').strip()==q['tree']
    assert get('git','-C',ice,'rev-parse','HEAD').strip()==m['iced_revision']
    assert all(sha(r/f)==v for f,v in m['drivers'].items())
    stages=rd(r/'source.json'); released=stages['base'];candidate=stages['ppc']
    assert released['parent']==q['commit'] and sha(r/'narrow.patch')==released['sha256']
    run('git','-C',base,'apply','--index',r/'narrow.patch')
    assert get('git','-C',base,'write-tree').strip()==released['tree']
    (project/'third_party').mkdir(parents=True);(project/'third_party/capstone').symlink_to(base)
    (project/'cmake').mkdir();cm='cmake/NeverDCapstoneCompilerOptions.inc'
    (project/cm).write_bytes(sp.check_output(['git','-C',root,'show',dev+':'+cm]))
    v=get('git','-C',root,'show',dev+':CMakeLists.txt')
    (project/'CMakeLists.txt').write_text('cmake_minimum_required(VERSION 3.22)\nproject(Layers LANGUAGES C CXX)\n'+v[v.index('# --- Capstone (our fork'):v.index('# --- NeverD CMake helpers')])
    run('cmake','-G','Ninja','-S',project,'-B',build,'-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
    run('cmake','--build',build,'--target','capstone_static','--parallel','4');lib,=build.rglob('libcapstone.a')
    files={Path(c['file']).name for c in rd(build/'compile_commands.json')};assert {'MipsMapping.c','AArch64Mapping.c','ARMMapping.c','X86Sse64Output.c'}<=files and 'X86PublicOutput.c' not in files
    mixed_before=sha(lib)
    original=(base/'SStream.c').read_text()
    with (w/'original-numbers.inc').open('w') as f:
        f.write('#include "utils.h"\n')
        for name in ('printUInt32','printInt32'):
            lo=original.index('\nvoid '+name+'(')+1;end=original.index('\n}\n',lo)+3
            f.write(original[lo:end].replace('printUInt32','referencePrintUInt32').replace('printInt32','referencePrintInt32'))
    run('clang++','-std=c++17','-O2','-I',base/'include',r/'records.cpp','-ldl','-o',w/'records')
    from profile_corpus import deb_binary
    from elftools.elf.elffile import ELFFile
    import io
    item,=[i for i in rd(r/'training.json') if i['arch']=='ppc64el']
    deb=w/'coreutils.deb';run('curl','-fsSL','--retry','3','--max-time','120',item['url'],'-o',deb);assert sha(deb)==item['package_sha256']
    samples={};sources={}
    for app in ('ls','sort','cat'):
        raw=deb_binary(deb,app);ef=ELFFile(io.BytesIO(raw));sec=ef.get_section_by_name('.text');dest=w/(app+'.text');dest.write_bytes(sec.data())
        assert ef['e_machine']=='EM_PPC64' and ef.little_endian
        samples[app]=(dest,str(sec['sh_addr']));sources[app]=dict(binary=hashlib.sha256(raw).hexdigest(),text=sha(dest),bytes=dest.stat().st_size,address=sec['sh_addr'])
    deb.unlink();save('samples',dict(package=item,images=sources))
    args=['-DCMAKE_BUILD_TYPE=Release','-DCMAKE_POSITION_INDEPENDENT_CODE=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_PPC_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
    sections={};states={};records={};mixed={};objects={}
    for stage in ('base','ppc'):
        if stage=='ppc':
            assert sha(r/'ppc.patch')==candidate['sha256'] and candidate['parent']==released['commit']
            run('git','-C',base,'apply','--index',r/'ppc.patch');assert get('git','-C',base,'write-tree').strip()==candidate['tree']
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        mixed[stage]=sha(lib);assert mixed[stage]==mixed_before
        for cfg in ('full','diet'):
            b=w/('dedicated-'+cfg);diet=cfg=='diet'
            run('cmake','-G','Ninja','-S',base,'-B',b,*args,'-DCAPSTONE_BUILD_DIET='+('ON' if diet else 'OFF'))
            flags=rd(b/'compile_commands.json');assert all(('CAPSTONE_USE_DIRECT_INT32_OUTPUT' in cmd['command'])==(stage=='ppc') for cmd in flags)
            run('cmake','--build',b,'--target','capstone_static','--parallel','4')
            a,=b.rglob('libcapstone.a')
            sections[cfg+'/'+stage]=sha(a)
            objects[cfg+'/'+stage]={n:hashlib.sha256(sp.check_output(['ar','p',a,n])).hexdigest()for n in get('ar','t',a).splitlines()}
            so=w/(stage+'-'+cfg+'.so')
            run('clang','-shared','-Wl,-Bsymbolic','-Wl,--whole-archive',a,'-Wl,--no-whole-archive','-o',so)
            if stage=='ppc':
                flags=['-DCAPSTONE_USE_SYS_DYN_MEM','-DCAPSTONE_USE_DIRECT_INT32_OUTPUT']+(['-DCAPSTONE_DIET'] if diet else [])
                run('clang','-O2',*flags,'-I',base,'-I',base/'include','-I',w,r/'states.c',a,'-o',w/'states')
                states[cfg]=list(map(int,get(w/'states').split()));assert states[cfg][0]>=3_000_000 and (states[cfg][1]==0)==diet
                for app,(raw,_)in samples.items():
                    records[cfg+'/'+app]=list(map(int,get(w/'records',w/('base-'+cfg+'.so'),so,raw,'ppc').split()))
                    assert records[cfg+'/'+app][0]>500_000
            if not diet:
                exe=w/('foreign-'+stage);run('clang++','-O3','-std=c++17','-I',base/'include',r/'split-timing.cpp',a,'-no-pie','-o',exe);shutil.copyfile(exe,w/('foreign-'+stage+'-copy'))
    assert objects['diet/base']==objects['diet/ppc'] and sections['diet/base']==sections['diet/ppc']
    delta=[k for k,v in objects['full/base'].items() if objects['full/ppc'][k]!=v];assert delta==['PPCInstPrinter.c.o'],delta
    save('proof',dict(mixed=mixed,dedicated=sections,objects=delta,states=states,records=records,source=stages))
    from fixed_program import FixedProgram
    target=FixedProgram(w,'foreign',save);os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});times={}
    for app,(raw,address)in samples.items():
        for mode in range(3):
            tags=['base','base-copy','ppc','ppc-copy']
            def visit(tag,n):return list(map(int,get('setarch',platform.machine(),'-R',target.select(tag),'ppc64el',raw,str(mode),str(n),address).split()))
            first=visit('base',1);assert min(first[:3])>0
            n=max(1,math.ceil(14e6/first[0]));truth=visit('base',n)[2:];blocks=[];rng=random.Random(app+str(mode)+os.environ['GITHUB_RUN_ID']+os.environ.get('RUNNER_NAME',platform.node()))
            for _ in range(23):
                rng.shuffle(tags);block={}
                for tag in tags+tags[::-1]:
                    v=visit(tag,n);assert v[2:]==truth and min(v[:2])>0
                    x=block.setdefault(tag,[0,0]);x[0]+=v[0];x[1]+=v[1]
                blocks.append(block)
            times[app+'/'+str(mode)]=dict(reps=n,checksum=truth,blocks=blocks);save('timings',times)
    save('complete',dict(complete=True,isa=platform.machine(),rows=len(times),compiler=get('clang','--version'),cpu=get('lscpu')))
finally:
    total=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=total))

