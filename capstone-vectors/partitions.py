import hashlib,subprocess as sp
def select(w,cases,save):
    f,idx,bits=cases['jpeg-avx2-i386/0'][1:];assert bits=='32'
    response=sp.check_output([w/'partition',f,idx],text=True)
    groups={'jpeg-c5':[],'jpeg-rest':[]};lengths={k:[0,0] for k in groups}
    old=None;start=end=pc=0;input_extents=[];seen=0
    def flush():
        if old is not None:groups[old].append((start,end-start,pc))
    for line in response.splitlines():
        tag,offset,length,address=line.split();off,n,ip=map(int,(offset,length,address))
        if tag=='extent':
            flush();old=None;input_extents.append((off,n,ip));continue
        assert tag in ('0','1') and 1<=n<=15;key='jpeg-c5'if tag=='1'else'jpeg-rest'
        if key!=old:
            flush();old=key;start=end=off;pc=ip
        assert end==off and ip==pc+(off-start);end+=n;seen+=1
        lengths[key][0]+=1;lengths[key][1]+=n
    flush();assert input_extents==[tuple(map(int,row.split()))for row in idx.read_text().splitlines()]
    assert seen==7764 and lengths['jpeg-c5'][0]==4115 and sum(v[1] for v in lengths.values())==sum(row[1]for row in input_extents),lengths
    paths={}
    for key,extents in groups.items():
        index=w/(key+'.tsv');index.write_text(''.join('%d %d %d\n'%row for row in extents))
        paths[key]=dict(extents=len(extents),records=lengths[key][0],bytes=lengths[key][1],sha256=hashlib.sha256(index.read_bytes()).hexdigest())
        cases[key+'/0']=(0,f,index,bits)
    save('partitions',dict(paths=paths,original_extents=len(input_extents),trace_sha256=hashlib.sha256(response.encode()).hexdigest()))

