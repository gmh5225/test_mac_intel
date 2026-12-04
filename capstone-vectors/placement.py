from pathlib import Path
import hashlib
import json
import math
import os
import random
import shutil
import subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram

def test(r,w,base,lib,ice,flags,save,cases,images):
    ref=json.loads((r/'placement-reference.json').read_bytes())
    assert images==ref['images']
    def sha(data):return hashlib.sha256(data).hexdigest()
    def layout(path):
        with path.open('rb') as inp:
            elf=ELFFile(inp)
            sections={s.name:[s['sh_addr'],s['sh_size'],sha(s.data())] for s in elf.iter_sections() if s['sh_flags']&4 or s.name=='.rodata'}
            symbols=elf.get_section_by_name('.symtab')
            chosen={}
            for name in ('X86_disasmIterText','X86_disasmIter32','cs_disasm_iter','cs_decode_full_insn','X86_getInstruction','X86_ATT_printInst'):
                rows=[s for s in symbols.get_symbol_by_name(name) or () if s['st_info']['type']=='STT_FUNC']
                assert len(rows)==1,name
                s=rows[0];sec=elf.get_section(s['st_shndx']);off=s['st_value']-sec['sh_addr'];size=s['st_size']
                chosen[name]=[s['st_value'],size,sha(sec.data()[off:off+size])]
            return dict(sections=sections,functions=chosen)
    def object_functions(path):
        with path.open('rb') as inp:
            elf=ELFFile(inp);out={}
            for s in elf.get_section_by_name('.symtab').iter_symbols():
                if s['st_info']['type']!='STT_FUNC' or not isinstance(s['st_shndx'],int):continue
                sect=elf.get_section(s['st_shndx']);off=s['st_value'];size=s['st_size']
                out[s.name]=(sect.name,off,size,sha(sect.data()[off:off+size]))
            return out
    layouts={q:layout(w/('att-'+t)) for q,t in [('base','base'),('raw','records')]}
    anchor='.cs_x86_feature_text';delta=layouts['base']['sections'][anchor][0]-layouts['raw']['sections'][anchor][0]
    assert delta==1024
    raw=w/'raw-object.o';name='RISCVDisassembler.c.o';patched=w/name
    raw.write_bytes(sp.check_output(['ar','p',lib,name]))
    with raw.open('rb') as stream:text=ELFFile(stream).get_section_by_name('.text').data()
    data=w/'diagnostic-text';data.write_bytes(text+bytes([0x90])*delta)
    sp.run(['objcopy','--update-section','.text='+str(data),raw,patched],check=True)
    assert object_functions(raw)==object_functions(patched)
    with patched.open('rb') as st:assert ELFFile(st).get_section_by_name('.text').data()==data.read_bytes()
    archive=w/'position-control.a';shutil.copyfile(lib,archive)
    sp.run(['ar','rD',archive,patched],check=True)
    names=sp.check_output(['ar','t',lib],text=True).splitlines()
    assert names==sp.check_output(['ar','t',archive],text=True).splitlines()
    same=[f for f in names if sp.check_output(['ar','p',lib,f])!=sp.check_output(['ar','p',archive,f])]
    assert same==[name]
    for copy in ('','-copy'):shutil.copyfile(w/('att-records'+copy),w/('att-entry'+copy))
    fixed=w/'att-records';sp.run(['clang++',w/'att.o',archive,ice,*flags,'-o',fixed],check=True);shutil.copyfile(fixed,w/'att-records-copy')
    layouts['restored']=layout(fixed)
    matched={k:layouts['base']['functions'][k][0]==v[0] for k,v in layouts['restored']['functions'].items()}
    sections={s:(v[0],layouts['raw']['sections'][s][0],layouts['restored']['sections'][s][0]) for s,v in layouts['base']['sections'].items() if s.startswith('.cs_x86') or s in ('.rodata','.text')}
    assert all(matched.values()) and all(a==c for a,b,c in sections.values()),(matched,sections)
    verify=w/'verified-reserved';sp.run(['clang','-O2','-I',base/'include',r/'reserved-control.c',archive,'-lm','-o',verify],check=True)
    sp.run([verify],check=True)
    save('placement',dict(padding=delta,member=name,original_functions=len(object_functions(raw)),changed_members=same,layouts=layouts,matching_addresses=matched,section_addresses=sections))
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    program=FixedProgram(w,'att',save);observations={}
    names=['base','base-copy','entry','entry-copy','records','records-copy']
    for key in ref['cases']:
        mode,file,idx,bits=cases[key]
        def timed(label,n):
            cmd=['setarch','x86_64','-R',program.select(label),'private',str(mode),str(n),file,idx,bits]
            return list(map(int,sp.check_output(cmd,text=True).split()))
        n=1
        while min(timed('base',n)[:2])<100000:n*=4
        first=timed('base',n);n=max(1,math.ceil(6e6*n/first[0]));want=timed('base',n)[2:]
        rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key)
        blocks=[]
        for _ in range(21):
            labels=list(names);rng.shuffle(labels);row={}
            for tag in labels+labels[::-1]:
                v=timed(tag,n);assert min(v[:2])>0 and v[2:]==want
                t=row.setdefault(tag,[0,0]);t[0]+=v[0];t[1]+=v[1]
            blocks.append(row)
        observations[key]=dict(reps=n,answer=want,blocks=blocks)
        save('native-placement',observations)
