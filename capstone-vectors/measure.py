from pathlib import Path
from collections import Counter
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp,tempfile
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from fixed_program import FixedProgram
r=Path(__file__).resolve().parent
s=r.parent/'source';e=r.parent/'evidence';e.mkdir(exist_ok=True)
rd=lambda p:json.loads(p.read_bytes());q=rd(r/'tree.json');isa=platform.machine()
def go(*args,**kw):sp.run(args,check=True,**kw)
def get(*args,**kw):return sp.check_output(args,text=True,**kw)
def digest(data):return hashlib.sha256(data).hexdigest()
def save(name,obj):
    path=e/(name+'.json');tmp=path.with_suffix('.tmp');tmp.write_text(json.dumps(obj,indent=2)+'\n');tmp.replace(path)
def switch(tag):
    go('git','-C',s,'restore','--source=HEAD','--staged','--worktree','--','.')
    if tag=='fixed':
        assert digest((r/'candidate.patch').read_bytes())==q['sha256']
        go('git','-C',s,'apply','--index',r/'candidate.patch')
        assert get('git','-C',s,'write-tree').strip()==q['tree']
w=Path(tempfile.mkdtemp());programs={};fields={};images={};measurements={};predicate={}
try:
    assert get('git','-C',s,'rev-parse','HEAD').strip()==q['parent']
    row,=[v for v in rd(r/'training.json')if v['arch']=='ppc64el']
    deb=w/'coreutils.deb'
    go('curl','--retry','3','--max-time','120','-fsSL',row['url'],'-o',deb)
    assert digest(deb.read_bytes())==row['package_sha256']
    for name in ('cat','ls','sort','cp'):
        orig=deb_binary(deb,name);elf=ELFFile(io.BytesIO(orig))
        assert elf.little_endian and elf.elfclass==64 and elf['e_machine']=='EM_PPC64'
        sec=elf.get_section_by_name('.text');data=sec.data()
        (w/(name+'.text')).write_bytes(data)
        programs[name]=dict(sha256=digest(data),original=digest(orig),bytes=len(data),address=sec['sh_addr'])
    deb.unlink();save('inputs',dict(package=row,programs=programs))
    go('clang++','-O3','-std=c++17','-I',s/'include','-c',r/'cpu-time.cpp','-o',w/'time.o')
    go('clang++','-O2','-std=c++17','-I',s/'include',r/'cpu-records.cpp','-ldl','-o',w/'records')
    (w/'counter.c').write_text('unsigned long long stream_census[9];\n')
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    for recipe,enabled in [('dedicated',['PPC']),('mixed',['AARCH64','ARM','PPC','MIPS','RISCV','X86'])]:
        b=w/recipe;b.mkdir()
        switch('fixed');unit=w/'feature_mode.c';unit.write_bytes((s/'tests/unit/feature_mode.c').read_bytes())
        imgs=images[recipe]={};hashes={}
        for tag in ('base','fixed'):
            switch(tag)
            if tag=='base':
                go('cmake','-G','Ninja','-S',s,'-B',b,'-DCMAKE_BUILD_TYPE=Release',
                    '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_STATIC_LIBS=ON',
                    '-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF',
                    '-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF',
                    *['-DCAPSTONE_'+f+'_SUPPORT=ON'for f in enabled])
            go('cmake','--build',b,'--target','capstone_static','--parallel','4')
            lib,=b.rglob('libcapstone.a')
            exe=b/('program-'+tag);go('clang++',w/'time.o',lib,'-lm','-no-pie','-o',exe)
            shutil.copyfile(exe,b/('program-'+tag+'-copy'))
            go('clang','-I',s/'include',unit,lib,'-lm','-o',b/'feature_mode')
            go(b/'feature_mode')
            go('clang','-O2','-I',s,'-I',s/'include',r/'predicates.c',lib,'-lm','-o',b/'predicates')
            with (b/'predicate.bits').open('wb')as out:go(b/'predicates',stdout=out)
            bits=(b/'predicate.bits').read_bytes();assert len(bits)==2*65536*114//8
            hashes[tag]=digest(bits);(b/'predicate.bits').unlink()
            go('clang','-shared','-fPIC',w/'counter.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',b/(tag+'.so'))
            names=get('ar','t',lib).splitlines()
            assert len(set(names))==len(names) and 'PPCMapping.c.o' in names,names
            members={name:digest(sp.check_output(['ar','p',lib,name])) for name in names}
            addrs=[v for v in get('nm','-S',exe).splitlines()if v.endswith(' PPC_getFeatureBits')]
            assert len(addrs)==1,addrs
            ss=s/'arch/PowerPC/PPCMapping.c'
            assert ('return PPC_featureInMode(mode, feature);' in ss.read_text())==(tag=='fixed')
            imgs[tag]=dict(archive=digest(lib.read_bytes()),source=digest(ss.read_bytes()),exe=digest(exe.read_bytes()),feature_symbol=addrs[0],objects=members)
            imgs[tag]['relocs']={name:[line for line in get('objdump','-r',next(b.rglob(name))).splitlines() if 'PPC_getFeatureBits' in line] for name in ('PPCDisassembler.c.o','PPCInstPrinter.c.o')}
            save('images',images);save('predicate-'+recipe,hashes)
        assert hashes['base']==hashes['fixed']
        predicate[recipe]=dict(decisions=2*65536*114,hashes=hashes)
        assert imgs['base']['objects'].keys()==imgs['fixed']['objects'].keys()
        changed=[k for k,v in imgs['base']['objects'].items() if imgs['fixed']['objects'][k]!=v]
        assert imgs['base']['source']!=imgs['fixed']['source']
        if recipe=='dedicated':
            assert {'PPCInstPrinter.c.o','PPCDisassembler.c.o'}<=set(changed)<={'PPCMapping.c.o','PPCInstPrinter.c.o','PPCDisassembler.c.o'},changed
        else:
            assert set(changed)<={'PPCMapping.c.o'},changed
        for stage in ('base','fixed'):
            parts={}
            for object_name in ('PPCDisassembler.c.o','PPCInstPrinter.c.o'):
                obj=next(b.rglob(object_name))
                # Collect relocations from the actual linked archive member of each stage.
                parts[object_name]=sum('PPC_getFeatureBits' in ln for ln in imgs[stage]['relocs'][object_name])
            imgs[stage]['feature_calls']=parts
        if recipe=='dedicated':
            assert all(imgs['fixed']['feature_calls'][k]<imgs['base']['feature_calls'][k] for k in imgs['base']['feature_calls']),imgs['fixed']['feature_calls']
        else:
            assert imgs['fixed']['feature_calls']==imgs['base']['feature_calls']
        identical=not changed
        assert identical==(imgs['base']['archive']==imgs['fixed']['archive'])==(imgs['base']['exe']==imgs['fixed']['exe'])
        save('compiler-'+recipe,dict(command=os.environ['CC'],version=get(os.environ['CC'],'--version'),identical=identical,changed=changed))
        save('images',images);save('feature-decisions',predicate)
        for name,p in programs.items():
            for mode in (0,512,1024,2048,4096,8192,512|4096,1024|8192):
                for detail in (0,1):
                    rejects=name=='cat' and not mode and not detail
                    env=dict(os.environ,**({'PPC_REJECTS':str(b/'rejects')}if rejects else {}))
                    vals=list(map(int,get(w/'records',b/'base.so',b/'fixed.so',w/(name+'.text'),'ppc64el',str(p['address']),str(detail),str(mode),env=env).split()))
                    assert len(vals)==11 and vals[0]>0 and not any(vals[2:])
                    fields[f'{recipe}/{name}/{mode}/{detail}']=vals[:2]
                    if rejects:
                        entries=(b/'rejects').read_text().splitlines()
                        assert len(entries)==vals[1]
                        save('rejected-'+recipe,dict(counts=Counter(line.split()[1]for line in entries),offsets=entries))
        save('record-compare',fields)
        if identical:continue
        selected=FixedProgram(b,'program',lambda n,z:save(recipe+'-'+n,z))
        for name,p in programs.items():
            for mode in (0,1024,4096):
                for output in (0,1,2):
                    key=f'{recipe}/{name}/{mode}/{output}'
                    def invoke(tag,n):
                        exe=selected.select(tag)
                        return list(map(int,get('setarch',isa,'-R',exe,'ppc64el',w/(name+'.text'),str(output),str(n),str(p['address']),str(mode)).split()))
                    n=max(1,round(15_000_000/min(invoke(t,1)[0]for t in ('base','fixed'))))
                    expected=invoke('base',n)[2:];assert expected[:2]==[n*v for v in fields[f'{recipe}/{name}/{mode}/0']]
                    rng=random.Random('power-generation/'+key);blocks=[]
                    for i in range(17):
                        order=['base','base-copy','fixed','fixed-copy'];rng.shuffle(order);block={}
                        for tag in order+order[::-1]:
                            v=invoke(tag,n);assert len(v)==6 and v[2:]==expected and min(v[:2])>0
                            pair=block.setdefault(tag,[0,0]);pair[0]+=v[0];pair[1]+=v[1]
                        blocks.append(block)
                    measurements[key]=dict(repetitions=n,cycles=blocks,checks=expected);save('times',measurements)
    count=sum(36 for k in images if images[k]['base']['exe']!=images[k]['fixed']['exe'])
    assert len(fields)==128 and len(measurements)==count
    save('times',measurements)
    save('complete',dict(complete=True,source=q,host=isa,cpu=get('lscpu'),workloads=len(measurements)))
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file()and not f.is_symlink())
    shutil.rmtree(w);save('cleanup',dict(bytes=n,removed=not w.exists()))

