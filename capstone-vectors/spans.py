def trace_offsets(data, size):
    at=0;rows={}
    for n in data:
        assert 0<=n<=15;rows[at]=n;at+=max(1,n)
    assert at==size
    return rows

def ranges(trace_bytes,size):
    traces=[trace_offsets(v,size)for v in trace_bytes]
    capstone,iced=traces[0],traces[-1]
    accepted=[];skip=[];good=bad=0
    for at,n in capstone.items():
        end=at+max(1,n)
        if all(v.get(at)==n for v in traces[1:]):
            if accepted and accepted[-1][1]==at:accepted[-1][1]=end
            else:accepted.append([at,end])
            good+=n>0;bad+=n==0
    last=0
    for a,b in accepted:
        if a>last:skip.append([last,a])
        last=b
    if last<size:skip.append([last,size])
    assert sum(b-a for a,b in accepted+skip)==size
    return accepted,dict(omitted=skip,bytes=sum(b-a for a,b in accepted),valid=good,invalid=bad,total_text_bytes=size,attempts=[len(x)for x in traces],iced_invalid=list(iced.values()).count(0))

