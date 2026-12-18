def layout(w,save):
    import hashlib
    from elftools.elf.elffile import ELFFile
    def sha(s):return hashlib.sha256(s).hexdigest()
    def info(exe):
        with exe.open('rb') as file:
            elf=ELFFile(file)
            assert elf['e_type']=='ET_EXEC'
            sizes={s.name:[s['sh_addr'],s['sh_size'],sha(s.data())]for s in elf.iter_sections()if s['sh_flags']&2 and s['sh_type']!='SHT_NOBITS'}
            funcs={}
            for symbol in elf.get_section_by_name('.symtab').iter_symbols():
                sec=symbol['st_shndx']
                if symbol['st_info']['type']!='STT_FUNC' or not symbol['st_size'] or not isinstance(sec,int):continue
                s=elf.get_section(sec);addr=symbol['st_value'];size=symbol['st_size']
                off=addr-s['sh_addr']
                if not (0<=off and off+size<=s['sh_size']):continue
                file.seek(s['sh_offset']+off);raw=file.read(size)
                assert len(raw)==size
                funcs.setdefault(symbol.name,[]).append([addr,size,s.name,sha(raw)])
            return sizes,funcs
    def unchanged(path,dest):
        with path.open('rb')as file:
            elf=ELFFile(file);tab=elf.get_section_by_name('.symtab')
            sec=elf.get_section_by_name('.cs_x86_i386_text')
            fn,=tab.get_symbol_by_name('tryOutput32')
            writer,=tab.get_symbol_by_name(dest)
            off=fn['st_value']-sec['sh_addr']+1552
            raw=sec.data()
            assert raw[off-1]==0xe8 and fn['st_size']==2292
            assert fn['st_value']+1556+int.from_bytes(raw[off:off+4],'little',signed=True)==writer['st_value']
            if dest=='X86_writeAdmittedVector32':
                tail=elf.get_section_by_name('.cs_x86_pe32_vex_register').data()
                shared,=tab.get_symbol_by_name('writeVexRegisterOutput')
                assert len(tail)==19 and tail[14]==0xe9
                assert writer['st_value']+19+int.from_bytes(tail[15:19],'little',signed=True)==shared['st_value']
            return raw[:off]+raw[off+4:]
    result={}
    for tool in ['decoder-compare','decoder-snapshot']:
        assert unchanged(w/'compare-parent'/tool,'X86_writeVectorOutput')==unchanged(w/'compare-entry'/tool,'X86_writeAdmittedVector32')
        a,f=info(w/'compare-parent'/tool)
        b,g=info(w/'compare-entry'/tool)
        def diff(x,y):return {k:[x.get(k),y.get(k)]for k in sorted(x.keys()|y.keys())if x.get(k)!=y.get(k)}
        result[tool]=dict(sections=diff(a,b),functions=diff(f,g),count=[len(f),len(g)])
    save('layout',result)
