"""Use the same ELFs as the native test. Difference two Callgrind runs with equal startup/warm-up."""
import hashlib,json
from elftools.elf.elffile import ELFFile

def count(w,fixtures,policy,save,get):
    opts=['valgrind','--quiet','--tool=callgrind','--dump-instr=yes','--dump-line=no',
          '--compress-pos=no','--compress-strings=no','--cache-sim=yes','--branch-sim=yes',
          '--callgrind-out-file='+str(w/'epoch'),'--log-file='+str(w/'vg.log')]
    def sha(x):return hashlib.sha256(x).hexdigest()
    def info(f):
        with f.open('rb')as stream:
            elf=ELFFile(stream)
            assert elf['e_type']=='ET_EXEC'
            funcs={}
            for sym in elf.get_section_by_name('.symtab').iter_symbols():
                if sym['st_info']['type']!='STT_FUNC' or not sym['st_size'] or not isinstance(sym['st_shndx'],int):continue
                s=elf.get_section(sym['st_shndx'])
                first=sym['st_value'];size=sym['st_size'];off=first-s['sh_addr']
                if not (0<=off and off+size<=s['sh_size']):continue
                stream.seek(s['sh_offset']+off);raw=stream.read(size)
                assert len(raw)==size
                funcs.setdefault(sym.name,[]).append((first,size,s.name,sha(raw)))
            return funcs
    blobs=dict(engine=get('valgrind','--version'),cases={},images={},opts=opts[1:-2])
    for tag in ['base','parent','entry']:
        exe=w/('compare-'+tag)/'decoder-compare'
        assert sha(exe.read_bytes())==policy['result'][tag]
        symbols=info(exe);observed=set()
        for key in policy['cases']:
            name,mode=key.split('/')
            ob=blobs['cases'].setdefault(key,{})[tag]=[]
            for n in (1,2):
                args=['capstone',mode,'32',str(n),fixtures[name]]
                def invoke(*prefix):
                    raw=json.loads(get('setarch','x86_64','-R',*prefix,exe,*args))
                    assert raw['library']=='capstone' and raw['bits']==32 and raw['mode']==mode and raw['repeats']==n
                    return [raw[k]for k in ('instructions','rejected','boundary_hash','value_hash')]
                val=invoke(*opts);assert val==invoke()
                assert val[:2]==[k*n for k in policy['records'][key][0][:2]]
                if n==1:assert val==policy['records'][key][0]
                f=w/'epoch'
                z=profile(f);observed.update(z['exclusive'])
                ob.append(dict(n=n,value=val,events=z['events'],totals=z['totals'],exclusive=z['exclusive'],calls=z['calls']))
                f.unlink()
                (w/'vg.log').unlink(missing_ok=True)
        blobs['images'][tag]=dict(sha=sha(exe.read_bytes()),functions={k:symbols[k]for k in sorted(observed)if k in symbols})
        assert blobs['images'][tag]['sha']==policy['result'][tag]
        save('work',blobs)

import collections
def profile(dump):
    lines=dump.read_text(errors='replace').splitlines()
    events=next(l.split()[1:] for l in lines if l.startswith('events:'))
    positions=len(next(l.split()[1:]for l in lines if l.startswith('positions:')))
    def vec():return [0]*len(events)
    exclusive=collections.defaultdict(vec);incoming=collections.defaultdict(vec)
    calls=collections.Counter();pending=None;owner=None;callee=None
    for line in lines:
        if line.startswith('fn='):owner=line[3:]
        elif line.startswith('cfn='):callee=line[4:]
        elif line.startswith('calls='):
            assert callee is not None
            pending=callee;calls[callee]+=int(line[6:].split()[0])
        elif line.startswith(('jump=','jcnd=')):pending=False
        elif line and line[0].isdigit():
            values=list(map(int,line.split()[positions:]))
            if pending is not False and owner:
                dest=exclusive[owner] if pending is None else incoming[pending]
                for i,v in enumerate(values):dest[i]+=v
            pending=None
    totals=list(map(int,next(l[8:]for l in lines if l.startswith('summary:')).split()))
    totals += [0]*(len(events)-len(totals))
    exclusive_total=[sum(z[i]for z in exclusive.values())for i in range(len(events))]
    assert exclusive and len(totals)==len(events) and {'Ir','Dr','Dw','Bc','Bi'}<=set(events) and totals[0]>0
    # In-flight requests at the very end of an epoch can cause a short difference.
    assert abs(exclusive_total[0]-totals[0])<max(100,totals[0]/1000),(exclusive_total,totals)
    return dict(events=events,totals=totals,exclusive_totals=exclusive_total,exclusive=dict(exclusive),incoming=dict(incoming),calls=calls)
