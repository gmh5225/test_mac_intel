import hashlib, subprocess as sp
def audit(r,w,base,build,lib,cases,save):
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    def rebuild():run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    f=base/'arch/X86/X86DisassemblerDecoder.c';t=f.read_text();raw=hashlib.sha256(lib.read_bytes()).digest()
    where='/* Private result of the direct scan entry. */';test='legacyTerminalDecision(insn, sizeOverrides, false);';assert t.count(where)==t.count(test)==1
    t0=t.replace(where,'static uint64_t qualified_count;\nCAPSTONE_EXPORT uint64_t qualified16(void) { return qualified_count; }\n'+where)
    try:
        f.write_text(t0.replace(test,test+'\n\t\tif (decision && sizeOverrides) ++qualified_count;'));rebuild()
        assert hashlib.sha256(lib.read_bytes()).digest()!=raw
        run('clang','-shared','-fPIC','-O2','-I',base/'include',r/'export.c','-Wl,--whole-archive',lib,'-Wl,--no-whole-archive','-lm','-o',w/'instrument.so')
    finally:
        f.write_text(t);rebuild();assert hashlib.sha256(lib.read_bytes()).digest()==raw
    counts={};records={}
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'count-entry.cpp','-ldl','-o',w/'count-entry')
    run('clang++','-O2','-std=c++17','-I',base/'include',r/'firmware-records.cpp','-ldl','-o',w/'firmware-records')
    for name in ('seabios16','mbr','gptmbr','putty-dos-stub'):
        _,data,index,bits=cases[name+'/0'];assert bits=='16'
        for style in range(8):
            engine='public' if style>=4 else 'private';syntax='att' if style&2 else 'intel';details=str(style&1);key=name+'/'+str(style)
            out=get(w/'count-entry',w/'base.so',w/'instrument.so',data,index,'16',details,engine,syntax,'qualified16').splitlines()
            head=out[0].split();assert head[0]=='TOTAL' and len(head)==5
            ok,bad,hits,rejected=map(int,head[1:]);assert ok>0 and 0<=hits<=ok and 0<=rejected<=bad
            if name=='seabios16':assert ok==8709 and bad==0 and hits==5153
            counts[key]=dict(accepted=ok,rejected=bad,hits=hits,rejected_hits=rejected)
            row=list(map(int,get(w/'firmware-records',w/'base.so',w/'records.so',data,index,'16',str(style)).split()))
            assert row[0]==ok and row[1]==bad,(key,head,row)
            records[key]=row
    save('firmware-counts',counts);save('firmware-records',records);(w/'instrument.so').unlink()
