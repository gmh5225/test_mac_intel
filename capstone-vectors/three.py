from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
import hashlib,io,json,math,os,platform,random,shutil,statistics,subprocess as sp

def group(r,w,source,build,archive,ice_lib,flags,save,m,cases):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    rd=lambda f:json.loads(f.read_bytes())
    get=lambda *a,**kw:sp.check_output(a,text=True,**kw).strip()
    def run(*a):sp.run(a,check=True)
    src=rd(r/'source.json');isa=platform.machine()
    assert sha(archive)==rd(r/'base-images.json')[isa]['archive']
    b=w/'shared-build';images={};parts={}
    cache=['-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_SHARED_LIBS=ON','-DCAPSTONE_BUILD_STATIC_LIBS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF']
    cache += ['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in ('ARM','AARCH64','MIPS','PPC','X86','RISCV')]
    for tag in ('base','records'):
        active=tag=='records' and isa=='x86_64'
        if tag=='records':
            patch=r/'records.patch';assert sha(patch)==src[tag]['sha256'];run('git','-C',source,'apply','--index',patch)
        assert get('git','-C',source,'write-tree')==src[tag]['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4');assert sha(archive)==rd(r/'base-images.json')[isa]['archive']
        run('cmake','-G','Ninja','-S',source,'-B',b,*cache)
        run('cmake','--build',b,'--parallel','4','--target','capstone_shared')
        shared,=[f for f in b.rglob('libcapstone.so*') if f.is_file() and not f.is_symlink()]
        exe=w/('module-'+tag);shutil.copyfile(shared,exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        with exe.open('rb') as stream:
            elf=ELFFile(stream);dynamic=elf.get_section_by_name('.dynamic')
            soname,=[x.soname for x in dynamic.iter_tags('DT_SONAME')]
            code=elf.get_section_by_name('.cs_x86_postprinter_text')
            data=elf.get_section_by_name('.cs_x86_postprinter_data')
            assert code is not None and data is not None and data['sh_size']==185
            symbols=elf.get_section_by_name('.symtab')
            names={s.name for s in symbols.iter_symbols() if s['st_shndx']!='SHN_UNDEF'}
            readers=sorted(n for n in names if n in ('X86_decodeFixedRecord32','X86_decodeFixedRecord64'))
            assert len(readers)==(2 if active else 0),readers
            exports=sorted(s.name for s in elf.get_section_by_name('.dynsym').iter_symbols() if s['st_shndx']!='SHN_UNDEF' and s['st_info']['bind'] in ('STB_GLOBAL','STB_WEAK') and s['st_other']['visibility'] in ('STV_DEFAULT','STV_PROTECTED') and s.name)
            assert 'cs_disasm_iter' in exports
        jumps=get('objdump','-d','--disassemble=cs_decode_full_insn',exe)
        reached=[s for s in readers if '<'+s+'>' in jumps]
        assert 'cs_decode_full_insn>:' in jumps and reached==readers and 'X86_decodePublicRecord' not in names
        into=get('objdump','-d','--disassemble=cs_disasm_iter',exe)
        assert '<cs_decode_full_insn>' in into and ('<X86_readPackedScanRecord>' in into)==active
        vexjumps=get('objdump','-d','--disassemble=X86_decodeOutputMiss64',exe) if active else ''
        assert ('X86_writeVexOutputMiss' in names)==active and ('<X86_writeVexOutputMiss>' in vexjumps)==active
        if not active:assert sha(exe)==rd(r/'confirmed-modules.json')[isa]
        aliases={f.relative_to(b).as_posix():sha(f) for f in b.rglob('*.c.o')};assert len(aliases)>40
        parts[tag]=aliases
        images[tag]=dict(library=sha(exe),size=exe.stat().st_size,soname=soname,postprinter=code['sh_size'],readers=readers,direct=reached,exports=exports)
    assert parts['base'].keys()<=parts['records'].keys() and images['base']['soname']==images['records']['soname']
    change=sorted(n for n,v in parts['base'].items() if parts['records'][n]!=v)
    added=sorted(parts['records'].keys()-parts['base'].keys())
    save('shared-images',dict(images=images,changed=change,added=added,object_count=len(parts['base'])))
    assert images['base']['exports']==images['records']['exports'],[set(i['exports'])-set(j['exports']) for i,j in ((images['records'],images['base']),(images['base'],images['records']))]
    if isa=='x86_64':
        assert {Path(n).name for n in added}>={'X86Vex32Output.c.o','X86Sse64Output.c.o','X86MemoryFallback32.c.o','X86VectorFallback64.c.o','X86RegisterFallback32.c.o','X86Vex3MemoryOutput.c.o','X86BatchScan.c.o'},added
        assert {Path(n).name for n in change}=={'cs.c.o','X86DisassemblerDecoder.c.o'},change
    else:assert not added and not change and images['base']==images['records']
    module=FixedProgram(w,'module',save);folder=w/'load';folder.mkdir();(folder/soname).symlink_to(module.path)
    env=dict(os.environ,LD_LIBRARY_PATH=str(folder))
    x=w/'score-public-dynamic';f=w/'public-dynamic';cmp=w/'record-dynamic'
    clang=['clang++','-std=c++17','-O3','-DNDEBUG','-I',source,'-I',source/'include']
    run(*clang,r/'score-dynamic.cpp',w/'module-base',ice_lib,*flags,'-o',x)
    att=w/'score-att';run(*clang,r/'score-att-dynamic.cpp',w/'module-base',ice_lib,*flags,'-o',att)
    run(*clang,r/'public-only.cpp',w/'module-base','-o',f)
    run(*clang,r/'shared-compare.cpp','-ldl','-o',cmp)
    assert all(str(folder/soname) in get('ldd',exe,env=env) for exe in (x,f,att))
    save('clients',dict(score=sha(x),att=sha(att),api=sha(f),load=soname))
    confirmed=rd(r/'primary-images.json')[isa]
    assert confirmed['images']==dict(images=images,changed=change,added=added,object_count=len(parts['base']))
    assert confirmed['clients']==dict(score=sha(x),att=sha(att),api=sha(f),load=soname)
    from instructions import collect_shared
    collect_shared(r,w,save,cases,module,env,x)
