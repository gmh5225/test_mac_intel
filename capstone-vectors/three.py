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
    outputs={}
    control={}
    archives={}
    for traced in (False,True):
        if traced:
            mark('arch/X86/X86MemoryFallback32.c','\nX86_decodeOutputMiss32(',0)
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
                    summary=list(map(int,lines[0].split()));rows={}
                    for line in lines[1:]:
                        col=line.split('\t')
                        rows[col[0]]=[*map(int,col[1:7]),col[7] if len(col)>7 else '']
                    assert sum(row[0] for row in rows.values())==sum(summary[:2])
                    basis=[summary,{k:v[0] for k,v in rows.items()}]
                    if traced:
                        assert control[key]==basis,key
                        outputs[key]=dict(summary=summary,rows=rows)
                    else:
                        assert all(row[1:6]==[0,0,0,0,0] for row in rows.values())
                        control[key]=basis
    assert len(outputs)==36 and archives['0']!=archives['1']
    save('counts',outputs)
    save('complete',dict(complete=True,source=json.loads((r/'tree.json').read_bytes()),isa=platform.machine(),archives=archives,keys=len(outputs)))

