"""Factor exact helper sequences into two independently indexed fragments."""
from collections import Counter
from functools import lru_cache

def partition(paths, budgets):
    """Search bytecode cuts using only the emitted semantic paths."""
    seq=list(dict.fromkeys(paths))
    candidates=[[(s[:i],s[i:]) for i in range(len(s)+1)] for s in seq]
    def solve(first, right, limit):
        left,right_cap=limit
        picks=[min(first,len(s)) if not right else max(0,len(s)-first) for s in seq]
        prefixes=Counter(c[i][0] for c,i in zip(candidates,picks))
        suffixes=Counter(c[i][1] for c,i in zip(candidates,picks))
        def price(frag,n,cap):
            # Size is the number of emitted ordered calls plus one selector arm.
            return 1+len(frag)+(1024 if n>=cap else 0)
        # Deterministic alternate sweeps, with an empty entry counted only if used.
        for epoch in range(14):
            updates=0
            for j in (range(len(seq)) if epoch%2==0 else reversed(range(len(seq)))):
                choices=candidates[j];old=picks[j];l,rr=choices[old]
                prefixes[l]-=1;suffixes[rr]-=1
                if prefixes[l]==0:del prefixes[l]
                if suffixes[rr]==0:del suffixes[rr]
                def score(i):
                    a,b=choices[i]
                    v=(0 if a in prefixes else price(a,len(prefixes),left))+(0 if b in suffixes else price(b,len(suffixes),right_cap))
                    return v,int(i!=old),i
                best=min(range(len(choices)),key=score)
                a,b=choices[best];prefixes[a]+=1;suffixes[b]+=1;picks[j]=best;updates+=best!=old
            if not updates:break
        a=tuple(prefixes);b=tuple(suffixes)
        counts=len(a),len(b)
        size=sum(len(s)+1 for side in (a,b) for s in side)
        cost=(max(0,len(a)-left)+max(0,len(b)-right_cap),size,len(a)+len(b))
        return cost,(a,b),dict(zip(seq,picks))
    best=None
    for limits in budgets:
        for k in (1,2,3,4,5,6):
            for right in (False,True):
                result=solve(k,right,limits)
                if best is None or result[0]<best[0]:best=result
    _,(pre,suf),splits=best
    pre=sorted(pre);suf=sorted(suf)
    pi={v:i for i,v in enumerate(pre)};si={v:i for i,v in enumerate(suf)}
    pairs={}
    for s,i in splits.items():
        k=(pi[s[:i]],si[s[i:]])
        assert pre[k[0]]+suf[k[1]]==s
        pairs[s]=k
    return pre,suf,pairs

