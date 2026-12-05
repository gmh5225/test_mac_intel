from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');ref=rd(p/'reference-records.json');hosts={};fixed=0
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed'];ident=q['host']+'/'+q['profile'];out=hosts.setdefault(ident,{})
    t=q['results'];assert list(t)==['base','byte','absolute','both']
    for shape,x in t['base'].items():
        assert shape not in out and x['records']==ref[ident][shape]['records']
        fixed+=int('fixed' in x['vex'])
        assert all(row[shape]['vex']==x['vex'] and row[shape]['records']==x['records'] for row in t.values())
        assert all(z[0]==18432 for z in x['vex'].values())
        if q['profile'] not in ('diet','reduced'):
            assert all(z[1]==2048 and z[2]==512 for z in x['vex'].values()),(ident,shape,x['vex'])
        deltas={}
        for a,b in [('base','absolute'),('byte','both')]:
            u,v=t[a][shape]['signatures'],t[b][shape]['signatures'];deltas[a+'/'+b]=[k for k in u if u[k]!=v[k]]
            assert set(deltas[a+'/'+b])<={'X86Vex32Output.c'},(ident,shape,deltas)
        out[shape]=dict(vex=x['vex'],deltas=deltas,archives={k:row[shape]['archive'] for k,row in t.items()})
assert hosts.keys()==ref.keys() and all(z.keys()==ref[k].keys() for k,z in hosts.items())
assert sum(map(len,hosts.values()))==31 and fixed==20
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,configs=31,fixed=fixed,hosts=hosts),indent=2)+'\n')

