"""Balanced all-ISA public-reader retest. Standalone driver/replay logic; never edits original evidence.
Call once per client using the existing checked images and fixed per-case repetitions.
slots are ten distinct files with labels [0..4,0..4]. No special role for bb.
"""
from collections import Counter
from statistics import median
from random import Random

def schedule(seed, keys):
    """35 blocks. Two separately shuffled palindromes with one visit per image per half.
    The first palindrome alternates which alias of each image it uses across cases.
    Each group of five visits every slot and execution position once per copy per case.
    """
    assert len(keys)==len(set(keys))==80
    rng=Random(seed)
    def perm(n):
        s=list(range(n)); rng.shuffle(s); return s
    for group in range(7):
        slots=[perm(5),perm(5)]
        slots_shifts=[perm(5),perm(5)]
        order={k:([perm(5),perm(5)],[perm(5),perm(5)]) for k in keys}
        for j in range(5):
            ids=[a[(i+s[j])%5]+5*q for q,(a,s) in enumerate(zip(slots,slots_shifts)) for i in range(5)]
            seq={}
            for ix in perm(len(keys)):
                k=keys[ix]
                arrays,shifts=order[k]
                circles=[]
                for q in (0,1):
                    ring=[arrays[q][(i+shifts[q][j])%5]+5*q for i in range(5)]
                    circles.append(ring+ring[::-1])
                if (group*5+j+ix)%2:
                    circles.reverse()
                seq[k]=circles
            yield ids,seq

def run(seed, cases, install, go, save):
    """install takes slot -> label and must verify file hashes and inodes before timing.
    go returns [cpu_ns,wall_ns,*truth] as in the original public-only.cpp.
    """
    groups=[]
    for b,(ids,order) in enumerate(schedule(seed,list(cases))):
        install(ids)
        result={}
        for key,visits in order.items():
            rec=cases[key]; raw=[]
            for half in visits:
                readings=[]
                for label in half:
                    z=go(key,ids.index(label),rec['reps'])
                    assert z[2:]==rec['truth'] and min(z[:2])>0
                    readings.append(z[:2])
                raw.append(readings)
            result[key]=[visits,raw]
        groups.append(dict(ids=ids,values=result))
        if b%5==4:save(groups)
    return groups

def validate(seed,keys,groups):
    assert len(groups)==35
    result={k:[] for k in keys}
    slots=Counter();orders=Counter();first=Counter()
    for b,((ids,order),g) in enumerate(zip(schedule(seed,keys),groups)):
        assert g['ids']==ids and sorted(ids)==list(range(10)) and list(g['values'])==list(order)
        for pos,v in enumerate(ids):slots[v,pos]+=1
        for k,(visits,raw) in g['values'].items():
            assert visits==order[k] and len(raw)==len(visits)==2
            row=[None]*10
            for side,(seq,ts) in enumerate(zip(visits,raw)):
                assert seq==seq[::-1] and sorted(v%5 for v in seq[:5])==list(range(5))
                assert len(ts)==10 and all(len(t)==2 and min(t)>0 for t in ts)
                for i,label in enumerate(seq[:5]):
                    assert row[label] is None
                    row[label]=[ts[i][j]+ts[9-i][j] for j in [0,1]]
                    orders[k,label,i]+=1
                    if not side:first[k,label]+=1
            assert all(row)
            result[k].append(row)
    assert len(slots)==50 and set(slots.values())=={7}
    assert len(orders)==4000 and set(orders.values())=={7}
    assert len(first)==800 and set(first.values())=={17,18}
    return result

def point(rows,i,j):
    assert len(rows)==35
    out={}
    for c in (0,1):
        ds=[(r[i][c]/r[j][c]-1)*100 for r in rows]
        p=sum(x>0 for x in ds);m=sum(x<0 for x in ds)
        out[('cpu','wall')[c]]=dict(p=p,m=m,median=median(ds),direction=int(p>=30)-int(m>=30),warning=int(p>=29)-int(m>=29))
    for k in ('direction','warning'):
        out[k]=out['cpu'][k] if out['cpu'][k]==out['wall'][k] else 0
    return out

def score(rows,comparisons):
    assert comparisons==[[0,1],[1,2],[1,3],[2,4],[3,4],[1,4],[0,4],[0,3],[1,5]]
    controls=[point(rows,i,i+5) for i in range(5)]
    comparisons_out=[]
    for i,j in comparisons[:-1]:
        pairs=[point(rows,i+a,j+b) for a in (0,5) for b in (0,5)]
        signs=set(p['direction'] for p in pairs)
        comparisons_out.append(dict(direction=next(iter(signs)) if len(signs)==1 else 0,pairs=pairs,
                                    warned=any(p['warning']<0 for p in pairs)))
    return dict(controls=controls,comparisons=comparisons_out,
                flagged=any(c['warning'] for c in controls)or any(c['warned'] for c in comparisons_out))
