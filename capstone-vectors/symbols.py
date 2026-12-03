from bisect import bisect_right
from collections import Counter
from pathlib import Path
import re,struct,subprocess as sp
from elftools.elf.elffile import ELFFile

def build_id(elf):
    notes=elf.get_section_by_name('.note.gnu.build-id')
    return next((n['n_desc'] for n in notes.iter_notes() if n['n_type']=='NT_GNU_BUILD_ID'),None) if notes else None

def tables(exe,file,cache):
    if file in cache:return cache[file]
    entries={}
    def collect(elf):
        for name in ('.dynsym','.symtab'):
            table=elf.get_section_by_name(name)
            if table is None or table['sh_type'] not in ('SHT_SYMTAB','SHT_DYNSYM'):continue
            for sym in table.iter_symbols():
                n=sym.name;size=sym['st_size'];ip=sym['st_value']
                if size and n and sym['st_info']['type'] in ('STT_FUNC','STT_GNU_IFUNC','STT_LOOS'):
                    if ip not in entries or entries[ip][0]<=size:entries[ip]=(size,n)
    debug=False
    with file.open('rb') as f:
        elf=ELFFile(f);ph=[(v['p_offset'],v['p_offset']+v['p_filesz'],v['p_vaddr']) for v in elf.iter_segments() if v['p_type']=='PT_LOAD'];collect(elf);bid=build_id(elf)
    if file.name=='libc.so.6' and bid:
        for d in [Path('/usr/lib/debug/.build-id')/bid[:2]/(bid[2:]+'.debug'),Path('/usr/lib/debug')/str(file).lstrip('/'),exe.parent/'libc-debuginfo']:
            if d.name=='libc-debuginfo' and not d.exists():
                q=sp.run(['curl','-fsSL','--retry','1','--max-time','35','https://debuginfod.ubuntu.com/buildid/'+bid+'/debuginfo','-o',d],capture_output=True)
                if q.returncode:d.unlink(missing_ok=True)
            if d.is_file():
                with d.open('rb') as f:
                    deb=ELFFile(f)
                    if build_id(deb)==bid and deb.get_section_by_name('.symtab') is not None:collect(deb);debug=True;break
    out=(ph,sorted(entries),entries,bid,debug);cache[file]=out;return out

def call_sites(exe):
    listing=sp.check_output(['objdump','-dw',exe],text=True)
    out={}
    regex=re.compile(r'^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2}\s+)+)callq?\s+[^<]*<([^>]+)@plt>',re.M)
    for m in regex.finditer(listing):
        addr=int(m[1],16);size=len(bytes.fromhex(m[2]));assert 2<=size<=15;out[addr+size]=m[3]
    assert {'strlen','memcpy','memset'}<=set(out.values()),set(out.values())
    return out

def summarize(exe,pcs,maps,cache,accepted):
    ranges=[]
    for line in maps.read_text().splitlines():
        parts=line.split(None,5)
        if len(parts)<6 or 'x' not in parts[1]:continue
        a,b=[int(x,16) for x in parts[0].split('-')];ranges.append((a,b,int(parts[2],16),parts[5]))
    def resolve(pc):
        for a,b,off,name in ranges:
            if not a<=pc<b:continue
            file=Path(name);label='program' if file==exe else file.name;pos=off+pc-a
            if file.is_file():
                ph,starts,entries,bid,dbg=tables(exe,file,cache)
                for fa,fb,va in ph:
                    if fa<=pos<fb:
                        ip=va+pos-fa;i=bisect_right(starts,ip)-1
                        if i>=0:
                            start=starts[i];size,sym=entries[start]
                            if ip<start+size:return label+'/'+sym,pos
                        break
            return label+'/unknown',pos
        return 'unknown/unknown',0
    raw=Counter(struct.iter_unpack('<QQ',pcs.read_bytes()));total=Counter();calls=Counter();points=Counter()
    for (pc,ret),freq in raw.items():
        symbol,off=resolve(pc);total[symbol]+=freq;points[(symbol,off)]+=freq
        if symbol.startswith('libc.so.6/') and ret in accepted:
            caller,_=resolve(ret-1)
            if caller.startswith('program/'):calls[(caller,accepted[ret],symbol)]+=freq
    names=sorted({s for s in total if s.startswith('program/')}|{s for s,k,t in calls})
    readable=sp.check_output(['c++filt'],input='\n'.join(s[8:] for s in names)+'\n',text=True).splitlines();assert len(names)==len(readable)
    rename=dict(zip(names,('program/'+n for n in readable)));out=Counter()
    for k,n in total.items():out[rename.get(k,k)]+=n
    libc=next((v for p,v in cache.items() if p.name=='libc.so.6'),None)
    meta={'libc_build_id':libc[3] if libc else None,'libc_debug':libc[4] if libc else False,'libc_samples':sum(v for k,v in out.items() if k.startswith('libc.so.6/')),'validated_call_samples':sum(calls.values()),'callers':[[rename.get(s,s),k,t,v] for (s,k,t),v in calls.most_common()],'locations':[[rename.get(s,s),hex(off),v] for (s,off),v in points.most_common(100)]}
    return dict(out.most_common()),meta

