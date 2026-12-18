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
    def outside(path):
        with path.open('rb')as f:
            elf=ELFFile(f);tab=elf.get_section_by_name('.symtab')
            sec=elf.get_section_by_name('.cs_x86_att_legacy32')
            fn,=tab.get_symbol_by_name('X86_writeATT32Legacy')
            pos=fn['st_value']-sec['sh_addr'];raw=sec.data()
            assert fn['st_size'] in [2660,2660]and 0==pos and pos+2660<=len(raw)
            assert len(raw)==7457
            assert sha(raw[2672:7280])==['d9b4e790d5a1972884c19ffa53cc72bda91a4595571eb0def07cba9ec07d692c', '31ca00882f7a27eda0acf73fa1d0e6693ed03f8b290f102387d62bea530998b3'][int(path.parent.name=='compare-entry')]
            return sha(raw[2660:2672]+raw[6512:])
    result={}
    for tool in ['decoder-compare','decoder-snapshot']:
        assert outside(w/'compare-parent'/tool)==outside(w/'compare-entry'/tool)
        a,f=info(w/'compare-parent'/tool)
        b,g=info(w/'compare-entry'/tool)
        def diff(x,y):return {k:[x.get(k),y.get(k)]for k in sorted(x.keys()|y.keys())if x.get(k)!=y.get(k)}
        result[tool]=dict(sections=diff(a,b),functions=diff(f,g),count=[len(f),len(g)])
    save('layout',result)
