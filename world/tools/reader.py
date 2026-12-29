"""Public iterator source ablation, complete walks only, no timing filters."""
from pathlib import Path
import hashlib,itertools,json,re,subprocess,sys
from statistics import median
EV=Path('evidence')
P=Path('tools')
spec=json.loads((P/'reader.json').read_bytes())
cmd=sys.argv[1]
def sha(b):return hashlib.sha256(b).hexdigest()
assert (P/'reader-tree').read_text().strip()==spec['tree']
names=list(spec['variants'])
assert all(re.fullmatch('[a-z0-9]+',name) for name in names)
if cmd=='--list':
    for k in names:print(k)
    sys.exit(0)
if cmd!='--compare':
    item=spec['variants'][cmd]
    cwd='capstone-word'
    paths=spec['paths']
    def git(*args,**kw):
        return subprocess.check_output(['git',*args],cwd=cwd,**kw)
    git('restore','--worktree','--',*paths)
    assert git('write-tree').decode().strip()==spec['tree'] and not git('diff','--name-only')
    git('apply','--index','--whitespace=error','-',input=item['patch'].encode())
    assert set(git('diff','--cached','--name-only',spec['tree']).decode().splitlines())<=set(paths)
    digest=git('write-tree').decode().strip()
    assert digest==item['sha']
    git('read-tree',spec['tree'])
    assert git('write-tree').decode().strip()==spec['tree']
    print(cmd,digest,flush=True)
    sys.exit(0)
caps=['word']+names
targets=json.loads((EV/'extra.json').read_bytes())
assert len(targets)==3
def trial(sample,who,mode,count):
    arch,path='x16','samples/'+sample+'.text'
    exe='build/world-'+(who if who in caps else 'word')
    label='capstone' if who in caps else who
    d=json.loads(subprocess.check_output([exe,label,arch,mode,str(count),path],timeout=180))
    assert (d['arch'],d['lib'],d['mode'])==(arch,label,mode)
    assert count==0 or d['repeats']==count
    assert min(d[k] for k in ('repeats','cpu_ns','wall_ns'))>0
    return d
def counts(d):return [d[k]for k in ('bytes','ok','bad','sum')]
def append(f,data):
    with (EV/f).open('a') as out:print(json.dumps(data,sort_keys=True,separators=(',',':')),file=out)
for sample,(arch,n,digest) in targets.items():
    path=Path('samples')/(sample+'.text')
    assert arch=='x16'and path.stat().st_size==n and sha(path.read_bytes())==digest
    rows={}
    for who in caps:
        lines=subprocess.check_output(['build/records-'+who,arch,path],text=True,timeout=60).splitlines()
        assert len(lines)==8 and [int(r.split()[2]) for r in lines]==list(range(8))
        assert who=='word' or lines==rows['word']
        rows[who]=lines
    boundaries={who:counts(trial(sample,who,'boundaries',1))for who in caps+['iced']}
    assert all(x==boundaries['word']for x in boundaries.values())
    append('records.jsonl',dict(sample=sample,rows=rows,boundaries=boundaries))
    print('verified',sample,boundaries['word'],len(rows)*8,flush=True)
def cycle(labels):
    # Counterbalance sequence position and pair order for each half.
    for i in range(len(labels)):
        seq=labels[i:]+labels[:i]
        yield seq
        yield seq[::-1]
for sample in targets:
    for mode in spec['modes']:
        labels=caps+['iced']
        ctrl={who:trial(sample,who,mode,0)for who in labels}
        assert all(counts(ctrl[who])==counts(ctrl['word'])for who in caps)
        step=min(r['cpu_ns']/r['repeats']for r in ctrl.values())
        n=max(1,min(1000000,round(spec['ms']*1000000/step)))
        runs=[]
        for order in list(cycle(labels))*2:
            result={}
            for who in order:
                r=trial(sample,who,mode,n)
                assert counts(r)==counts(ctrl[who])
                result[who]=r
            runs.append([order,result])
        append('measure.jsonl',dict(sample=sample,mode=mode,n=n,control=ctrl,runs=runs))
        print(sample,mode,n,len(runs),*(f"{w}={median(x[w]['cpu_ns']/n for _,x in runs):.1f}"for w in labels),flush=True)
print('all done',flush=True)
