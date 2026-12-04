def count_readers(r,w,base,build,lib,flags,save,cases):
    import hashlib,json,subprocess as sp
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    source=base/'arch/X86/X86DisassemblerDecoder.c';core=base/'cs.c';original=source.read_text();old_core=core.read_text()
    pre='// dbgprintf(insn, "readSIB()");';mark='MCInst_InitX86(&mci);';assert original.count(pre)==old_core.count(mark)==1
    counts={};images={};exe=w/'census';release=sha(lib)
    for traced in (False,True):
        if traced:
            src='''extern uint64_t sib_counts[2][3][4];
	const unsigned m = modFromModRM(insn->modRM);
	if (m < 3) {
		const size_t remaining = insn->codeSize - insn->readerCursor;
		unsigned width = m == 2 ? 4 : m;
		if (!m && remaining && (insn->code[insn->readerCursor] & 7) == 5)
			width = 4;
		const unsigned state = materialize && (insn->consumedSIB || insn->consumedDisplacement) ? 2 :
			remaining <= width ? 1 : !m && width ? 3 : 0;
		++sib_counts[materialize][m][state];
	}'''
            source.write_text(original.replace(pre,src));core.write_text(old_core.replace(mark,'extern uint64_t full_entries; ++full_entries; '+mark));sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        sp.run(['clang++','-O2','-std=c++17','-I',base,'-I',base/'include',r/'census.cpp',lib,*flags,'-o',exe],check=True);images[str(int(traced))]={'archive':sha(lib),'program':sha(exe)}
        for k,(mode,data,idx,bits) in cases.items():
            if mode:continue
            for route in (0,1,2):
                for detail in (0,1):
                    key='/'.join([k.rsplit('/',1)[0],str(route),str(detail)])
                    v=list(map(int,sp.check_output([exe,data,idx,bits,str(route),str(detail)],text=True).split()));assert len(v)==28 and v[0]>0
                    if traced:assert v[:3]==counts[key][:3],(key,v,counts[key])
                    else:assert not any(v[3:])
                    counts[key]=v
    assert len(counts)==84 and any(v[4+12+4]>0 for v in counts.values())
    source.write_text(original);core.write_text(old_core);sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    assert sha(lib)==release
    save('complete',dict(complete=True,counts=counts,images=images,source=json.loads((r/'source.json').read_bytes())['base']))
