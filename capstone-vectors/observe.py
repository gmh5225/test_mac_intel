from bisect import bisect_right
from pathlib import Path
from elftools.elf.elffile import ELFFile
import os,platform,subprocess as sp

def sites(path):
    with path.open('rb')as src:
        elf=ELFFile(src);assert elf.header.e_type=='ET_EXEC'
        sections={s.name:[s['sh_addr'],s['sh_size']]for s in elf.iter_sections()if s['sh_flags']&4}
        names={}
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            i=sym['st_shndx'];sz=sym['st_size'];at=sym['st_value']
            if sym['st_info']['type']=='STT_FUNC'and isinstance(i,int)and sz:
                names.setdefault(at,(sz,elf.get_section(i).name,sym.name))
    starts=sorted(names)
    def lookup(ip):
        i=bisect_right(starts,ip)-1
        if i>=0:
            sz,sec,fn=names[starts[i]]
            if ip-starts[i]<sz:return(sec,fn,ip-starts[i])
        sec,=(s for s,(address,size)in sections.items()if address<=ip<address+size)
        return(sec,'[outside symbols]',ip-sections[sec][0])
    return lookup

def observe(w,cases,stages,save):
    selected=('jpeg-avx2-i386','putty-32-0.85','openssl-ifma','libmvec-amd64','libssl3t64-i386','openssl-expanded')
    out={};sitesfile=w/'current-sites';cmd=['setarch',platform.machine(),'-R']
    for stage in stages:
        original=w/('score-'+stage);trace=w/('count-'+stage);identify=sites(trace);summary={}
        for name in selected:
            for mode in (1,2):
                case=name+'/'+str(mode);_,raw,index,bits=cases[case];args=[str(mode),'1',raw,index,bits]
                for client in ('private','capstone','fast'):
                    expected=list(map(int,sp.check_output([*cmd,original,client,*args],text=True).split()))[2:]
                    sitesfile.unlink(missing_ok=True)
                    actual=list(map(int,sp.check_output([*cmd,trace,client,*args],env=dict(os.environ,CAPSTONE_COPY_CALLS=str(sitesfile)),text=True).split()))[2:]
                    assert actual==expected and actual[0]>0,(stage,case,client,expected,actual)
                    lines=sitesfile.read_text().splitlines();sitesfile.unlink();records=[]
                    for l in lines:
                        ipc,op,n,b,*rest=l.split();sec,sym,offset=identify(int(ipc,16));hist={k:int(v)for k,v in (slot.split('=')for slot in rest)}
                        assert sum(hist.values())==int(n)
                        records.append([sec,sym,offset,op,int(n),int(b),hist])
                    summary[case+'/'+client]=dict(check=actual,calls=records)
        out[stage]=summary;save('observed-calls',out)
    assert not sitesfile.exists()
