from pathlib import Path
import hashlib,os,subprocess as sp
def capture(r,w,src,build,lib,ice,flags,cases,reference,save):
    hdr=src/'arch/X86/X86PackedMemoryOutput.h'
    old=hdr.read_text();mark='\tconst struct X86SimpleOutput *row = &entry->output;'
    assert old.count(mark)==1
    observed='''
    extern void observe_packed_shape(unsigned kind);
    observe_packed_shape(!!insn->detail + 2u*entry->reverse + 4u*vex
#ifdef X86_LEGACY_PACKED_MEMORY
        + 8u
#endif
    );
'''
    def run(*args):sp.run(args,check=True)
    def get(*args,env=None):return sp.check_output(args,env=env,text=True)
    try:
        hdr.write_text(old.replace(mark,observed+mark))
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        obs=w/'observed';run('clang','-std=c11','-O2','-c',r/'counters.c','-o',w/'counter.o')
        run('clang++',w/'driver.o',w/'counter.o',lib,ice,*flags,'-o',obs)
        results={}
        for key,(_,binary,ranges,bits) in cases.items():
            if not key.endswith('/0'):continue
            name=key[:-2]
            for mode in (1,2):
                path=w/'packed-counts.txt';args=['private',str(mode),'1',binary,ranges,bits]
                expected=list(map(int,get(w/'score-records',*args).split()))[2:]
                actual=list(map(int,get(obs,*args,env=dict(os.environ,PACKED_ROW_COUNTS=str(path))).split()))[2:]
                assert expected==actual and len(actual)==4
                raw=[int(v) for v in path.read_text().splitlines()];path.unlink()
                assert len(raw)==16 and all(v%2==0 for v in raw)
                bins=[v//2 for v in raw];assert sum(bins)<=expected[0] and not any(v for i,v in enumerate(bins) if i%2!=int(mode==2))
                results[name+'/'+str(mode)]=dict(shape_bins=bins,records=actual[0],rejected=actual[1],accepted_memories=sum(bins))
        assert len(results)==18 and results['libmvec-amd64/2']['accepted_memories']>0
        for key,row in results.items():
            if key.endswith('/1'):
                q=results[key[:-1]+'2']
                assert row['records']==q['records']
        save('packed-census',results)
    finally:
        hdr.write_text(old);run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        assert hashlib.sha256(lib.read_bytes()).hexdigest()==reference

