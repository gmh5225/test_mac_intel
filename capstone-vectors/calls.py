"""Attribute external length calls to the exact linked return site and to each public result buffer."""
from collections import defaultdict
from pathlib import Path
import bisect,hashlib,json,os,platform,re,subprocess as sp
def collect(r,w,src,build,lib,iced,flags,save,manifest,cases):
    from elftools.elf.elffile import ELFFile
    get=lambda *args,**kw:sp.check_output(args,text=True,**kw)
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    host=platform.machine();normal=w/'runner';config=json.loads((r/'base-images.json').read_bytes())[host]
    assert sha(lib)==config['archive'] and sha(normal)==config['score_program']
    probe=w/'length-client';obj=w/'length.o';ops=['strlen','strnlen','clock','cs_malloc']
    sp.run(['clang','-O2','-std=c11','-fno-builtin','-I',src/'include','-c',r/'length_calls.c','-o',obj],check=True)
    sp.run(['clang++',w/'driver.o',obj,lib,iced,*flags,*['-Wl,--wrap='+op for op in ops],'-o',probe],check=True)
    owner=defaultdict(set)
    for name,f in [('client',w/'driver.o'),('capstone',lib),('iced',iced)]:
        text=get('nm','--defined-only',f,stderr=sp.DEVNULL)
        for line in text.splitlines():
            m=re.match(r'^([0-9A-Fa-f]+)\s+[tTwW]\s+(\S+)$',line)
            if m:owner[m[2]].add(name)
    symbols=[]
    with probe.open('rb') as f:
        elf=ELFFile(f)
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            if sym.entry.st_info.type=='STT_FUNC' and isinstance(sym.entry.st_shndx,int) and sym.entry.st_size:
                symbols.append((sym.entry.st_value,sym.entry.st_value+sym.entry.st_size,sym.name))
    symbols.sort();starts=[s[0]for s in symbols]
    # A return site can reflect a tail call. Keep the preceding branch target so
    # clients can distinguish that case from a direct libc reference.
    dis=get('objdump','-d','--no-show-raw-insn',probe)
    instructions={}
    for line in dis.splitlines():
        m=re.match(r'^\s*([0-9a-f]+):\s+(.+)',line)
        if m:instructions[int(m[1],16)]=m[2].strip()
    pcs=sorted(instructions);described={}
    def describe(s):
        if s not in described:
            at=int(s,16)-1;idx=bisect.bisect_right(starts,at)-1;a,b,name=symbols[idx]
            assert idx>=0 and a<=at<b,(s,a,b,name)
            ip=pcs[bisect.bisect_right(pcs,at)-1]
            who=sorted(owner[name]) or ['other'];pretty=get('c++filt',name).strip()
            described[s]=dict(symbol=name,function=pretty,offset=int(s,16)-a,owner=who,before=instructions[ip])
        return described[s]
    path=w/'length-report.tsv';env=dict(os.environ,CS_LENGTH_REPORT=str(path));result={}
    for key,(mode,f,ix,bits)in cases.items():
        for engine in (('capstone','private','fast','iced')if mode else('capstone','private','iced')):
            label=key+'/'+engine
            rows=[]
            for repeats in (1,2):
                args=(engine,str(mode),str(repeats),f,ix,bits)
                normal_values=list(map(int,get(normal,*args).split()))[2:]
                observed=list(map(int,get(probe,*args,env=env).split()))[2:]
                assert observed==normal_values and observed[0]>0,(label,observed,normal_values)
                seen={}
                for line in path.read_text().splitlines():
                    site,op,field,calls,total,short=line.split()
                    desc=describe(site);typ={'0':'other','1':'mnemonic','2':'operands'}[field]
                    key2='/'.join((site,ops[int(op)],typ));assert key2 not in seen
                    seen[key2]=list(map(int,(calls,total,short)))
                path.unlink()
                rows.append((observed,seen))
            observed,seen=rows[0];assert set(seen)==set(rows[1][1]) and all([n*2 for n in z]==rows[1][1][site]for site,z in seen.items()),label
            per=defaultdict(lambda:[0,0,0])
            for typ,z in seen.items():
                site,op,field=typ.split('/');desc=describe(site)
                bucket=('+'.join(desc['owner']),field,op)
                a=per['/'.join(bucket)]
                for i,n in enumerate(z):a[i]+=n
            fields=[per.get('client/'+k+'/strlen',[0])[0] for k in ('mnemonic','operands')]
            want=observed[0] if mode and engine in ('private','capstone')else 0
            assert fields==[want,want],(label,fields,want)
            result[label]=dict(records=observed,counts=per,sites=seen)
    assert len(result)==99
    save('sites',described);save('counts',result)
    save('complete',dict(complete=True,source=manifest,host=host,archive=sha(lib),runner=sha(normal),probe=sha(probe),rows=len(result)))

