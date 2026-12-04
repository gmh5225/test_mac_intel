from elftools.elf.elffile import ELFFile
import hashlib,shutil
def matched(w,save):
    def load(path):
        with path.open('rb') as stream:
            elf=ELFFile(stream);sections={s.name:(s['sh_addr'],s['sh_offset'],s.data()) for s in elf.iter_sections() if s['sh_flags']&2 and s['sh_type']!='SHT_NOBITS'}
            symbols=elf.get_section_by_name('.symtab');rows=symbols.get_symbol_by_name('x86_memory_immediate_rows') or [];table=None
            if rows:
                sym,=rows;sec=elf.get_section(sym['st_shndx']);assert sym['st_size']==256*3;off=sym['st_value']-sec['sh_addr'];table=sec['sh_offset']+off
            selected={}
            for k in ('X86_scanNativeBatch','cs_disasm_iter','cs_decode_full_insn_body','X86_disasmIterText','tryOutput64'):
                aa=symbols.get_symbol_by_name(k) or []
                for sym in aa:
                    sec=elf.get_section(sym['st_shndx']);a=sym['st_value']-sec['sh_addr'];selected[k]=dict(address=sym['st_value'],size=sym['st_size'],sha256=hashlib.sha256(sec.data()[a:a+sym['st_size']]).hexdigest())
            return sections,table,selected
    data={k:load(w/('score-'+k)) for k in ('base','control','records')};real=w/'score-records';other=w/'score-control';raw=real.read_bytes();offset=data['records'][1];assert offset is not None
    before=raw[offset:offset+768];assert before[198*3:200*3]==bytes([176,235,235,177,236,249]) and before[246*3:247*3]==bytes([172,231,231])
    neutral=bytearray(raw);neutral[offset+246*3:offset+247*3]=bytes(3)
    a,b=data['control'][0],data['records'][0];different={}
    for k in sorted(a.keys()|b.keys()):
        if a.get(k)==b.get(k):continue
        if k in a and k in b and a[k][:2]==b[k][:2] and len(a[k][2])==len(b[k][2]):
            different[k]=sum(x!=y for x,y in zip(a[k][2],b[k][2]))
        else:different[k]='layout'
    marker=hashlib.sha256(other.read_bytes()).hexdigest()
    # Both timings use exactly the same bytes, addresses and build ID apart from the three source-audited data bytes.
    other.write_bytes(neutral);shutil.copy2(other,w/'score-control-copy')
    assert [i for i,(x,y) in enumerate(zip(raw,other.read_bytes())) if x!=y]==[offset+246*3+i for i in range(3)]
    save('elf-control',dict(offset=offset+246*3,source_bytes=[172,231,231],built_control=marker,timed_control=hashlib.sha256(neutral).hexdigest(),built_differences=different,symbols={k:v[2] for k,v in data.items()}))
