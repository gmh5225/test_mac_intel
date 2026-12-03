from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,statistics,subprocess as sp
from fixed_program import FixedProgram
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def run(*args):sp.run(args,check=True)
    def get(*args,env=None):return sp.check_output(args,text=True,env=env).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    src=json.loads((r/'source.json').read_bytes());p=w/'x86-build';images={};objects={};stages=('base','plans')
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
        run('clang','-O2','-I',base/'include','-c',r/'count.c','-o',w/'count.o')
        run('clang++',w/'driver.o',w/'count.o','-Wl,--wrap=X86_trySimpleOutput',lib,ice_lib,*flags,'-o',w/('count-'+stage))
        run('clang','-O2','-fPIC','-shared','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(stage+'.so'))
    assert images['base']==json.loads((r/'standalone-base.json').read_bytes())[platform.machine()]
    deltas={tag:sorted(n for n in objects['base'] if objects['base'][n]!=objects[tag][n]) for tag in stages[1:]}
    for tag in stages[1:]:
        assert set(objects[tag])==set(objects['base'])
        expected={'cs.c.o','X86VectorFallback64.c.o'} if platform.machine()=='aarch64' else set()
        assert set(deltas[tag])==expected,(tag,deltas[tag])
        if not expected:assert all(images[tag][key]==images['base'][key] for key in ('archive','score','att'))
    save('deltas',deltas);save('images',images)
    assembly={}
    for tag in stages:
        body=get('objdump','-d','--disassemble=X86_decodePublicRecord',w/('score-'+tag))
        assert 'X86_decodeFixedRecord32' in body and 'X86_decodeFixedRecord64' in body
        assembly[tag]=body
    save('dispatch-assembly',assembly)
    proof={}
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'pairs.cpp','-ldl','-o',w/'pairs')
    for tag in stages[1:]:
        for api in ('private','public'):
            env=dict(os.environ,MODRM_PUBLIC='1') if api=='public' else os.environ
            vals=list(map(int,get(w/'pairs',w/'base.so',w/(tag+'.so'),env=env).split()))
            assert vals[0]==10616832 and min(vals)>0;proof[tag+'/'+api]=vals
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'domain.cpp','-ldl','-o',w/'evex-boundary')
    guard={}
    for tag in stages[1:]:
        for api in ('public','private'):
            counts=list(map(int,get(w/'evex-boundary',w/'base.so',w/(tag+'.so'),api).split()))
            assert counts[0]==589824 and counts[1]>0 and counts[2]>0
            guard[tag+'/'+api]=counts
    save('evex-boundary',guard)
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
    import re
    counts={}
    for fixture in ('openssl-ifma','libmvec-amd64','putty-complete','jpeg-avx2-i386'):
        for style in (1,2):
            _,raw,idx,bits=cases[fixture+'/'+str(style)]
            for api in ('private','capstone'):
                key='/'.join((fixture,str(style),api));rows={}
                for tag in stages:
                    o=sp.run([w/('count-'+tag),api,str(style),'1',raw,idx,bits],check=True,text=True,capture_output=True)
                    mcount=re.search(r'observed probes (\d+) hits (\d+)',o.stderr)
                    assert mcount is not None;rows[tag]=list(map(int,mcount.groups()))
                if platform.machine()=='aarch64' and bits=='64':
                    assert rows['plans'][0]<=rows['base'][0] and rows['plans'][1]==rows['base'][1],(key,rows)
                    if fixture=='openssl-ifma':assert rows['base'][0]>rows['plans'][0],(key,rows)
                else:assert rows['base']==rows['plans'],(key,rows)
                counts[key]=rows
    save('shared-probes',counts)
    listings={}
    for tag in stages:
        listings[tag]={}
        for symbol in ('cs_decode_full_insn','cs_disasm_iter','X86_decodePublicRecord','X86_decodeFixedRecord32','X86_decodeOutputMiss32','cs_decode_fixed_miss64'):
            raw=get('objdump','--no-show-raw-insn','-d','--disassemble='+symbol,w/('score-'+tag))
            ins=[]
            for line in raw.splitlines():
                hit=re.match(r'^\s*[0-9a-f]+:\s+(.*)$',line)
                if hit:
                    normalized=re.sub(r'\b[0-9a-f]+ <([^>]+)>',r'<\1>',hit.group(1)).strip()
                    ins.append(normalized)
            listings[tag][symbol]=ins
        assert len(listings[tag]['cs_decode_full_insn'])>20
        assert bool(listings[tag]['cs_decode_fixed_miss64'])==(tag=='plans' and platform.machine()=='aarch64')
    save('fallback-assembly',listings)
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
    ns={'putty-32-0.85':(0,1,2),'jpeg-avx2-i386':(1,2),'libssl3t64-i386':(1,2),'putty-complete':(0,1,2),'libmvec-amd64':(1,2),'openssl-ifma':(1,2),'putty-dos-stub':(0,1,2)}
    assert {n+'/'+str(k) for n,ks in ns.items() for k in ks}<=cases.keys()
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});timings={}
    for stem in ('score','att'):
        fixed=FixedProgram(w,stem,save)
        for name,styles in ns.items():
            for mode in styles:
                if stem=='att' and (not mode or name=='putty-dos-stub'):continue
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
