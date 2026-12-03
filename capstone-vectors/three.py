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
        if tag=='records':
            patch=r/'records.patch';assert sha(patch)==src[tag]['sha256'];run('git','-C',source,'apply','--index',patch)
        assert get('git','-C',source,'write-tree')==src[tag]['tree']
        run('cmake','-G','Ninja','-S',source,'-B',b,*cache)
        run('cmake','--build',b,'--parallel','4','--target','capstone_shared')
        shared,=[f for f in b.rglob('libcapstone.so*') if f.is_file() and not f.is_symlink()]
        exe=w/('module-'+tag);shutil.copyfile(shared,exe);shutil.copyfile(exe,w/(exe.name+'-copy'))
        with exe.open('rb') as stream:
            elf=ELFFile(stream);dynamic=elf.get_section_by_name('.dynamic')
            soname,=[x.soname for x in dynamic.iter_tags('DT_SONAME')]
            code=elf.get_section_by_name('.cs_x86_postprinter_text')
            data=elf.get_section_by_name('.cs_x86_postprinter_data')
            assert code is not None and data is None
            symbols=elf.get_section_by_name('.symtab')
            names={s.name for s in symbols.iter_symbols() if s['st_shndx']!='SHN_UNDEF'}
            readers=sorted(n for n in names if n in ('X86_decodeFixedRecord32','X86_decodeFixedRecord64'))
            assert len(readers)==(2 if tag=='records' else 0),readers
            exports=sorted(s.name for s in elf.get_section_by_name('.dynsym').iter_symbols() if s['st_shndx']!='SHN_UNDEF' and s['st_info']['bind'] in ('STB_GLOBAL','STB_WEAK') and s['st_other']['visibility'] in ('STV_DEFAULT','STV_PROTECTED') and s.name)
            assert 'cs_disasm_iter' in exports
        jumps=get('objdump','-d','--disassemble=cs_decode_full_insn',exe)
        reached=[s for s in readers if '<'+s+'>' in jumps]
        assert 'cs_decode_full_insn>:' in jumps and reached==readers,(tag,readers,reached)
        aliases={f.relative_to(b).as_posix():sha(f) for f in b.rglob('*.c.o')};assert len(aliases)>40
        parts[tag]=aliases
        images[tag]=dict(library=sha(exe),size=exe.stat().st_size,soname=soname,postprinter=code['sh_size'],readers=readers,direct=reached,exports=exports)
        expected=rd(r/'qualified-modules.json')[isa][tag]
        assert images[tag]==expected
        unit=source/'cs.c';original=unit.read_text()
        marker="/* Keep the full decoder"
        body='\t\tMCInst_InitX86(&mci);'
        assert original.count(marker)==original.count(body)==1
        observed=original.replace(marker,'static uint64_t diagnostic_full_records;\nCAPSTONE_EXPORT uint64_t capstone_diagnostic_full_records(void) { return diagnostic_full_records; }\n'+marker).replace(body,'\t\t++diagnostic_full_records;\n'+body)
        try:
            unit.write_text(observed);run('cmake','--build',b,'--target','capstone_shared','--parallel','4');shutil.copyfile(shared,w/('counted-'+tag))
        finally:unit.write_text(original)
    assert parts['base'].keys()<=parts['records'].keys() and images['base']['soname']==images['records']['soname']
    change=sorted(n for n,v in parts['base'].items() if parts['records'][n]!=v)
    added=sorted(parts['records'].keys()-parts['base'].keys())
    save('shared-images',dict(images=images,changed=change,added=added,object_count=len(parts['base'])))
    assert images['base']['exports']==images['records']['exports'],[set(i['exports'])-set(j['exports']) for i,j in ((images['records'],images['base']),(images['base'],images['records']))]
    assert {Path(n).name for n in added}>={'X86Vex32Output.c.o','X86Sse64Output.c.o','X86MemoryFallback32.c.o','X86VectorFallback64.c.o','X86RegisterFallback32.c.o'},added
    assert 'X86BatchScan.c.o' not in {Path(n).name for n in added} and 'cs.c.o' in {Path(n).name for n in change}
    exe=w/'census'
    run('clang++','-O2','-std=c++17','-I',source/'include',r/'fallback-census.cpp','-ldl','-o',exe)
    report={}
    for key,(mode,raw,index,bits) in cases.items():
        if not mode:continue
        bystage={}
        for tag in ('base','records'):
            lines=get(exe,w/('module-'+tag),w/('counted-'+tag),raw,index,bits,str(int(mode==2))).splitlines()
            name,*tot=lines[0].split('\t');cnt=list(map(int,tot));assert name=='TOTAL' and cnt[0]>0
            forms={}
            for line in lines[1:]:
                name,total,full,example=line.split('\t');forms[name]=[int(total),int(full),example]
            assert sum(v[0] for v in forms.values())==cnt[0] and sum(v[1] for v in forms.values())==cnt[2]
            if tag=='base':assert cnt[2]==cnt[0]
            bystage[tag]=dict(total=cnt,forms=forms)
        assert bystage['base']['total'][:2]==bystage['records']['total'][:2]
        assert {k:v[0] for k,v in bystage['base']['forms'].items()}=={k:v[0] for k,v in bystage['records']['forms'].items()}
        report[key]=bystage;save('fallback-forms',report)
    assert len(report)==18
    save('complete',dict(complete=True,isa=isa,source=src,cases=len(report)))
