from pathlib import Path
import hashlib,json,platform,subprocess as sp
def group(r,w,source,build,archive,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def get(*a):return sp.check_output(a,text=True).strip()
    def run(*a):sp.run(a,check=True)
    isa=platform.machine();src=rd(r/'source.json')
    base=rd(r/'base-images.json')[isa];assert get('git','-C',source,'write-tree')==src['base']['tree'] and sha(archive)==base['archive']
    def link(n):
        so=w/(n+'.so')
        run('clang','-O2','-shared','-fPIC','-I',source/'include',r/'export.c','-Wl,--whole-archive',archive,'-Wl,--no-whole-archive','-lm','-o',so)
        return so
    ref=link('original')
    unit=source/'cs.c';before=unit.read_text();a='/* Keep the full decoder';b='\t\tMCInst_InitX86(&mci);'
    assert before.count(a)==before.count(b)==1
    counter='static uint64_t diagnostic_full_records;\nCAPSTONE_EXPORT uint64_t capstone_diagnostic_full_records(void) { return diagnostic_full_records; }\n'
    members=lambda:{n:hashlib.sha256(sp.check_output(['ar','p',archive,n])).hexdigest() for n in get('ar','t',archive).splitlines()}
    original=members()
    try:
        unit.write_text(before.replace(a,counter+a).replace(b,'\t\t++diagnostic_full_records;\n'+b))
        run('cmake','--build',build,'--parallel','4','--target','capstone_static');counted=link('counted')
        changed=members();assert set(original)==set(changed) and [n for n in original if original[n]!=changed[n]]==['cs.c.o']
    finally:unit.write_text(before)
    exe=w/'census';run('clang++','-O2','-std=c++17','-I',source/'include',r/'fallback-census.cpp','-ldl','-o',exe)
    out={}
    for key,(mode,raw,index,bits) in cases.items():
        if not mode:continue
        rows={}
        for entry in ('public','private'):
            lines=get(exe,ref,counted,raw,index,bits,str(int(mode==2)),entry).splitlines()
            ident,*tot=lines[0].split('\t');cnt=list(map(int,tot));assert ident=='TOTAL' and cnt[0]>0
            forms={}
            for line in lines[1:]:
                k,total,full,example=line.split('\t');forms[k]=[int(total),int(full),example]
            assert sum(x[0] for x in forms.values())==cnt[0] and sum(x[1] for x in forms.values())==cnt[2]
            if entry=='public':assert cnt[0]==cnt[2]
            rows[entry]=dict(total=cnt,forms=forms)
        assert rows['public']['total'][:2]==rows['private']['total'][:2]
        assert {k:v[0] for k,v in rows['public']['forms'].items()}=={k:v[0] for k,v in rows['private']['forms'].items()}
        out[key]=rows;save('forms',out)
    assert len(out)==18
    save('complete',dict(complete=True,isa=isa,cases=len(out),source=src,original_archive=base['archive'],original_module=sha(ref),instrumented_module=sha(counted),changed=['cs.c.o']))
