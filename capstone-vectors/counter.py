import collections
def profile(dump):
    lines=dump.read_text(errors='replace').splitlines()
    events=next(l.split()[1:] for l in lines if l.startswith('events:'))
    positions=len(next(l.split()[1:]for l in lines if l.startswith('positions:')))
    def vec():return [0]*len(events)
    exclusive=collections.defaultdict(vec);incoming=collections.defaultdict(vec)
    calls=collections.Counter();pending=None;owner=None;callee=None
    for line in lines:
        if line.startswith('fn='):owner=line[3:]
        elif line.startswith('cfn='):callee=line[4:]
        elif line.startswith('calls='):
            assert callee is not None
            pending=callee;calls[callee]+=int(line[6:].split()[0])
        elif line.startswith(('jump=','jcnd=')):pending=False
        elif line and line[0].isdigit():
            values=list(map(int,line.split()[positions:]))
            if pending is not False and owner:
                dest=exclusive[owner] if pending is None else incoming[pending]
                for i,v in enumerate(values):dest[i]+=v
            pending=None
    totals=list(map(int,next(l[8:]for l in lines if l.startswith('summary:')).split()))
    totals += [0]*(len(events)-len(totals))
    exclusive_total=[sum(z[i]for z in exclusive.values())for i in range(len(events))]
    assert exclusive and len(totals)==len(events) and {'Ir','Dr','Dw','Bc','Bi'}<=set(events) and totals[0]>0
    # In-flight requests at the very end of an epoch can cause a short difference.
    assert abs(exclusive_total[0]-totals[0])<max(100,totals[0]/1000),(exclusive_total,totals)
    return dict(events=events,totals=totals,exclusive_totals=exclusive_total,exclusive=dict(exclusive),incoming=dict(incoming),calls=calls)
