import hashlib,io,json,struct,subprocess as sp,zipfile
from static_pe32 import FILES,URL,PACKAGE
def inputs(w):
    digest=lambda data:hashlib.sha256(data).hexdigest()
    data=sp.check_output(['curl','-fsSL','--retry','3','--max-time','150',URL]);assert digest(data)==PACKAGE
    with zipfile.ZipFile(io.BytesIO(data)) as pack:
        member,rev,length,section=FILES['cpython-pe32'];blob=pack.read(member);assert digest(blob)==rev
        pe=struct.unpack_from('<I',blob,0x3c)[0];opt=pe+24;machine,n,_,_,_,opts,_=struct.unpack_from('<HHIIIHH',blob,pe+4);assert machine==0x14c
        sec,=[i for i in range(opt+opts,opt+opts+n*40,40) if blob[i:i+8].rstrip(bytes(1))==b'.text']
        vs,rva,raw,start=struct.unpack_from('<4I',blob,sec+8);text=blob[start:start+min(vs,raw)];assert len(text)==length and digest(text)==section
        f=w/'cpython-census.text';f.write_bytes(text);index=w/'cpython-census.tsv';index.write_text(f'0 {length} {struct.unpack_from("<I",blob,opt+28)[0]+rva}\n')
        return f,index
def count(r,w,base,build,archive,tag,img,save,corpus):
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    unit=base/'cs.c';before=unit.read_text();key='/* Keep the full decoder';init='\t\tMCInst_InitX86(&mci);';assert before.count(init)==before.count(key)==1 and sha(archive)==img['archive']
    counted=w/('instrumented-'+tag+'.so')
    try:
        unit.write_text(before.replace(key,'static uint64_t diagnostic_full_records;\nCAPSTONE_EXPORT uint64_t capstone_diagnostic_full_records(void) { return diagnostic_full_records; }\n'+key).replace(init,'\t\t++diagnostic_full_records;\n'+init))
        run('cmake','--build',build,'--parallel','4','--target','capstone_static');assert sha(archive)!=img['archive']
        run('clang','-O2','-shared','-fPIC','-I',base/'include',r/'export.c','-Wl,--whole-archive',archive,'-Wl,--no-whole-archive','-lm','-o',counted)
    finally:
        unit.write_text(before);run('cmake','--build',build,'--parallel','4','--target','capstone_static');assert sha(archive)==img['archive']
    exe=w/'acc-census';run('clang++','-O2','-std=c++17','-I',base/'include',r/'fallback-census.cpp','-ldl','-o',exe)
    f,idx=corpus;first,*rest=get(exe,w/(tag+'.so'),counted,f,idx,'32','1','private').splitlines()
    label,*n=first.split('\t');v=list(map(int,n));assert label=='TOTAL' and v[:2]==[972169,451]
    form={}
    for line in rest:
        k,n,miss,example=line.split('\t');form[k]=[int(n),int(miss),example]
    assert sum(x[0] for x in form.values())==v[0] and sum(x[1] for x in form.values())==v[2]
    save('acc-census-'+tag,dict(totals=v,forms=form));counted.unlink()

