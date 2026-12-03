from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,statistics,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def run(*args):sp.run(args,check=True)
    def get(*args,env=None):return sp.check_output(args,text=True,env=env).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    src=json.loads((r/'source.json').read_bytes());p=w/'x86-build';images={};objects={};selected='combined';stages=('base',selected)
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    mixed_lib=lib
    mixed_images={}
    for stage in stages:
        if stage=='base':baseline_tree=get('git','-C',base,'write-tree')
        else:
            get('git','-C',base,'read-tree','--reset','-u',baseline_tree)
            f=r/(stage+'.patch');assert sha(f)==src[stage]['sha256'];get('git','-C',base,'apply','--index',f)
        assert get('git','-C',base,'write-tree')==src[stage]['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        run('clang++',w/'driver.o',mixed_lib,ice_lib,*flags,'-o',w/'mixed-test')
        mixed_images[stage]=dict(archive=sha(mixed_lib),score_program=sha(w/'mixed-test'))
        expect=json.loads((r/'base-images.json').read_bytes())[platform.machine()]
        assert all(mixed_images[stage][k]==expect[k] for k in mixed_images[stage]),(stage,mixed_images,expect)
        save('mixed-images',mixed_images)
        run('cmake','-G','Ninja','-S',base,'-B',p,'-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_X86_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON')
        run('cmake','--build',p,'--target','capstone_static','--parallel','4')
        cmds=json.loads((p/'compile_commands.json').read_bytes());row=next(x for x in cmds if x['file'].endswith('/X86Vex32Output.c'));assert 'X86_I386_MODRM_PLANS' in row['command'] and 'CAPSTONE_X86_ONLY' in row['command']
        lib,=p.rglob('libcapstone.a');members=get('ar','t',lib).splitlines();assert len(members)==len(set(members));objects[stage]={n:hashlib.sha256(sp.check_output(['ar','p',lib,n])).hexdigest() for n in members}
        images[stage]={'archive':sha(lib),'tree':src[stage]['tree']}
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+stage);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copy(exe,w/(exe.name+'-copy'));images[stage][stem]=sha(exe)
        run('clang','-O2','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(stage+'.so'))
    assert images==json.loads((r/'qualified-images.json').read_bytes())[platform.machine()]
    save('images',images)
    original_cases=dict(cases)
    # Verify the complete PE32 image before taking its real-mode entry through DOS exit.
    import struct
    pe=w/'putty-32-0.85.exe'
    if not pe.exists():
        spec=next(z for z in json.loads((r/'pe-images.json').read_bytes()) if z['name']=='putty-32-0.85')
        run('curl','--fail','--silent','--show-error','--location','--retry','4','--retry-all-errors','--max-time','180','--output',pe,spec['source'])
    data=pe.read_bytes()
    assert hashlib.sha256(data).hexdigest()=='4c70267ca03a00ea761ec358498b990a7221decb36eace9b7dbe6a751be0fb3b' and data[:2]==b'MZ'
    word=lambda off:struct.unpack_from('<H',data,off)[0];entry=16*(word(8)+word(22))+word(20)
    stub=bytes.fromhex('0e1fba0e00b409cd21b8014ccd21');assert data[entry:entry+len(stub)]==stub
    index=w/'dos-entry.tsv';index.write_text(f'{entry} {len(stub)} 0\n')
    for mode in range(3):cases['putty-dos-stub/'+str(mode)]=(mode,pe,index,'16')
    import tarfile,subprocess
    boot=json.loads((r/'boot-inputs.json').read_bytes());pkg=w/'syslinux.deb'
    run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','150','--output',pkg,boot['package'])
    assert sha(pkg)==boot['package_sha256']
    audit={}
    for label,spec in boot['images'].items():
        fname=w/(label+'.bin')
        member=spec['member']
        arname=get('ar','t',pkg).splitlines();data,=[m for m in arname if m.startswith('data.tar')]
        import io
        with tarfile.open(fileobj=io.BytesIO(sp.check_output(['ar','p',pkg,data]))) as tar:
            fname.write_bytes(tar.extractfile(member).read())
        assert sha(fname)==spec['binary_sha256'] and fname.stat().st_size==spec['bytes']
        ix=w/(label+'.tsv');ix.write_text(''.join('%d %d %d\n'%tuple(span) for span in spec['ranges']))
        for mode in range(3):cases[label+'/'+str(mode)]=(mode,fname,ix,'16')
    for case in ('putty-dos-stub','mbr','gptmbr'):
        _,data,index,bits=cases[case+'/0']
        for tag in stages:
            lines=get(w/('score-'+tag),'audit','0','1',data,index,bits);rows=[list(map(int,s.split())) for s in lines.splitlines()]
            assert all(z[3]==z[4] and z[1]==z[5] for z in rows) and sum(z[3] for z in rows)>0
            audit[case+'/'+tag]=rows
        assert all(audit[case+'/base']==audit[case+'/'+tag] for tag in stages[1:])
    if platform.machine()=='x86_64':
        from firmware_inputs import firmware
        image,ranges,proof=firmware(w,stages)
        assert proof==json.loads((r/'qualified-firmware.json').read_bytes())['x86_64']
        for mode in range(3):cases['seabios16/'+str(mode)]=(mode,image,ranges,'16')
        save('firmware',proof)
    save('boot-boundaries',audit)
    save('scan-machine-code',{tag:get('objdump','-d','--disassemble=cs_disasm_iter',w/('score-'+tag)) for tag in stages})
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    reference=json.loads((r/'reference-spans.json').read_bytes())[platform.machine()]
    spans={}
    for k,(mode,data,ix,bits) in original_cases.items():
        if mode:continue
        text=get(w/('score-'+selected),'audit','0','1',data,ix,bits)
        checked=[list(map(int,v.split())) for v in text.splitlines()]
        assert all(v[3]==v[4] and v[1]==v[5] for v in checked)
        spans[k]=[hashlib.sha256(text.encode()).hexdigest(),len(checked),sum(v[4] for v in checked)]
    assert spans==reference
    save('spans',spans)
    save('cpu-model',json.loads(get('lscpu','-J')))
    fixed=FixedProgram(w,'score',save);timings={}
    for k,(mode,data,ix,bits) in cases.items():
        engines=['base-public','base-private','public','private','iced']+(['fast'] if mode else [])
        tags=[(name,tail) for name in engines for tail in ('','-copy')]
        def visit(tag,reps):
            name,tail=tag
            stage='base' if name.startswith('base-') else selected
            engine=name.removeprefix('base-')
            if engine=='public':engine='capstone'
            exe=fixed.select(stage+tail)
            return list(map(int,get('setarch',platform.machine(),'-R',exe,engine,str(mode),str(reps),data,ix,bits).split()))
        pilot=1
        initial={tag:visit(tag,pilot) for tag in tags}
        while min(min(v[:2]) for v in initial.values())<25000:
            pilot*=4;initial={tag:visit(tag,pilot) for tag in tags}
        assert len({tuple(v[2:5]) for v in initial.values()})==1
        reps=max(1,math.ceil(6e6*pilot/min(v[0] for v in initial.values())))
        want={tag:visit(tag,reps)[2:] for tag in tags}
        for name in engines:
            assert want[(name,'')]==want[(name,'-copy')]
        assert want[('base-public','')]==want[('public','')] and want[('base-private','')]==want[('private','')]
        blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+k)
        for _ in range(17):
            rng.shuffle(tags);blk={}
            for tag in tags+tags[::-1]:
                got=visit(tag,reps);assert min(got[:2])>0 and got[2:]==want[tag]
                row=blk.setdefault(''.join(tag),[0,0]);row[0]+=got[0];row[1]+=got[1]
            blocks.append(blk)
        timings[k]={'reps':reps,'hashes':{name:want[(name,'')] for name in engines},'blocks':blocks};save('timings',timings)
    assert len(cases)==(39 if platform.machine()=='x86_64' else 36)
    save('complete',dict(complete=True,source=src,selected=selected,images=images,isa=platform.machine(),iced=m['iced_revision'],cases=len(cases)))

