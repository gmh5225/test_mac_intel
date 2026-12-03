from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,statistics,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def run(*args):sp.run(args,check=True)
    def get(*args,env=None):return sp.check_output(args,text=True,env=env).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    src=json.loads((r/'source.json').read_bytes());p=w/'x86-build';images={};objects={};stages=('base','records')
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
        import io
        from elftools.elf.elffile import ELFFile
        member=sp.check_output(['ar','p',lib,'X86PublicOutput.c.o']);elf=ELFFile(io.BytesIO(member))
        section=elf.get_section_by_name('.cs_x86_public_output_text');assert section is not None
        entry_digest=hashlib.sha256(section.data()).hexdigest()
        if stage=='base':old_entry=entry_digest
        else:assert entry_digest==old_entry
        save('entry-section-'+stage,dict(sha256=entry_digest,bytes=section['sh_size']))
        images[stage]={'archive':sha(lib),'tree':src[stage]['tree']}
        for stem,obj in [('score','driver.o'),('att','att.o')]:
            exe=w/(stem+'-'+stage);run('clang++',w/obj,lib,ice_lib,*flags,'-o',exe);shutil.copy(exe,w/(exe.name+'-copy'));images[stage][stem]=sha(exe)
        run('clang','-O2','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(stage+'.so'))
    assert images['base']==json.loads((r/'standalone-base.json').read_bytes())[platform.machine()]
    deltas={tag:sorted(n for n in objects['base'] if objects['base'][n]!=objects[tag][n]) for tag in stages[1:]}
    for tag in stages[1:]:
        expected={'X86PublicOutput.c.o'} if platform.machine()=='x86_64' else set()
        assert set(objects[tag])-set(objects['base'])==({'X86RegisterPair16.c.o'} if expected else set())
        assert set(deltas[tag])==expected,(tag,deltas[tag])
        if not expected:assert all(images[tag][k]==images['base'][k] for k in ('archive','score','att'))
    save('cpu-model',json.loads(get('lscpu','-J')))
    save('deltas',deltas);save('images',images)
    assembly={}
    for tag in stages:
        body=get('objdump','-d','--disassemble=X86_decodePublicRecord',w/('score-'+tag))
        assert 'X86_decodeFixedRecord32' in body and 'X86_decodeFixedRecord64' in body
        assembly[tag]=body
    save('dispatch-assembly',assembly)
    frames={}
    for tag in stages:
        lines=assembly[tag].split('<X86_decodePublicRecord>:\n')[-1].split('\n\n')[0].splitlines()
        transfers=[v for v in lines if '<X86_decodeRegisterPair16' in v]
        if tag!='base':assert bool(transfers)==(platform.machine()=='x86_64'),(tag,lines)
        frames[tag]=dict(first=lines[:16],width16=transfers,full=len(lines))
    save('entry-frames',frames)
    proof={}
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'pairs.cpp','-ldl','-o',w/'pairs')
    for tag in stages[1:]:
        for api in ('private','public'):
            env=dict(os.environ,MODRM_PUBLIC='1') if api=='public' else os.environ
            vals=list(map(int,get(w/'pairs',w/'base.so',w/(tag+'.so'),env=env).split()))
            assert vals[0]==10616832 and min(vals)>0;proof[tag+'/'+api]=vals
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'scan16.cpp','-ldl','-o',w/'scan16')
    terminal={}
    for tag in stages[1:]:
        counts=list(map(int,get(w/'scan16',w/'base.so',w/(tag+'.so')).split()));assert counts[0]==5242880 and counts[1]>0
        terminal[tag]=counts;save('scan16-domain',terminal)
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'records16.cpp','-ldl','-o',w/'records16')
    domain={}
    for tag in stages[1:]:
        counts=list(map(int,get(w/'records16',w/'base.so',w/(tag+'.so')).split()))
        assert counts[0]==31457280 and counts[1]>0
        domain[tag]=counts
    save('records16',domain)
    gen=w/'generate-fixed16'
    run('clang++','-O2','-std=c++17','-I',base,'-I',base/'include',base/'suite/synctools/x86_simple_output.cpp',lib,'-o',gen)
    assert sp.check_output([gen,'--pairs16'])==(base/'arch/X86/X86GenRegisterPair16.inc').read_bytes()
    matrix={}
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'compare.cpp','-ldl','-o',w/'checked')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'real-full.cpp','-ldl','-o',w/'real-full')
    for tag in stages[1:]:
        match=(w/'base.so',w/(tag+'.so'))
        options=json.loads(get(w/'checked',*match,'options'));assert options['records']==28375 and options['callback_events']==6
        results={}
        for fixture in ('putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libssl3t64-i386','libmvec-amd64','openssl-ifma'):
            _,raw,idx,bits=cases[fixture+'/1']
            for style in range(8):
                nums=list(map(int,get(w/'real-full',*match,raw,idx,bits,str(style)).split()));assert nums[0]>0
                results[fixture+'/'+str(style)]=nums
        matrix[tag]=dict(records=results,options=options);save('real-options',matrix)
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
    save('boot-boundaries',audit)
    save('scan-machine-code',{tag:get('objdump','-d','--disassemble=cs_disasm_iter',w/('score-'+tag)) for tag in stages})
    if platform.machine()=='x86_64':
        from firmware_inputs import firmware
        fw,ix,receipt=firmware(w,stages)
        assert receipt==json.loads((r/'qualified-firmware.json').read_bytes())['x86_64']
        save('firmware',receipt)
        for mode in range(3):cases['seabios16/'+str(mode)]=(mode,fw,ix,'16')
        for tag in stages[1:]:
            for style in range(8):
                got=list(map(int,get(w/'real-full',w/'base.so',w/(tag+'.so'),fw,ix,'16',str(style)).split()))
                assert got[0]>0
                matrix[tag]['records']['seabios16/'+str(style)]=got
            save('real-options',matrix)
    ns={'putty-32-0.85':(0,1,2),'jpeg-avx2-i386':(1,2),'libssl3t64-i386':(1,2),'putty-complete':(0,1,2),'libmvec-amd64':(1,2),'openssl-ifma':(1,2),'putty-dos-stub':(0,1,2),'mbr':(0,1,2),'gptmbr':(0,1,2)}
    if platform.machine()=='x86_64':ns['seabios16']=(0,1,2)
    assert {n+'/'+str(k) for n,ks in ns.items() for k in ks}<=cases.keys()
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});timings={}
    for stem in ('score','att'):
        fixed=FixedProgram(w,stem,save)
        for name,styles in ns.items():
            for mode in styles:
                if stem=='att' and (not mode or name in ('putty-dos-stub','mbr','gptmbr')):continue
                _,f,index,bits=cases[name+'/'+str(mode)]
                for api in ('private','capstone'):
                    key='/'.join([stem,api,name,str(mode)]);tags=[stage+suf for stage in stages for suf in ('','-copy')]
                    def visit(tag,n):
                        exe=fixed.select(tag);return list(map(int,get('setarch',platform.machine(),'-R',exe,api,str(mode),str(n),f,index,bits).split()))
                    pilot=1
                    one=visit('base',pilot)
                    while min(one[:2])<25000:
                        pilot*=4
                        one=visit('base',pilot)
                    reps=max(1,math.ceil(5e6*pilot/one[0]));want=visit('base',reps)[2:];blocks=[];rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
                    for _ in range(17):
                        rng.shuffle(tags);block={}
                        for tag in tags+tags[::-1]:
                            v=visit(tag,reps);assert min(v[:2])>0 and v[2:]==want,(key,tag,v,want)
                            val=block.setdefault(tag,[0,0]);val[0]+=v[0];val[1]+=v[1]
                        blocks.append(block)
                    timings[key]=dict(reps=reps,digest=want,blocks=blocks);save('timings',timings)
    save('complete',dict(complete=True,stages=stages,source=src,isa=platform.machine(),cases=len(timings),images=images,encoding_checks=proof,iced=m['iced_revision']))
