def capture(w,save,get,run,fixture):
    import hashlib,re,shutil
    from elftools.elf.elffile import ELFFile
    from pathlib import Path
    src=w/'seabios';rev='b52ca86e094d19b58e2304417787e96b940e39c6'
    run('git','init','-q',src)
    run('git','-C',src,'fetch','-q','--depth=1','https://github.com/coreboot/seabios.git','refs/tags/rel-1.17.0')
    run('git','-C',src,'checkout','--detach','-q','FETCH_HEAD')
    assert get('git','-C',src,'rev-parse','HEAD').strip()==rev
    run('make','-j2','PYTHON=python3','CC=gcc','HOSTCC=gcc','EXTRAVERSION=-capstone-bench','out/bios.bin',cwd=src)
    rom=(src/'out/bios.bin').read_bytes();load=0x100000-len(rom);found={};previous_ranges=[]
    for filename,base,bits in [('rom16.o',0xf0000,16),('rom32seg.o',0xf0000,32),('rom.o',0,32)]:
        elfpath=src/'out'/filename
        with elfpath.open('rb') as f:
            elf=ELFFile(f);sym=elf.get_section_by_name('.symtab');spans=sorted((s['st_value'],s['st_size'],s.name) for s in sym.iter_symbols() if s['st_info']['type']=='STT_FUNC' and s['st_size'] and isinstance(s['st_shndx'],int) and elf.get_section(s['st_shndx'])['sh_flags']&4)
        mapped=[(base+a-load,base+a+n-load) for a,n,_ in spans]
        rows=get('objdump','-d','-w','-M','i8086' if bits==16 else 'i386',elfpath).splitlines()
        for row in rows:
            m=re.fullmatch(r'\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} )+)\s*([^\t].*)',row)
            if not m or not re.search(r'\b(?:ins|stos|scas)[bwl]?\b',m[3]):continue
            addr=int(m[1],16);code=bytes.fromhex(m[2]);off=base+addr-load
            symbols=[name for a,n,name in spans if a<=addr and addr+len(code)<=a+n]
            if not symbols or not code or code[-1] not in (0x6c,0x6d,0xaa,0xab,0xae,0xaf):continue
            if not (0<=off<=len(rom)-len(code)) or rom[off:off+len(code)]!=code:continue
            if off in found or any(off < end and start < off+len(code) for start,end in previous_ranges):continue
            found[off]=dict(offset=off,address=addr,elf=filename,bits=bits,bytes=code.hex(),symbols=symbols,disassembly=m[3].strip())
        previous_ranges.extend(mapped)
    assert found, 'No port input located in a ROM-backed executable function'
    subject=sorted(found.values(),key=lambda x:x['offset'])
    inp=''.join(f"{i} {v['bits']} {v['bytes']}\n"for i,v in enumerate(subject)).encode()
    import subprocess as sp
    values={}
    for tag in ('base','fixed'):
        values[tag]=[list(map(int,row.split())) for row in sp.check_output([w/('string-'+tag)],input=inp).splitlines()]
    improvements=0
    for pos,(old,new) in enumerate(zip(values['base'],values['fixed'])):
        i,a,t,size,ident,ops,name,rr,ww,dup=new
        rec=subject[i];code=bytes.fromhex(rec['bytes']);b=rec['bits'];override=0x67 in code[:-1]
        width={16:(2,4),32:(4,2)}[b][override];ix={2:8,4:16}[width]
        assert ('(%edi)' if width==4 else '(%di)') in rec['disassembly'],rec
        assert size==len(code) and old[:7]==new[:7] and rr==(old[7]&~0x38)|ix and ww==(old[8]&~0x38)|ix
        improvements+=old!=new
    assert len(values['fixed'])==4*len(subject) and improvements>0
    save('firmware-port-input',dict(revision=rev,rom=hashlib.sha256(rom).hexdigest(),instructions=subject,traces=values,corrected=improvements))
    shutil.rmtree(src)

