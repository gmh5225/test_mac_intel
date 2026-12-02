from pathlib import Path
import hashlib,json,shlex,subprocess as sp
def measure(r,w,src,build,lib,stage,cases,save):
    get=lambda *args:sp.check_output(args,text=True)
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    sha=lambda:hashlib.sha256(lib.read_bytes()).hexdigest()
    before=sha();decoder=src/'arch/X86/X86DisassemblerDecoder.c'
    orig=decoder.read_text()
    cmd,=[x for x in json.loads((build/'compile_commands.json').read_bytes())if Path(x['file']).name==decoder.name]
    defines=[v for v in shlex.split(cmd['command'])if v.startswith('-D')]
    so=w/('raw-'+stage+'.so');get('clang','-shared','-fPIC','-O2',*defines,'-I',src,'-I',src/'include',r/'raw.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',so)
    if stage=='base':get('clang++','-std=c++17','-O2','-I',src/'include',r/'raw_compare.cpp','-ldl','-o',w/'raw-check')
    else:
        pair=[w/'raw-base.so',so];res=list(map(int,get(w/'raw-check',*pair).split()))
        assert res[0]==2359296;save('raw-state-'+stage,res)
    try:
        def one(a,b):
            nonlocal s
            assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
        s=orig
        p=s.rindex('#if defined(_MSC_VER)',0,s.index('getIDWithAttrMask(uint16_t *instructionID, struct InternalInstruction *insn,'))
        s=s[:p]+'static unsigned id_calls, repeated_modrm;\nunsigned long long id_census[2][8][8];\n'+s[p:]
        mark='\tconst struct ModRMDecision *decision = getModRMDecision(\n\t\tinsn->opcodeType, contextForAttrs(attrMask), insn->opcode);'
        one(mark,'\t++id_calls;\n'+mark)
        mark='\tif (hasModRMExtension && readModRM(insn))';one(mark,'\trepeated_modrm += hasModRMExtension && insn->consumedModRM;\n'+mark)
        mark='\tif (getID(insn, mode) || insn->instructionID == 0 || checkPrefix(insn))\n\t\treturn X86_SCAN_INVALID;'
        one(mark,'\tid_calls = repeated_modrm = 0;\n'+mark+'''
	if (fullMCInst && (insn->vectorExtensionType == TYPE_VEX_2B || insn->vectorExtensionType == TYPE_VEX_3B)) {
		if (id_calls>=8 || repeated_modrm>=8) abort();
		++id_census[insn->vectorExtensionType==TYPE_VEX_3B][id_calls][repeated_modrm];
	}''')
        decoder.write_text(s);rebuild();exe=w/'id-probe'
        get('clang','-std=c11','-O2','-I',src/'include',r/'id-probe.c',lib,'-lm','-o',exe)
        records={}
        for key,(mode,f,ix,bits)in cases.items():
            lines=get(exe,f,ix,bits,str(mode)).splitlines();obs=list(map(int,lines[0].split()))[:3]
            entries=[list(map(int,x.split()))for x in lines[1:]]
            records[key]=dict(records=obs,vex_records=sum(n for _,c,a,n in entries),id_lookups=sum(c*n for _,c,a,n in entries),repeated_modrm=sum(a*n for _,c,a,n in entries))
        save('id-census-'+stage,records)
    finally:
        decoder.write_text(orig);get('git','-C',src,'update-index','--refresh');rebuild();assert sha()==before

