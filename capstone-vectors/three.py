"""Count actual public-iterator trips past its first decision and match native scan records, without timing the instrumented image."""
from pathlib import Path
import hashlib,json,platform,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def g(*args):return sp.check_output(args,text=True).strip()
    def artifact(f):return hashlib.sha256(f.read_bytes()).hexdigest()
    def replace_one(s,old,new):assert s.count(old)==1,old;return s.replace(old,new)
    original_hash=artifact(lib)
    f=base/'arch/X86/X86DisassemblerDecoder.c';original=f.read_text()
    source=replace_one(original,'static CS_PRESERVE_MOST bool\ndecodeScanResultGeneric(','static CS_PRESERVE_MOST bool\ndecodeScanResultGeneric(')
    decl='unsigned long long measured_scan_steps[3];\n'
    start=source.index('decodeScanResultGeneric(csh ud,')
    boundary=source.rindex('#if defined(_MSC_VER)',0,start)
    source=source[:boundary]+decl+source[boundary:]
    for name,index in [('decodeScanResultGeneric(csh ud,',2),('getInstructionScanResultAfterInitial(csh ud,',1),('X86_DECODE_INLINE bool decodeIteratorScan(cs_struct *handle,',0)]:
        matches=[];pos=0
        while True:
            a=source.find(name,pos)
            if a<0:break
            body=source.find('\n{',a);semicolon=source.find(';',a)
            if body>=0 and (semicolon<0 or body<semicolon):matches.append(body+2)
            pos=a+len(name)
        assert len(matches)==1,(name,matches)
        i=matches[0];source=source[:i]+'\n\t++measured_scan_steps['+str(index)+'];'+source[i:]
    f.write_text(source)
    batch=base/'arch/X86/X86BatchScan.c';before=batch.read_text()
    start=before.index('static uint32_t readFirst64(');a=before.index('\n}\n',start)+3
    hook='''
uint32_t measured_first_plan(unsigned bits, const uint8_t *code, size_t size)
{
	return bits == 32 ? readFirst32(code, size) : readFirst64(code, size);
}
'''
    batch.write_text(before[:a]+hook+before[a:])
    sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    exe=w/'counts'
    sp.run(['clang++','-std=c++17','-O2','-I',base,'-I',base/'include',r/'census.cpp',lib,*flags,'-o',exe],check=True)
    categories=('c5','c4','62','66','0f','other')
    fields=('attempts','accepted','after_initial','generic','native_plan','generic_native_plan','wrong_plan','wrong_batch')
    out={}
    for case,(mode,raw,index,bits)in cases.items():
        if mode:continue
        results=[list(map(int,line.split()))for line in g(exe,raw,index,bits).splitlines()]
        assert len(results)==len(categories) and all(len(v)==len(fields) for v in results)
        out[case.rsplit('/',1)[0]]={name:dict(zip(fields,v))for name,v in zip(categories,results)}
        save('counters',out)
    assert len(out)==9
    f.write_text(original);batch.write_text(before)
    sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    assert artifact(lib)==original_hash
    save('complete',dict(complete=True,isa=platform.machine(),archive=original_hash,samples=len(out),source=json.loads((r/'tree.json').read_bytes())))
