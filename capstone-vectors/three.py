"""Use NeverD's unmodified comparison and snapshot clients with source-pinned dependencies."""
from pathlib import Path
import json,hashlib,sys,shutil,os,subprocess as sp

def group(r,w,base,build,lib,ice,flags,save,m,cases):
    def run(*a,**kw):sp.run(a,check=True,**kw)
    def get(*a,**kw):return sp.check_output(a,text=True,**kw).strip()
    def rd(f):return json.loads(f.read_bytes())
    def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    root=r.parent
    drivers=root/'neverd-config/tools/neverd-bench/decoder-comparison'
    spec=rd(r/'source.json')
    deps=rd(r/'dep-pins.json')
    for name,pin in deps.items():
        assert get('git','-C',root/name,'rev-parse','HEAD')==pin
    save('cpu',rdjson(get('lscpu','--json')))
    core=min(os.sched_getaffinity(0))
    os.sched_setaffinity(0, set(range(os.cpu_count())))
    z=root/'zydis'; zb=w/'zybuild'
    run('cmake','-G','Ninja','-S',z,'-B',zb,'-DCMAKE_C_COMPILER=clang','-DCMAKE_BUILD_TYPE=Release',
        '-DZYDIS_BUILD_SHARED_LIB=OFF','-DZYDIS_BUILD_TOOLS=OFF','-DZYDIS_BUILD_TESTS=OFF','-DZYDIS_BUILD_EXAMPLES=OFF')
    run('cmake','--build',zb,'--parallel','4','--target','Zydis')
    zy,=zb.rglob('libZydis.a');corelib,=zb.rglob('libZycore.a')
    tools=w/'tools';tools.mkdir()
    for name in ['ar','ranlib','nm','strip']:
        path=shutil.which('llvm-'+name) or shutil.which('llvm-'+name+'-18') or shutil.which(name)
        assert path
        (tools/('llvm-'+name)).symlink_to(path)
    os.environ['PATH']=str(tools)+':'+os.environ['PATH']
    kit=w/'xed-kit'
    run(sys.executable,'mfile.py','--compiler=clang','--opt=3','--no-encoder','-j','4','--install-dir='+str(kit),'install',cwd=root/'xed')
    xed,=kit.rglob('libxed.a')
    ad=w/'public-iced'
    ad.mkdir()
    shutil.copyfile(drivers/'iced.rs',ad/'iced.rs')
    shutil.copyfile(r/'Cargo.lock',ad/'Cargo.lock')
    (ad/'Cargo.toml').write_text((r/'Cargo.toml').read_text().replace('ICED_ROOT',str(root/'iced-source')).replace(',"gas"','').replace(',"fast_fmt"',''))
    run('cargo','build','--locked','--release',cwd=ad)
    rust=ad/'target/release/libiced_compare.a'
    from inputs16 import extra
    ext=extra(r,w,save)
    manifest=[]
    def add(k,path,bits):
        manifest.append(dict(name=k,path=str(path),bits=int(bits)))
    for name,(flat,bin,idx) in ext.items():add(name,flat,16)
    for bits in (16,32,64):
        obj=w/('scalar'+str(bits)+'.o')
        run('clang','-O2','-ffreestanding','-fno-vectorize','-fno-slp-vectorize','-m'+str(bits),'-c',r/'scalar.c','-o',obj)
        text=obj.with_suffix('.text')
        run('objcopy','-O','binary','-j','.text',obj,text)
        add('scalar'+str(bits),text,bits)
    for name in ('putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libmvec-amd64'):
        _,f,index,bits=cases[name+'/0'];add(name,f,bits)
    (w/'manifest.json').write_text(json.dumps(manifest))
    programs={};mode='Release'
    for tag,node in spec.items():
        patch=r/(tag+'.patch')
        assert get('git','-C',base,'write-tree')==node['from_tree'] and sha(patch)==node['sha256']
        if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','capstone_x86_printer_access','--parallel','4')
        helper,=build.rglob('libcapstone_x86_printer_access.a')
        c=w/('compare-'+tag)
        wrap=['-Wl,--wrap='+sym for sym in ('X86_get_op_access','X86_option','X86_postprinter','X86_scanNativeBatch','X86_decodeRegisterFallback32','X86_decodeATT32VectorMiss','X86_getInstructionAfterExtensions','X86_get_insn_id','cs_option')]
        command=['cmake','-S',drivers,'-B',c,'-G','Ninja','-DCMAKE_BUILD_TYPE='+mode,'-DCMAKE_CXX_COMPILER=clang++',
                 '-DCAPSTONE_SOURCE='+str(base),'-DCAPSTONE_LIBRARY='+str(lib),'-DZYDIS_SOURCE='+str(z),'-DZYDIS_LIBRARY='+str(zy),
                 '-DZYCORE_LIBRARY='+str(corelib),'-DXED_KIT='+str(kit),'-DXED_LIBRARY='+str(xed),'-DICED_LIBRARY='+str(rust)]
        run(*command);run('cmake','--build',c,'--parallel','4')
        for tool in ['decoder-compare','decoder-snapshot']:
            obj,=(c/'CMakeFiles'/(tool+'.dir')).glob('*.cpp.o')
            extra=[zy,corelib,xed,rust]if tool=='decoder-compare' else []
            run('clang++','-O3',obj,lib,helper,*wrap,'-Wl,-T,'+str(base/'arch/X86/X86PrinterAccess.ld'),*extra,*flags,'-o',c/tool)
        programs[tag]=dict(exe=sha(c/'decoder-compare'),snapshot=sha(c/'decoder-snapshot'),lib=sha(lib),helper=sha(helper),args=list(map(str,command)),wraps=wrap)
    meta=dict(source=spec,others=deps,programs=programs,compiler=get('clang','--version'),rust=get('rustc','--version'),neverd=m['neverd'],iced=m['iced_revision'],cpu=get('lscpu','--json'),build='Release -O3 no LTO',dirty=False)
    (w/'build-inputs.json').write_text(json.dumps(meta))
    cores=sorted(os.sched_getaffinity(0))
    assert len(cores)>1 and core in cores
    os.sched_setaffinity(0,{core})
    save('programs',programs)
    save('metadata',meta)
    import random, math
    from elftools.elf.elffile import ELFFile
    from itertools import product
    functions={}
    files={}
    shapes={}
    for tag in spec:
        f=w/('compare-'+tag)/'decoder-compare'
        files[tag]=f
        files[tag+'-copy']=w/(tag+'-copy')
        shutil.copy2(f,files[tag+'-copy'])
        assert sha(f)==sha(files[tag+'-copy'])
        with f.open('rb') as data:
            elf=ELFFile(data)
            shapes[tag]={s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()] for s in elf.iter_sections() if s['sh_flags']&2}
            sections={}
            funcs=functions[tag]={}
            for z in elf.get_section_by_name('.symtab').iter_symbols():
                if z['st_info']['type']!='STT_FUNC' or not z['st_size'] or type(z['st_shndx'])!=int:continue
                idx=z['st_shndx']
                if idx not in sections:
                    sec=elf.get_section(idx);sections[idx]=sec['sh_addr'],sec.data()
                start,data=sections[idx]
                off=z['st_value']-start
                funcs.setdefault(z.name,[]).append([z['st_value'],z['st_size'],hashlib.sha256(data[off:off+z['st_size']]).hexdigest()])
    first,second=functions.values()
    save('diff',dict(changed={k:[sorted(v),sorted(second.get(k,[]))]for k,v in first.items()if sorted(v)!=sorted(second.get(k,[]))},added=sorted(set(second)-set(first)),count=len(first)))
    save('shapes',shapes)
    policy={'initial': {'scalar32/detail': -0.394, 'putty-32-0.85/detail': -0.89, 'syslinux-mbr/format': -1.462}, 'blocks': 161, 'allocation_limit': 8, 'min_fitted': 1, 'keep': 'all fitted EPYC 7763 and 9V74, no retry based on outcome. Report missing models. One core, fixed mapping, unmodified CLI.', 'pairing': 'sum each version times in the same slot per ABBA block. Primary = sum over all four slots per version within that block; ratios 100*(reference/entry-1).', 'bounds': 'order statistics one-based 57,105 per series (up to 8*4*2*5=320; Bonferroni two-sided family 95%, independent signs between blocks)', 'primary': 'Both clocks, each sample: lower bound > its R12532 (PE32) or R12544 (MBR) loss, fewer than 94 negative blocks. Original R12532,41,42,44 observations remain in force.', 'slots': 'also each individual slot median > initial loss for that input; no negative simultaneous interval, no directional loss at 126/161', 'iced': 'each host,input,clock,slot plus primary: strictly positive in >=126/161 blocks vs iced', 'controls': 'report same-version slot contrasts separately. All SHA, boundary and result checks mandatory. No reruns based on timing outcome.', 'origin': [12532, 12544], 'hashes': {'base': '8c8837ec6a81912a2f85bf4394ff473adbb5c152eb2a79a4ec9d292c08ade023', 'entry': '24af34ba70f2fa40ad4fe6f390ee4136e4ef6eb3bff8fd49f1ef72a6f8094830'}, 'count': 6, 'models': ['7763', '9V74']}
    assert {k:v['exe'] for k,v in programs.items()} == policy['hashes']
    save('policy',policy)
    crossover(w, manifest, spec, programs, get, save, sorted(policy['initial']))
    # Only after all timed blocks. Revert each *in-memory copy* of rel32
    # targets to the previous addresses and require whole-section SHA equality.
    proof={}
    with files['entry'].open('rb') as stream:
        elf=ELFFile(stream)
        def symbol(name):
            x,=elf.get_section_by_name('.symtab').get_symbol_by_name(name)
            return x['st_value'],x['st_size']
        for caller,targets,sec,want in [
                ('writeATT64OutputMiss',['writeATT64RexStack','writeATT64Shift'],'.cs_x86_att_miss','4cef4cf1e07ed8550b0006a2613480fd7e44f68921035252dcaac5d72defafd1'),
                ('decodeIntel64RegisterMiss',['X86_writeVSIBOutput64'],'.cs_x86_amd64_legacy_compare','18a42350733cdc8bfc68e386ed8a3c9112fc172f1182d38f68ef772ee3d9a6b8')]:
            row=elf.get_section_by_name(sec)
            buf=bytearray(row.data());addr=row['sh_addr']
            start,length=symbol(caller)
            assert addr==start and length<=len(buf)
            original=hashlib.sha256(buf).hexdigest()
            rebased=[]
            for name in targets:
                target,_=symbol(name)
                hits=[]
                for i in range(length-4):
                    if buf[i] not in [0xe8,0xe9]:continue
                    delta=int.from_bytes(buf[i+1:i+5],'little',signed=True)
                    if start+i+5+delta!=target:continue
                    hits.append((i,buf[i],target,delta))
                    buf[i+1:i+5]=(delta+2672).to_bytes(4,'little',signed=True)
                rebased.append([name,hits])
            proof[sec]=dict(caller=caller,from_sha=original,to_sha=hashlib.sha256(buf).hexdigest(),expected=want,hits=rebased)
    save('rebased',proof)
    save('complete',dict(complete=True,source=spec,rows=3,cores=[core]))
