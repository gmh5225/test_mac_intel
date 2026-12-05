from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');ref=rd(p/'reference-records.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};active=[];fixed=0;differences={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed'];ident=q['host']+'/'+q['profile']
    terms=q['results'];assert list(terms)==['base','byte','both'];a,b,c=terms.values();assert a.keys()==b.keys()==c.keys()
    out=hosts.setdefault(ident,{})
    for shape,x in a.items():
        path=ident+'/'+shape;y,z=b[shape],c[shape];assert shape not in out
        assert x['records']==y['records']==z['records']==ref[ident][shape]['records'];fixed+=int('fixed' in x['records'])
        assert not x['byte'] and y['byte']==z['byte'] and y['states']==z['states']==(3158016 if y['byte'] else 0)
        delta={t:sorted(k for k,v in l['signatures'].items() if v!=orig['signatures'][k]) for t,l,orig in [('base/byte',y,x),('byte/both',z,y)]}
        if y['byte']:
            active.append(path)
            assert delta['base/byte']==['X86ATTInstPrinter.c','X86ATTRegisterOutput.c']
            assert delta['byte/both']==(['X86MemoryFallback32.c','X86VectorFallback64.c'] if ident=='x86_64/clang' else [])
        else:
            if any(delta.values()) or (x['archive'] and len({t['darwin'] or t['archive'] for t in (x,y,z)})>1):differences[path]=delta
        out[shape]=dict(records=x['records'],states=y['states'],delta=delta,archives=[t['archive'] for t in (x,y,z)],darwin=[t['darwin'] for t in (x,y,z)])
assert hosts.keys()==ref.keys() and all(t.keys()==ref[k].keys() for k,t in hosts.items())
assert sum(map(len,hosts.values()))==31 and fixed==20 and sorted(active)==['aarch64/clang/mixed-static','x86_64/clang/mixed-static']
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,configs=31,fixed=fixed,active=sorted(active),inactive_differences=differences,hosts=hosts),indent=2)+'\n')

