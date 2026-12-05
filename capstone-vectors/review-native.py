from pathlib import Path
import json
p=Path(__file__).resolve().parent;rd=lambda f:json.loads(f.read_bytes());h,=(p/'native').iterdir();done=rd(h/'complete.json');j=rd(h/'profile.json');run=rd(p/'native-run.json')
assert done['profiles']==len(j)==27 and done['source']==rd(p/'source.json') and run['conclusion']=='success' and rd(h/'cleanup.json')['removed']
result={}
for k,domain in done['domains'].items():
    a,b,c=[j[k+'/'+tag] for tag in ('base','entry','records')];den=domain[0]+domain[1];row={}
    for m,n,tag in [(a,b,'selector'),(b,c,'constructed'),(a,c,'total')]:
        names=m['self'].keys()|n['self'].keys();delta=[(n['self'].get(f,0)-m['self'].get(f,0),f) for f in names];delta.sort(key=lambda z:-abs(z[0]));row[tag]=dict(per_record=(n['guest']-m['guest'])/den,percent=100*(n['guest']/m['guest']-1),top=[(round(v/den,4),f) for v,f in delta[:8] if v])
    result[k]=row
(p/'decision.json').write_text(json.dumps(dict(complete=True,run=run,source=done['source'],images=done['images'],changes=result,callers=rd(h/'clear-edges.json'),addresses=rd(h/'clear-addresses.json')),indent=2)+'\n')

