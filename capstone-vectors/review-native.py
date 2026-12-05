from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());d=lambda n:next(p.parent.glob(f'round{n}-*'));run=rd(p/'native-run.json');s=rd(p/'source.json')
assert run['conclusion']=='success' and run['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};data={};frozen=rd(p/'pe-inputs.json');ident=rd(d(7261)/'decision.json')
def add(name,key,h,blocks,a,b):
    signs=[];med=[]
    for left in ('','-copy'):
        for right in ('','-copy'):
            for i in (0,1):
                rates=sorted(100*(row[a+left][i]/row[b+right][i]-1) for row in blocks);assert len(rates)==19
                signs.append(1 if rates[4]>0 else -1 if rates[-5]<0 else 0);med.append(statistics.median(rates))
    data.setdefault(name,{}).setdefault(key,{})[h]=dict(sign=signs[0] if len(set(signs))==1 else 0,median=round(statistics.median(med),3))
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and q['inputs']==frozen and rd(h/'cleanup.json')['removed']
    assert all(v==rd(p/'guard-domain.json') for v in rd(h/'guards.json').values()) and all(v['callbacks']==542 for v in rd(h/'callbacks.json').values())
    assert rd(h/'riscv-domain.json')['records']==[11352864,2812704,6405120]
    ar={k:rd(h/('archive-'+k+'.json')) for k in s}
    oracle=rd(p/'expected-archives.json')[q['isa']]
    assert all(ar[tag]['archive']==digest for tag,digest in oracle.items())
    objs={k:sorted(o for o,v in ar[k]['objects'].items() if ar['base']['objects'].get(o)!=v) for k in s}
    expected=sorted(['X86Module.c.o','X86DisassemblerDecoder.c.o','X86Vex32Output.c.o','X86Sse64Output.c.o'])
    assert objs['entry']==objs['records']==expected,(objs,expected)
    known=rd(d(7320)/'decision.json')['hosts'][q['isa']]['stages']
    assert ar['entry']['archive']==known['records']
    q['att_costs']=rd(h/'att-costs.json')
    q['members']=objs;q['profiles']={k:{t:z['per_record'] for t,z in row.items()} for k,row in rd(h/'profiles.json').items()}
    records=rd(h/'records.json');boundary=rd(h/'boundaries.json');assert all(records[k]==records['base'] and boundary[k]==boundary['base'] for k in s)
    hosts[h.name]=dict(q,cleanup=rd(h/'cleanup.json'),archives={k:v['archive'] for k,v in ar.items()})
    times=rd(h/'held-out-timings.json');assert len(times)==25
    for key,row in times.items():
        _,syntax,mode=key.split('/')
        pairs=[('base','entry'),('base','records'),('entry','records')]
        for api in ('capstone','private'):
            for a,b in pairs:add(a+'/'+b+'/'+api,key,h.name,row['blocks'],a+'/'+api,b+'/'+api)
            for ref in (['iced','fast'] if syntax=='intel' and mode!='0' else ['iced']):
                for stage in ('entry','records'):
                    add(ref+'/'+stage+'/'+api,key,h.name,row['blocks'],ref,stage+'/'+api)
    tt=rd(h/'public-timings.json');assert len(tt)==39
    for k,t in tt.items():
        for a,b in [('base','entry'),('base','records'),('entry','records')]:add(a+'/'+b+'/control',k,h.name,t['blocks'],a,b)
out={}
for isa in ('x86_64','aarch64'):
    hh=[n for n,v in hosts.items() if v['isa']==isa];assert len(hh)==2
    for pair,rows in data.items():
        rr={}
        for key,vs in rows.items():
            values=[vs[n] for n in hh];dirs={v['sign'] for v in values};rr[key]=dict(direction=dirs.pop() if len(dirs)==1 else 0,percent=sorted(v['median'] for v in values))
        out.setdefault(isa,{})[pair]=dict(rows=rr,gains=[k for k,v in rr.items() if v['direction']==1],losses={k:v['percent'] for k,v in rr.items() if v['direction']==-1})
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=s,hosts=hosts,results=out),indent=2)+'\n')

