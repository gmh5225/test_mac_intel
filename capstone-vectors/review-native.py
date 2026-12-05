from pathlib import Path
import json,statistics
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');run=rd(p/'native-run.json');assert run['conclusion']=='success'
def compare(rows,a,b):
    rates=[];directions=[]
    for old in ('','-copy'):
        for new in ('','-copy'):
            for col in (0,1):
                values=sorted(100*(z[a+old][col]/z[b+new][col]-1) for z in rows);assert len(values)==19
                rates.append(statistics.median(values));directions.append(1 if values[4]>0 else -1 if values[-5]<0 else 0)
    return dict(percent=round(statistics.median(rates),3),direction=directions[0] if len(set(directions))==1 else 0)
hosts={};comp={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed']
    pcs=rd(h/'public-records.json');domain=rd(h/'riscv-domain.json');assert len(pcs)==9 and all(z['packed']==z['entry']==z['records'] for z in pcs.values()) and domain['packed']==domain['entry']==domain['records']==[11352864,2812704,6405120]
    hosts[h.name]=dict(q,record_comparisons=pcs,riscv_domain=domain,cleanup=rd(h/'cleanup.json'));tm=rd(h/'public-timings.json');assert len(tm)==39
    extra=rd(h/'qualified-att.json');assert len(extra)==16
    hooks={tag:rd(h/('abi-hooks-'+tag+'.json')) for tag in ('packed','records')};assert hooks['packed']==hooks['records'];hosts[h.name]['hooks']=hooks
    hosts[h.name]['address_records']=rd(h/'address-records.json');assert len(hosts[h.name]['address_records']['records'])==6
    tm.update({'att/'+k:v for k,v in extra.items()})
    identities={tag:rd(h/('vex-domain-'+tag+'.json')) for tag in s}
    assert all(row==identities['base'] for row in identities.values())
    hosts[h.name]['i386_boundary_domain']=identities['base']
    hosts[h.name]['cache']={t:rd(h/('old-cache-'+t+'.json')) for t in s};assert len(hosts[h.name]['cache']['records'])==16
    hosts[h.name]['original_map_objects']={t:rd(h/('release-map-objects-'+t+'.json')) for t in s}
    for key,z in tm.items():
        for a,b in [('base','packed'),('packed','records'),('packed','entry'),('entry','records'),('base','entry'),('base','records')]:
            comp.setdefault(a+'/'+b,{}).setdefault(key,{})[h.name]=compare(z['blocks'],a,b)
assert len(hosts)==4
repeated={k:{key:[n for n,hs in v.items() if all(i['direction']==sg for i in hs.values())] for key,sg in [('gains',1),('losses',-1)]} for k,v in comp.items()}
per_host={}
for arch,hs in [('x86_64',[h for h in hosts if '24.04-clang' in h]),('aarch64',[h for h in hosts if '24.04-arm-clang' in h])]:
    assert len(hs)==2
    per_host[arch]={k:{lab:[n for n,t in rows.items() if all(t[h]['direction']==sg for h in hs)] for lab,sg in [('gains',1),('losses',-1)]} for k,rows in comp.items()}
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,hosts=hosts,comparisons=comp,repeated=repeated,per_isa=per_host,source=s),indent=2)+'\n')

