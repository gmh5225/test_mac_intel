import hashlib,subprocess as sp
def count_ifma(r,w,base,build,archive,tag,img,cases,save):
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*args):sp.run(args,check=True)
    def get(*args):return sp.check_output(args,text=True).strip()
    unit=base/'cs.c';before=unit.read_text()
    marker='/* Keep the full decoder';init='\t\tMCInst_InitX86(&mci);'
    assert before.count(marker)==before.count(init)==1 and sha(archive)==img['archive']
    counter='static uint64_t diagnostic_full_records;\nCAPSTONE_EXPORT uint64_t capstone_diagnostic_full_records(void) { return diagnostic_full_records; }\n'
    counted=w/('instrumented-'+tag+'.so')
    try:
        unit.write_text(before.replace(marker,counter+marker).replace(init,'\t\t++diagnostic_full_records;\n'+init))
        run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        assert sha(archive)!=img['archive']
        run('clang','-O2','-shared','-fPIC','-I',base/'include',r/'export.c','-Wl,--whole-archive',archive,'-Wl,--no-whole-archive','-lm','-o',counted)
    finally:
        unit.write_text(before);run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        assert sha(archive)==img['archive']
    exe=w/'fallback-census'
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'fallback-census.cpp','-ldl','-o',exe)
    mode,data,index,bits=cases['openssl-ifma/2'];rows={}
    for api in ('public','private'):
        first,*rest=get(exe,w/(tag+'.so'),counted,data,index,bits,'1',api).splitlines()
        label,*values=first.split('\t');tot=list(map(int,values));assert label=='TOTAL' and tot[:2]==[3277,0]
        forms={};misses={}
        for line in rest:
            name,n,m,example=line.split('\t');forms[name]=int(n);misses[name]=int(m)
        assert sum(forms.values())==tot[0] and sum(misses.values())==tot[2]
        rows[api]=dict(total=tot,forms=forms,misses=tot[2],indexed_misses=sum(v for k,v in misses.items() if k.startswith('vmovapd|VEX3.1.5.28|mem') and '/idx' in k),full=misses)
    assert rows['public']['forms']==rows['private']['forms']
    save('index-fallback-'+tag,rows)
    counted.unlink()

