from pathlib import Path
import hashlib,json,subprocess as sp
def measure(r,w,base,build,lib,flags,save,cases,tag):
    run=lambda *a:sp.run(a,check=True)
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    ref=json.loads((r/'evex-ranges.json').read_bytes())
    proof=json.loads((r/'evex-census.json').read_bytes());digest=sha(lib)
    _,raw,_,bits=cases['libmvec-amd64/0'];assert str(bits)=='64' and sha(Path(raw))==proof['program']['text_sha256']
    source=base/'arch/X86/X86EvexMemoryRecord.h';old=source.read_bytes()
    mark=b'\tinsn->id = row->id;';assert old.count(mark)==1
    body=b"""extern unsigned long long displacement_bins[2][3][9];
    unsigned magnitude = displacement < 0 ? 0u - (uint32_t)displacement : (uint32_t)displacement;
    unsigned digits = 0;
    while (magnitude) { ++digits; magnitude >>= 4; }
    ++displacement_bins[indexed][disp_size == 4 ? 2 : disp_size][digits];
"""
    core=base/'cs.c';oldcore=core.read_bytes();init=b'MCInst_InitX86(&mci);';assert oldcore.count(init)==1
    control=json.loads((r/'matched-full.json').read_bytes())
    out={}
    try:
        source.write_bytes(old.replace(mark,body+mark))
        core.write_bytes(oldcore.replace(init,b'extern unsigned long long full_calls; ++full_calls; '+init))
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        exe=w/'admissions';run('clang++','-std=c++17','-O2','-I',base/'include',r/'admissions.cpp',lib,*flags,'-o',exe)
        for key,groups in ref.items():
            mode=key.rsplit('/',1)[1]
            for group,rows in groups.items():
                path=w/('evex-'+group+'-'+mode+'.tsv');path.write_text(''.join('%d %d %d\n'%tuple(row) for row in rows));assert sha(path)==proof['range_hashes'][key][group]
                lines=sp.check_output([exe,raw,path,mode],text=True).splitlines();data=list(map(int,lines[0].split()))
                misses={key:int(n) for n,key in (line.split() for line in lines[1:])}
                want=control[key]['groups'][group]
                original=json.loads((r/'original-admissions.json').read_bytes())[key+'/'+group]['evex_fallbacks']
                assert all(n<=original.get(k,0) for k,n in misses.items())
                fallback_count=data[-1]
                assert fallback_count-want['full']==sum(misses.values())-sum(original.values())
                if tag=='base':assert misses==original and fallback_count==want['full']
                expected={'base':(55,6),'entry':(38,6),'records':(0,0)}[tag][int(group=='low')]
                remaining=sum(n for k,n in misses.items() if k.startswith(('vfmadd213pd/','vfmadd213ps/')) and '/mem1/' in k)
                assert remaining==expected,(tag,key,group,remaining,expected)
                data.pop()
                assert len(data)==55 and data[0]==4096 and 0<sum(data[1:])<=proof['matched'][key][group]['evex-memory']
                out[key+'/'+group]=dict(instructions=data[0],full=fallback_count,evex_fallbacks=misses,counts=[[[data[1+a*27+b*9+c] for c in range(9)] for b in range(3)] for a in range(2)])
    finally:
        run('git','-C',base,'checkout-index','--force','--index','--',source.relative_to(base),core.relative_to(base))
        assert source.read_bytes()==old and core.read_bytes()==oldcore
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    assert sha(lib)==digest
    save('admissions-'+tag,out)
