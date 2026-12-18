"""Match the actual public executable, functions and second-pass work; don't run profiling during timing."""
from hashlib import sha256
from elftools.elf.elffile import ELFFile
import os

def census(w,images,path,addr,trial,get,save):
    from cost import profile
    from pc_events import segments,counts,fingerprint
    opts=['valgrind','--quiet','--tool=callgrind','--dump-instr=yes','--dump-line=no','--compress-pos=no','--compress-strings=no',
          '--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(w/'epoch'),'--log-file='+str(w/'vg.log')]
    def layout(f):
        with open(f,'rb')as stream:
            elf=ELFFile(stream);assert elf['e_type']=='ET_EXEC'
            forms={}
            for sym in elf.get_section_by_name('.symtab').iter_symbols():
                if sym['st_info']['type']!='STT_FUNC' or not sym['st_size'] or not isinstance(sym['st_shndx'],int):continue
                sec=elf.get_section(sym['st_shndx'])
                start=sym['st_value']-sec['sh_addr'];size=sym['st_size']
                assert 0<=start and start+size<=sec['sh_size']
                stream.seek(sec['sh_offset']+start);data=stream.read(size);assert len(data)==size
                forms.setdefault(sym.name,[]).append([sym['st_value'],size,sec.name,sha256(data).hexdigest()])
            return forms
    tables=[layout(f)for f in images]
    def diff(i,j):
        x,y=tables[i],tables[j]
        return {k:[x.get(k),y.get(k)]for k in sorted(x.keys()|y.keys())if x.get(k)!=y.get(k)}
    changed={str(i)+'-'+str(j):diff(i,j)for i,j in [(1,2),(1,3),(1,4),(2,3),(2,4),(3,4)]}
    assert list(changed['2-3'])==['X86_writeAdmittedVector32','tryOutput32'] and list(changed['3-4'])==['X86_writeVectorOutput']
    save('changed',dict(count=[len(x)for x in tables],changed=changed))
    slot=int(os.environ['SLOT'])
    if slot!=1:return
    work=dict(version=get('valgrind','--version'),modes={},called={})
    used=set()
    for key in trial['cases']:
        mode=key[-1]
        arch='att-amd64' if '-att/' in key else 'amd64'
        rows=work['modes'][key]=[]
        for i,f in enumerate(images):
            assert sha256(f.read_bytes()).hexdigest()==trial['digests'][i]
            rows.append([]);counts0=[];code=segments(f)
            for n in (1,2):
                def run(*pre):return list(map(int,get('setarch','x86_64','-R',*pre,f,arch,path,mode,str(n),str(addr)).split()))[2:]
                one=run(*opts);assert one==run()
                expected=trial['cases'][key]['warm'][i][2:]
                assert one[:2]==[x*n for x in expected[:2]]and (n!=1 or one==expected)
                parsed=profile(w/'epoch');counts0.append(counts(w/'epoch',code))
                used.update(parsed['exclusive'])
                rows[-1].append(dict(n=n,one=one,events=parsed['events'],totals=parsed['totals'],exclusive=parsed['exclusive'],calls=parsed['calls']))
                (w/'epoch').unlink();(w/'vg.log').unlink(missing_ok=True)
            work.setdefault('executed',{}).setdefault(key,[]).append(fingerprint(code,*counts0))
        save('work',work)
    work['called']=[{k:t[k]for k in sorted(used & t.keys())}for t in tables]
    save('work',work)
