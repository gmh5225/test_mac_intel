from pathlib import Path
from public_clients import link
from public_samples import check_public
import hashlib,json,platform,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    spec=rd(r/'source.json');images={};previous={};known=rd(r/'known-images.json')
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',w/'att.o')
    for tag,node in spec.items():
        assert get('git','-C',base,'write-tree')==node['from_tree']
        if node['sha256']!=sha(b''):
            patch=r/(tag+'.patch');assert sha(patch.read_bytes())==node['sha256'];run('git','-C',base,'apply','--index',patch)
            run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert get('git','-C',base,'write-tree')==node['tree']
        o={n:sha(sp.check_output(['ar','p',lib,n])) for n in get('ar','t',lib).splitlines()}
        delta=sorted(n for n in set(previous)|set(o) if o.get(n)!=previous.get(n));previous=o
        # Compare the code bytes and normalized ELF relocation targets independently.
        import io
        from elftools.elf.elffile import ELFFile
        from elftools.elf.relocation import RelocationSection
        obj=ELFFile(io.BytesIO(sp.check_output(['ar','p',lib,'X86ATTInstPrinter.c.o'])))
        sections={s.name:sha(s.data()) for s in obj.iter_sections() if s['sh_flags'] & 4 and s['sh_size']}
        targets={};switched=0
        for rr in obj.iter_sections():
            if not isinstance(rr,RelocationSection):continue
            owner=obj.get_section(rr['sh_info']);symtab=obj.get_section(rr['sh_link'])
            if not owner['sh_flags']&4:continue
            rows=[]
            for rel in rr.iter_relocations():
                sym=symtab.get_symbol(rel['r_info_sym']);name=sym.name
                if not name and isinstance(sym['st_shndx'],int):name=obj.get_section(sym['st_shndx']).name
                if name=='X86_ATT_format':switched+=1;name='SStream_concat'
                rows.append([rel['r_offset'],rel['r_info_type'],name,rel.entry.get('r_addend',0)])
            targets[owner.name]=rows
        current=(sections,targets)
        if tag in ('base','entry'):anchor_fields=current
        else:
            source_equal=sections==anchor_fields[0];relocs_equal=targets==anchor_fields[1]
            save('att-caller-'+tag,dict(code_sections=sections,source_equal=source_equal,relocations_equal=relocs_equal,redirected=switched,code_compared=len(sections),relocations_compared=sum(map(len,targets.values()))))
            assert bool(switched)==(platform.machine()=='x86_64')
            if platform.machine()=='aarch64':assert not switched
        if tag=='base':release_objs=o
        if tag in ('packed','records'):
            expected={'X86ATTRegisterOutput.c.o','X86ATTInstPrinter.c.o'}
            assert set(delta)<=expected and (platform.machine()!='x86_64' or set(delta)==expected),delta
        save('release-map-objects-'+tag,{s:o[s]==release_objs[s] for s in ('ARMMapping.c.o','PPCMapping.c.o','X86Mapping.c.o')})
        target=w/('att-'+tag);run('clang++',w/'att.o',lib,ice_lib,*flags,'-o',target)
        import shutil,shlex
        shutil.copy2(target,w/(target.name+'-copy'))
        link(r,w,base,lib,flags,tag,save)
        images[tag]=dict(archive=sha(lib.read_bytes()),api=sha((w/('api-'+tag)).read_bytes()),objects_changed=delta)
        if tag in known and platform.machine()=='x86_64':assert all(images[tag][k]==v for k,v in known[tag].items()),(tag,images[tag],known[tag])
        run('clang','-shared','-fPIC','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/(tag+'.so'))
        if tag in ('packed','records'):
            cc=next(shlex.split(q['command']) for q in rd(build/'compile_commands.json') if Path(q['file']).name=='X86ATTInstPrinter.c')
            active='-DX86_ATT_REGISTER_OUTPUT' in cc;assert active==(platform.machine()=='x86_64')
            run(*cc[:cc.index('-o')],'-I',base,'-DDOLLAR=1',r/'number-stream.c',lib,'-lm','-o',w/'number-stream')
            result=json.loads(get(w/'number-stream'));assert result['states']==5537280 and result['callbacks']==2060352
            run(*cc[:cc.index('-o')],'-I',base,'-DDOLLAR=1',r/'narrow-stream.c',lib,'-lm','-o',w/'narrow-stream')
            narrow=json.loads(get(w/'narrow-stream'));assert narrow['states']==2768640 and narrow['callbacks']==1030176,narrow
            save('narrow-'+tag,narrow)
            run('clang++','-std=c++17','-O2','-I',base/'include',r/'callback.cpp','-ldl','-o',w/'callback')
            anchor=w/('base.so' if tag=='packed' else 'entry.so');trace=json.loads(get(w/'callback',anchor,w/(tag+'.so')))
            assert trace['cases']==396 and trace['callbacks']>0 and (not active or trace['callbacks']==542)
            save('number-'+tag,dict(stream=result,trace=trace,active=active))
        if tag!='base':
            run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_HAS_RISCV','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',base/'tests/unit/detail_option.c',lib,'-lm','-o',w/'cache-views')
            run(w/'cache-views')
        if tag in ('entry','records'):
            exe=w/'live-formatter'
            run('clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',base/'tests/unit/x86_encoding_accuracy.c',lib,'-lm','-o',exe)
            run(exe)
        if tag in ('packed','records') and platform.machine()=='aarch64':
            anchor='base' if tag=='packed' else 'entry'
            save('inactive-images-'+tag,{s:images[tag][s]==images[anchor][s] for s in ('archive','api')})
        if tag=='records':
            import runpy
            src=base/'arch/RISCV';generate=runpy.run_path(str(base/'suite/synctools/alias_pattern_rows.py'))['expanded_riscv_aliases']
            assert generate(src)==(src/'RISCVGenExpandedAlias.inc').read_text()
    check_public(r,w,base,cases,save,platform.machine())
    from att_programs import check_att
    check_att(r,w,cases,spec,save)
    save('complete',dict(complete=True,source=spec,images=images))

