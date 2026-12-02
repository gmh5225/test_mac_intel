from pathlib import Path
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection
from collections import Counter
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
from fixed_program import FixedProgram
from profile_corpus import deb_binary

def get(*args,env=None):return sp.check_output(args,text=True,env=env).strip()
def sha(data):return hashlib.sha256(data).hexdigest()
def members(archive):
    return {n:sha(sp.check_output(['ar','p',archive,n])) for n in get('ar','t',archive).splitlines()}
def full_call_locations(object_bytes):
    elf=ELFFile(io.BytesIO(object_bytes))
    result=[]
    for section in elf.iter_sections():
        if not isinstance(section,RelocationSection):continue
        target=elf.get_section(section['sh_info'])
        if not target['sh_flags']&4:continue
        symbols=elf.get_section(section['sh_link'])
        owners=[(sym['st_value'],sym['st_size'],sym.name) for sym in symbols.iter_symbols()
                if sym['st_info']['type']=='STT_FUNC' and sym['st_shndx']==section['sh_info']]
        for relocation in section.iter_relocations():
            name=symbols.get_symbol(relocation['r_info_sym']).name
            if name not in ('cs_decode_full_insn','X86_measurePublicRecord'):continue
            position=relocation['r_offset']
            fn=[n for a,s,n in owners if a<=position<a+s]
            assert fn and all(n.startswith('cs_disasm_iter') for n in fn),(target.name,position,fn)
            result.append((target.name,position,fn,name))
    sections={s.name:sha(s.data()) for s in elf.iter_sections() if s['sh_flags']&4 and s['sh_size']}
    return result,sections

