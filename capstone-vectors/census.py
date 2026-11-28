from pathlib import Path
import subprocess,json

def census(r,base,w,build,lib,rev,cases,save):
    def run(*a):subprocess.run(a,check=True)
    f='arch/X86/X86SimpleOutputImpl.h';source=base/f
    run('git','-C',base,'restore','--worktree','--staged','--source='+rev,'--',f)
    clean=source.read_bytes()
    before='\t\tif (target <= HEX_THRESHOLD) {'
    hook='''#ifdef X86_FIXED_OUTPUT
		extern void count_fixed_target(unsigned wide, uint64_t value);
		count_fixed_target(X86_FIXED_WIDE, target);
#endif
'''
    try:
        s=source.read_text();assert s.count(before)==1;source.write_text(s.replace(before,hook+before))
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        c=(r/'export.c').read_text()+'''
uint64_t branch_observations[2][17];
void count_fixed_target(unsigned wide, uint64_t value)
{
    unsigned digits = 0;
    if (value > 9) {
        do { ++digits; value >>= 4; } while (value);
    }
    ++branch_observations[wide][digits];
}
'''
        wrapper=w/'counted.c';wrapper.write_text(c);counted=w/'counted.so'
        run('clang','-fPIC','-shared','-I',base/'include',wrapper,'-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-o',counted)
        s=(r/'records-fixed.cpp').read_text()
        a='  for(unsigned config=0;config<4;++config){';assert s.count(a)==1
        s=s.replace(a,'''  auto counters=static_cast<uint64_t (*)[17]>(dlsym(b.lib,"branch_observations"));
  if(!counters)return 37;
  for(unsigned config=0;config<4;++config){
    std::memset(counters,0,2*17*sizeof(uint64_t));''')
        a='    a.release(x,1);';assert s.count(a)==1
        s=s.replace(a,'''    for(unsigned width=0;width<2;++width){
      for(unsigned digit=0;digit<17;++digit) std::printf("%" PRIu64 " ",counters[width][digit]);
      std::puts("");
    }
'''+a)
        probe=w/'counted.cpp';probe.write_text(s);run('clang++','-O2','-std=c++17','-I',base/'include',probe,'-ldl','-o',w/'census')
        result={}
        for key,(mode,raw,spans,bits) in cases.items():
            if mode!=1:continue
            lines=subprocess.check_output([w/'census',w/'base.so',counted,raw,spans,bits],text=True).splitlines()
            rows=[list(map(int,s.split()))for s in lines[:8]];counts=[list(map(int,s.split()))for s in lines[8:]]
            assert len(rows)==8 and all(len(z)==17 for z in rows) and len(counts)==4
            active=1 if bits=='64' else 0
            assert all(sum(rows[2*i+1-active])==0 for i in range(4)) and sum(rows[active])<=counts[0][1]
            result[key.rsplit('/',1)[0]]=dict(target_bits=bits,counts=counts,histogram=rows,units='hex digits, bucket 0 for decimal targets 0..9; Intel text then detail, AT&T text then detail; two widths per configuration')
        assert len(result)==6;save('actual-branch-targets',result)
    finally:
        source.write_bytes(clean)
        assert subprocess.check_output(['git','-C',base,'diff','--name-only']).strip()==b''

