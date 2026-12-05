from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};raw={}
def compare(z,left,right):
    median=[];sense=[]
    for col in (0,1):
        for a in ('','-copy'):
            for b in ('','-copy'):
                v=sorted(100*(x[left+a][col]/x[right+b][col]-1) for x in z);assert len(v)==19
                median.append(statistics.median(v));sense.append(1 if v[4]>0 else -1 if v[-5]<0 else 0)
    return dict(direction=sense[0] if len(set(sense))==1 else 0,percent=round(statistics.median(median),3))
pairs=[('base','byte'),('base','typed'),('base','compact'),('byte','typed'),('byte','compact'),('typed','compact'),('byte_generic','byte')]
for h in (p/'native').iterdir():
    j=rd(h/'complete.json');tim=rd(h/'timings.json');assert j['complete'] and j['source']==s and j['rows']==len(tim)==48 and rd(h/'cleanup.json')['removed']
    assert len(j['layout'])==2 and all(x['changed_bytes']>0 and x['redirected_calls']=={'X86_ATT_appendU8':1} for x in j['layout'].values())
    assert rd(h/'inputs.json')==rd(p/'pe-inputs.json') and j['streams']['typed']==j['streams']['compact']==j['streams']['byte']==rd(p/'stream-size.json')['states']
    for stem in ('api','att'):assert len(rd(h/f'fixed-path-{stem}.json')['verified'])==10
    reference=rd(next(p.parent.glob('round7266-*/decision.json')));other=next(v for v in reference['hosts'].values() if v['isa']==j['isa'])
    assert all(j['archives'][k]==other['archives'][k] for k in ('base','byte'))
    layout=rd(h/'images.json');j['code_and_tables']={}
    for dialect,variants in layout.items():
        j['code_and_tables'][dialect]={k:{'u8':v['symbols']['X86_ATT_appendU8'],'rodata':v['sections']['.rodata'][:2],'text':v['sections']['.text'][:2]} for k,v in variants.items()}
    hosts[h.name]=dict(j,cleanup=rd(h/'cleanup.json'))
    for a,b in pairs:
        for k,row in tim.items():raw.setdefault(a+'/'+b,{}).setdefault(k,{})[h.name]=compare(row['blocks'],a,b)
out={}
for isa in ('x86_64','aarch64'):
    hs=[n for n,j in hosts.items() if j['isa']==isa];assert len(hs)==2
    for pair,rows in raw.items():
        by={}
        for k,v in rows.items():
            dirs={v[h]['direction'] for h in hs};by[k]=dict(direction=next(iter(dirs)) if len(dirs)==1 else 0,rate=sorted(v[h]['percent'] for h in hs))
        out.setdefault(isa,{})[pair]=dict(rows=by,wins=[k for k,v in by.items() if v['direction']==1],losses=[k for k,v in by.items() if v['direction']==-1])
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,hosts=hosts,per_isa=out),indent=2)+'\n')