def group(r,w,src,build,lib,ice_lib,flags,save,m,cases):
    release=json.loads((r/'qualified-bmi.json').read_bytes())
    patch=r/'qualified-bmi.patch'
    assert sha(patch.read_bytes())==release['sha256']
    before=members(lib)
    get('git','-C',src,'apply','--index',patch)
    assert get('git','-C',src,'write-tree')==release['tree']
    def build_library():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    build_library()
    released=members(lib);arch=platform.machine()
    assert list(released)==list(before)
    assert {n for n in before if before[n]!=released[n]}==({'X86VexRegisterImmediate.c.o'} if arch=='x86_64' else set())
    from public_clients import link as link_public
    from domain import measure as domain
    setup={}
    for stage in ('base','off'):
        if stage=='off':
            decoder=src/'arch/X86/X86DisassemblerDecoder.c'
            code=decoder.read_text()
            anchor='#define CS_DECODE_SCAN_IMPL decodeIteratorScan'
            assert code.count(anchor)==1
            declaration='CAPSTONE_INTERNAL CS_PRESERVE_MOST bool X86_measurePublicRecord(cs_struct *, const uint8_t *, size_t, cs_insn *, uint16_t *, bool);'
            decoder.write_text(code.replace(anchor, declaration+'\n#define CS_DECODE_OUTPUT_MISS X86_measurePublicRecord\n'+anchor))
            shutil.copyfile(r/'probe.c',src/'public_record_measure.c')
            with (src/'CMakeLists.txt').open('a') as f:
                f.write('\nset_property(SOURCE arch/X86/X86Vex32Output.c arch/X86/X86Sse64Output.c APPEND PROPERTY COMPILE_DEFINITIONS CAPSTONE_X86_DIRECT_PUBLIC_RECORD)\n')
                f.write('target_sources(capstone_x86_native PRIVATE public_record_measure.c)\n')
            build_library()
        obj=sp.check_output(['ar','p',lib,'X86DisassemblerDecoder.c.o'])
        locations,sections=full_call_locations(obj)
        sp.run(['clang++',w/'driver.o',lib,ice_lib,*flags,'-o',w/('score-'+stage)],check=True)
        sp.run(['clang++','-O3','-std=c++17','-I',src/'include',r/'split-timing.cpp',lib,*flags,'-o',w/('foreign-'+stage)],check=True)
        link_public(r,w,src,lib,flags,stage,save)
        for stem in ('score','foreign'):shutil.copyfile(w/(stem+'-'+stage),w/(stem+'-'+stage+'-copy'))
        if stage=='base':domain(r,w,src,build,lib,stage,cases,save)
        else:
            env_key='CAPSTONE_BENCH_FIXED_RECORD'
            for on in ('0','1'):
                os.environ[env_key]=on
                domain(r,w,src,build,lib,'routed'+on,cases,lambda n,v:save(n+'-'+on,v))
            del os.environ[env_key]
            for stem in ('api','foreign','score'):
                for extra in ('','-copy'):shutil.copyfile(w/(stem+'-off'),w/(stem+'-on'+extra))
        setup[stage]=dict(archive=sha(lib.read_bytes()),members=members(lib),calls=locations,executable_sections=sections,
                          programs={stem:sha((w/(stem+'-'+stage)).read_bytes()) for stem in ('score','api','foreign')})
    base,off=setup.values()
    save('routing-images',setup)
    assert base['calls'] and all(c[-1]=='cs_decode_full_insn' for c in base['calls'])
    assert [c[:3] for c in base['calls']]==[c[:3] for c in off['calls']] and all(c[-1]=='X86_measurePublicRecord' for c in off['calls'])
    assert base['executable_sections']==off['executable_sections']
    delta={n for n in base['members'].keys()|off['members'].keys() if base['members'].get(n)!=off['members'].get(n)}
    assert delta=={'X86DisassemblerDecoder.c.o','X86Sse64Output.c.o','X86Vex32Output.c.o','public_record_measure.c.o'},delta
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    results={}
    stages=('base','off','on')
    def run_case(stem,label,arguments,engines):
        selector=selectors[stem]
        tags=[(s,copy,e) for s in stages for copy in ('','-copy') for e in engines]
        def visit(tag,n):
            stage,copy,engine=tag
            env=dict(os.environ,CAPSTONE_BENCH_FIXED_RECORD='1' if stage=='on' else '0')
            args=arguments(engine,n)
            return list(map(int,get('setarch',arch,'-R',selector.select(stage+copy),*args,env=env).split()))
        once={tag:visit(tag,1) for tag in tags}
        reps=max(1,math.ceil(5e6/min(x[0] for x in once.values())))
        truth={e:visit(('base','',e),reps)[2:] for e in engines}
        assert all(v[2:5]==once[('base','',tag[-1])][2:5] for tag,v in once.items())
        blocks=[];rng=random.Random('same-image public route '+arch+label)
        for _ in range(13):
            rng.shuffle(tags);block={}
            for tag in tags+tags[::-1]:
                values=visit(tag,reps)
                assert values[2:]==truth[tag[-1]] and min(values[:2])>0,(label,tag)
                key=tag[0]+tag[1]+'/'+tag[2]
                total=block.setdefault(key,[0,0])
                total[0]+=values[0];total[1]+=values[1]
            blocks.append(block)
        results[label]=dict(reps=reps,records=next(iter(once.values()))[2],checks=truth,blocks=blocks)
        save('routing-times',results)
    selectors={s:FixedProgram(w,s,save) for s in ('score','api','foreign')}
    for fixture in ('putty-32-0.85','putty-64-0.85','libmvec-amd64','libssl3t64-i386','openssl-ifma'):
        for mode in (1,2):
            _,raw,idx,bits=cases[fixture+'/'+str(mode)]
            run_case('score','score/'+fixture+'/'+str(mode),lambda e,n:[e,str(mode),str(n),raw,idx,bits],('capstone','private','fast'))
    for fixture in ('putty-32-0.85','libmvec-amd64','jpeg-avx2-i386'):
        _,raw,idx,bits=cases[fixture+'/0']
        address,={int(row.split()[2])-int(row.split()[0]) for row in idx.read_text().splitlines()}
        for mode in (0,1,2):
            run_case('api','api/'+fixture+'/'+str(mode),lambda e,n:['i386' if bits=='32' else 'amd64',raw,str(mode),str(n),str(address)],('capstone',))
    for item in json.loads((r/'training.json').read_bytes()):
        target=item['arch'];deb=w/(target+'.deb')
        sp.run(['curl','-fsSL','--retry','3','--max-time','90',item['url'],'-o',deb],check=True)
        assert sha(deb.read_bytes())==item['package_sha256']
        elf=ELFFile(io.BytesIO(deb_binary(deb,'ls')));text=elf.get_section_by_name('.text')
        raw=w/(target+'.text');raw.write_bytes(text.data());deb.unlink()
        for mode in (0,1,2):
            run_case('foreign','foreign/'+target+'/'+str(mode),lambda e,n:['aarch64' if target=='arm64' else target,raw,str(mode),str(n),str(text['sh_addr'])],('capstone',))
    assert len(results)==34
    save('complete',dict(complete=True,isa=arch,source=release,diagnostic=True,rows=len(results),delta=sorted(delta)))
