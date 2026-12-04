from bisect import bisect_right
from collections import Counter
from pathlib import Path
import json, os, subprocess as sp
from elftools.elf.elffile import ELFFile


def collect(r,w,save,files):
    exe=w/'api-entry'
    known=json.loads((r/'format-control.json').read_bytes())
    with exe.open('rb') as fd:
        elf=ELFFile(fd)
        assert elf['e_type']=='ET_EXEC'
        funcs=sorted((s['st_value'],s['st_size'],s.name) for s in elf.get_section_by_name('.symtab').iter_symbols()
                     if s['st_info']['type']=='STT_FUNC' and s['st_size'])
    starts=[v[0] for v in funcs]
    def frame(pc):
        i=bisect_right(starts,pc)-1
        if i>=0 and funcs[i][0]+funcs[i][1]>pc: return [funcs[i][2],hex(pc-funcs[i][0])]
        return ['<unresolved>',hex(pc)]
    observer=w/'format.so'
    sp.run(['clang','-std=c11','-O2','-fPIC','-fno-omit-frame-pointer','-shared','-Werror',r/'format.c','-ldl','-o',observer],check=True)
    rows={}
    for case,(arch,path,address) in files.items():
        if not case.endswith('-ls'):continue
        for mode in range(3):
            casekey=case+'/'+str(mode)
            snapshots=[]
            for n in (1,2):
                cmd=[exe,arch,path,str(mode),str(n),str(address)]
                baseline=list(map(int,sp.check_output(cmd,text=True).split()))[2:]
                if mode:assert baseline==known[casekey][n-1]
                dest=w/'formats.tsv'
                run=sp.run(cmd,capture_output=True,text=True,env=dict(os.environ,LD_PRELOAD=str(observer),DECODER_FORMAT_RESULTS=str(dest)))
                assert run.returncode==0 and list(map(int,run.stdout.split()))[2:]==baseline,(casekey,n,run.returncode,run.stderr[-1000:])
                current={}
                for line in dest.read_text().splitlines():
                    fmt,calls,size,truncated,errors,*pcs=line.split('\t')
                    stack=tuple(int(addr,16) for addr in pcs)
                    k=(bytes.fromhex(fmt).decode(),stack)
                    assert k not in current and stack
                    current[k]=[int(calls),int(size),int(truncated),int(errors)]
                dest.unlink()
                snapshots.append(current)
            one,two=snapshots
            assert one.keys()==two.keys() and all([2*v for v in values]==two[k] for k,values in one.items())
            if mode==0:assert not one
            elif case in ('arm-ls','arm64-ls','mips64el-ls'):assert one
            totals=Counter()
            entries=[]
            for (fmt,stack),(calls,size,trunc,errors) in sorted(one.items(), key=lambda item:-item[1][0]):
                totals[fmt]+=calls
                entries.append(dict(format=fmt,calls=calls,produced=size,truncated=trunc,errors=errors,
                                    frames=[frame(pc) for pc in stack],pcs=[hex(pc) for pc in stack]))
            rows[casekey]=dict(formats=dict(totals),records=baseline[0]//2,trace=entries)
            save('format-owners',rows)
    assert len(rows)==15