def rdjson(s):return json.loads(s)
def crossover(w, selected, source, links, get, save, keys):
    from hashlib import sha256
    from statistics import median
    import random, math, os, json

    assert len(os.sched_getaffinity(0)) == 1
    assert tuple(source) == ("base", "entry")
    binaries = [(w / ("compare-" + tag) / "decoder-compare").read_bytes() for tag in source]
    digests = [sha256(x).hexdigest() for x in binaries]
    assert digests == [v['exe'] for v in links.values()]
    assert len(set(digests)) == 2
    slots = [w / ("cross-" + str(i)) for i in range(4)]
    for path in slots:
        path.write_bytes(binaries[0])
        path.chmod(0o755)
    inode = [p.stat().st_ino for p in slots]
    assert len(set(inode)) == len(slots)
    # No name or inode rotation. Only write chunks whose contents differ.
    common = min(map(len,binaries))
    diffs = [i for i in range(0,common,4096)
             if binaries[0][i:i+4096] != binaries[1][i:i+4096]]
    diffs += list(range(((common+4095)//4096)*4096,max(map(len,binaries)),4096))
    active = [0]*4
    def assign(order):
        seen = []
        for i, ver in enumerate(order):
            p = slots[i]
            if active[i] != ver:
                data = binaries[ver]
                with p.open("r+b") as output:
                    for pos in diffs:
                        if pos >= len(data):
                            continue
                        output.seek(pos)
                        output.write(data[pos:pos+4096])
                    output.truncate(len(data))
                active[i] = ver
            assert p.stat().st_ino == inode[i]
            h = sha256(p.read_bytes()).hexdigest()
            assert h == digests[ver]
            seen.append(h)
        return seen

    out = dict(inodes=inode, digests=digests, chunks=len(diffs),
               affinity=sorted(os.sched_getaffinity(0)), cases={})
    running = w / "active-scalar-client"
    for key in keys:
        name, mode = key.split('/')
        item = next(x for x in selected if x['name']==name)
        assert (item['bits'],mode)==((16,'format') if name=='syslinux-mbr' else (32,'detail'))
        def play(slot,n):
            exe = slots[slot] if slot < 4 else w / 'compare-base' / 'decoder-compare'
            running.unlink(missing_ok=True)
            os.link(exe,running)
            assert os.path.samefile(running, exe)
            value=json.loads(get('setarch','x86_64','-R',running,'iced' if slot==4 else 'capstone',mode,str(item['bits']),str(n),item['path']))
            row=[value[k] for k in ('cpu_ns','wall_ns','instructions','rejected','boundary_hash','value_hash')]
            assert len(row)==6 and min(row[:2])>0
            return row
        assign([0,1,0,1])
        warm = [play(slot,1) for slot in range(5)]
        assert len({tuple(z[2:5]) for z in warm}) == 1
        assert len({tuple(z[2:]) for z in warm[:4]}) == 1
        reps = max(1, math.ceil(45e6/min(z[0] for z in warm)))
        if name=='syslinux-mbr':
            # One 94-byte MBR takes less than the overhead of one CLI startup.
            # Use a 45000-pass pilot to set the same 45ms minimum CPU target.
            pilot=[play(slot,45000) for slot in range(5)]
            assert len({tuple(z[2:]) for z in pilot[:4]})==1 and pilot[0][2:5]==pilot[4][2:5]
            reps=max(1,math.ceil(45e6*45000/min(z[0] for z in pilot)))
        records = [play(slot,reps)[2:] for slot in range(5)]
        assert all(v==records[0]for v in records[:4]) and records[0][:3]==records[4][:3]
        rng = random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
        blocks=[]
        patterns=[[0,0,1,1],[0,1,0,1],[0,1,1,0]]
        for block in range(161):
            if block%3==0:
                rng.shuffle(patterns)
            initial = patterns[block%3][:]
            if rng.randrange(2): initial = [1-i for i in initial]
            mirror = [1-i for i in initial]
            order = list(range(5))
            rng.shuffle(order)
            rounds = []
            # Symmetric time and execution order for each slot, independent
            # of which of the two builds it contains at the start.
            for versions, sequence in ((initial, order), (mirror, order),
                                        (mirror, order[::-1]), (initial, order[::-1])):
                hashes = assign(versions)
                t = [None]*5
                for i in sequence:
                    row=play(i,reps)
                    assert row[2:]==records[i]
                    t[i]=row[:2]
                rounds.append(dict(hashes=hashes,sequence=sequence,t=t))
            blocks.append(rounds)
        out['cases'][key] = dict(reps=reps,records=records,one=[z[2:]for z in warm],blocks=blocks)
    save('cross',out)
