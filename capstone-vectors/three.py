"""Count successful and rejected visits through the actual release's text paths."""
from pathlib import Path
import hashlib
import json
import platform
import subprocess as sp

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def sha(f):
        return hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*args):
        return sp.check_output(args,text=True).strip()
    def mark(name, signature, index):
        f=base/name
        original=f.read_text()
        assert original.count(signature)==1,(f,signature)
        brace=original.index('\n{\n',original.index(signature))+3
        counter='extern unsigned long long path_count[5];'
        f.write_text(original[:brace]+'\t'+counter+' ++path_count['+str(index)+'];\n'+original[brace:])
    import os,shutil
    for stage in ('base','records'):
        os.symlink(w/'runner',w/('score-'+stage))
    from firmware_inputs import firmware
    fw,index,evidence=firmware(w,{'base':None})
    reference=json.loads((r/'firmware-reference.json').read_bytes())
    assert all(evidence[k]==reference[k] for k in ('source','extents','code_bytes','code_sha256','extent_sha256','records'))
    cases['seabios16/0']=(0,fw,index,'16');save('firmware',evidence)
    # Use the pinned complete .text baselines and both register/operand policies.
    sp.run(['clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',w/'pe32-real-full'],check=True)
    probe=w/'base.so';sp.run(['clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',probe],check=True)
    from static_pe32 import extend
    pe=extend(w,cases,[probe,probe],get,json.loads((r/'published-panels.json').read_bytes()))
    assert len(pe)==4;save('pe32',pe);probe.unlink()
    outputs={}
    control={}
    archives={}
    for traced in (False,True):
        if traced:
            mark('arch/X86/X86MemoryFallback32.c','#ifdef X86_I386_SHARED_IMMEDIATE\nCAPSTONE_INTERNAL CS_PRESERVE_MOST bool\nX86_decodeOutputMiss32(',0)
            mark('arch/X86/X86VectorFallback64.c','\nX86_decodeOutputMiss64(',0)
            mark('arch/X86/X86RegisterFallback32.c','\nX86_decodeRegisterFallback32(',1)
            core=base/'cs.c'
            site='\t\tMCInst_InitX86(&mci);'
            raw=core.read_text()
            assert raw.count(site)==1
            core.write_text(raw.replace(site,'\t\textern unsigned long long path_count[5]; ++path_count[2];\n'+site))
            file=base/'arch/X86/X86Disassembler.c'
            expr='\t\tresult = operands_ready ||'
            body=file.read_text();assert body.count(expr)==1
            file.write_text(body.replace(expr,'\t\textern unsigned long long path_count[5];\n\t\t++path_count[operands_ready ? 3 : 4];\n'+expr))
            src=file.read_text();pin='++path_count[operands_ready ? 3 : 4];';assert src.count(pin)==1
            src=src.replace(pin,pin+"""
        if (!operands_ready && insn.operands) {
            extern unsigned char path_recipe[12];
            for (unsigned i = 0; i < X86_MAX_OPERANDS; ++i) {
                path_recipe[2*i] = insn.operands[i].encoding;
                path_recipe[2*i+1] = insn.operands[i].type;
            }
        }""")
            file.write_text(src)
            sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        archives[str(int(traced))]=sha(lib)
        exe=w/'observe'
        sp.run(['clang++','-O2','-std=c++17','-I',base,'-I',base/'include',r/'records.cpp',lib,*flags,'-o',exe],check=True)
        for case,(mode,raw,ranges,bits) in cases.items():
            if mode:continue
            name=case.rsplit('/',1)[0]
            for api in ('public','private'):
                for kind,detail in [('text','0'),('detail','1')]:
                    key='/'.join((name,api,kind))
                    lines=get(exe,raw,ranges,bits,detail,str(int(api=='private'))).splitlines()
                    summary=list(map(int,lines[0].split()));rows={};recipes={}
                    for line in lines[1:]:
                        col=line.split('\t')
                        if col[0]=='recipe':
                            assert col[1] not in recipes
                            recipes[col[1]]=[int(col[2]),col[3]]
                            continue
                        rows[col[0]]=[*map(int,col[1:7]),col[7] if len(col)>7 else '']
                    assert sum(row[0] for row in rows.values())==sum(summary[:2])
                    basis=[summary,{k:v[0] for k,v in rows.items()}]
                    if traced:
                        assert control[key]==basis,key
                        assert sum(v[0] for v in recipes.values())==sum(z[5] for k,z in rows.items() if k!='(invalid)')
                        outputs[key]=dict(summary=summary,rows=rows,recipes=recipes)
                    else:
                        assert all(row[1:6]==[0,0,0,0,0] for row in rows.values())
                        control[key]=basis
    assert len(outputs)==56 and archives['0']!=archives['1']
    save('counts',outputs)
    save('complete',dict(complete=True,source=json.loads((r/'tree.json').read_bytes()),isa=platform.machine(),archives=archives,keys=len(outputs)))

