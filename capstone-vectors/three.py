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
            f=base/'arch/X86/X86OutputOptions.h';text=f.read_text();marker='#define X86_OUTPUT_UNSUPPORTED(handle, mode_mismatch)'
            assert text.count(marker)==1
            text=text.replace(marker,'#define X86_UNTRACED_OPTIONS(handle, mode_mismatch)')
            index=text.rindex('#endif');text=text[:index]+"""extern bool record_output_check(const char *, const char *, unsigned, bool);
#define X86_OUTPUT_UNSUPPORTED(handle, mode_mismatch) \\
    record_output_check(__BASE_FILE__, __FILE__, __LINE__, X86_UNTRACED_OPTIONS(handle, mode_mismatch))
"""+text[index:]
            f.write_text(text);f=base/'cs.c';text=f.read_text();mark='MCInst_InitX86(&mci);';assert text.count(mark)==1
            f.write_text(text.replace(mark,'extern unsigned long long path_count[5]; ++path_count[2]; '+mark))
            sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        archives[str(int(traced))]=sha(lib)
        if not traced:assert archives['0']==json.loads((r/'measured-base.json').read_bytes())['archive']
        exe=w/'guard-census'
        sp.run(['clang++','-O2','-std=c++17','-I',base,'-I',base/'include',r/'guard-census.cpp',lib,*flags,'-o',exe],check=True)
        for name_mode,(mode,raw,idx,bits) in cases.items():
            if mode!=0:continue
            name=name_mode.rsplit('/',1)[0]
            for route in (1,):
                for detail in (0,):
                    key='/'.join([name,str(route),str(detail)])
                    lines=get(exe,raw,idx,bits,str(detail),str(route)).splitlines()
                    record=list(map(int,lines[0].split()));hist={};sites={};chains={}
                    for line in lines[1:]:
                        parts=line.split()
                        if parts[0]=='hist':hist['/'.join(parts[1:5])]=int(parts[5])
                        elif parts[0]=='path':
                            chain=' '.join(parts[1:4]);assert chain not in chains
                            chains[chain]=int(parts[4])
                        else:
                            assert parts[0]=='site' and parts[1] not in sites;sites[parts[1]]=list(map(int,parts[2:]))
                    assert sum(hist.values())==sum(record[:2])
                    if traced:
                        assert control[key]==record and sum(sum(v) for v in sites.values())==sum(int(k.split('/')[0])*n for k,n in hist.items())
                        outputs[key]=dict(summary=record,hist=hist,sites=sites,chains=chains)
                    else:
                        assert not sites and all(k.startswith('0/0/0/') for k in hist);control[key]=record
        save('partial-'+str(int(traced)),dict(keys=len(control),observed=len(outputs)))
    assert len(outputs)==14 and archives['0']!=archives['1']
    save('counts',outputs);save('complete',dict(complete=True,source=json.loads((r/'tree.json').read_bytes()),isa=platform.machine(),archives=archives,keys=len(outputs)))
