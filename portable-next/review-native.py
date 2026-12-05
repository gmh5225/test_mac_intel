from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());s=rd(p/'source.json');r=rd(p/'native-run.json');ref=rd(p/'reference-records.json')
assert r['conclusion']=='success' and r['head_sha']==(p/'native-revision.txt').read_text().strip()
hosts={};active=[];fixed=0;differences={}
for h in (p/'native').iterdir():
    q=rd(h/'complete.json');assert q['complete'] and q['source']==s and rd(h/'cleanup.json')['removed'];ident=q['host']+'/'+q['profile']
    terms=q['results'];assert list(terms)==['byte','typed'];a,b=terms.values();assert a.keys()==b.keys()
    out=hosts.setdefault(ident,{})
    for shape,x in a.items():
        path=ident+'/'+shape;y=b[shape];assert shape not in out
        assert x['records']==y['records']==ref[ident][shape]['records'];fixed+=int('fixed' in x['records'])
        assert x['byte']==y['byte'] and x['states']==y['states']==(3158016 if y['byte'] else 0)
        delta=sorted(k for k,v in y['signatures'].items() if v!=x['signatures'][k])
        if y['byte']:
            active.append(path)
            assert 'X86ATTRegisterOutput.c' in delta and set(delta)<={'X86ATTInstPrinter.c','X86ATTRegisterOutput.c'},(path,delta)
        elif delta or (x['archive'] and (x['darwin'] or x['archive'])!=(y['darwin'] or y['archive'])):
            differences[path]=delta
        out[shape]=dict(records=x['records'],states=y['states'],delta=delta,archives=[x['archive'],y['archive']],darwin=[x['darwin'],y['darwin']])
assert hosts.keys()==ref.keys() and all(t.keys()==ref[k].keys() for k,t in hosts.items())
assert sum(map(len,hosts.values()))==31 and fixed==20 and sorted(active)==['aarch64/clang/mixed-static','x86_64/clang/mixed-static']
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=r,source=s,configs=31,fixed=fixed,active=sorted(active),inactive_differences=differences,hosts=hosts),indent=2)+'\n')

