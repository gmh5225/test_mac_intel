import hashlib,math,os,random,subprocess as sp

def measure(w,cases,manifest,save):
    _,file,_,bits=cases['libssl3t64-amd64/1']
    spans=[tuple(row[:3]) for row in manifest['provenance']['libssl3t64-amd64']['excluded_incompatible_extents']]
    assert bits=='64' and len(spans)==6 and sum(row[1]for row in spans)==19594
    extents=w/'ifma-six.tsv'
    def write(spans):extents.write_text(''.join('%d %d %d\n'%row for row in spans))
    def run(*args):
        return sp.check_output(['setarch',os.uname().machine,'-R',w/'runner',*list(map(str,args))],text=True)
    write(spans)
    audits=[list(map(int,line.split()))for line in run('audit',0,1,file,extents,bits).splitlines()]
    assert len(audits)==6 and all(tuple(v[:3])==row and v[3]==v[4] and v[5]==v[1]for v,row in zip(audits,spans)) and sum(v[3]for v in audits)==3277
    data={};save('restored-source',dict(spans=spans,extents_sha256=hashlib.sha256(extents.read_bytes()).hexdigest(),audits=audits))
    for selection,chosen in [('all',spans)]+[(hex(v[2]),[v])for v in spans]:
        write(chosen);want=sum(v[3]for v in audits if tuple(v[:3])in chosen)
        for mode in range(3):
            labels=['public','public-copy','private','private-copy','intel','intel-copy']
            if mode:labels+=['fast','fast-copy']
            def visit(tag,n):
                engine=tag.removesuffix('-copy');engine={'public':'capstone','intel':'iced'}.get(engine,engine)
                z=list(map(int,run(engine,mode,n,file,extents,bits).split()));assert len(z)==6 and min(z[:2])>0;return z
            one={t:visit(t,1)for t in labels}
            assert all(z[2:4]==[want,0] and z[4]==one['public'][4]for z in one.values())
            n=max(1,math.ceil(7e6/min(z[0]for z in one.values())))
            ref={t:visit(t,n)[2:]for t in labels};assert all(v==ref[t.removesuffix('-copy')] for t,v in ref.items())
            gen=random.Random(selection+'/'+str(mode));blocks=[]
            for i in range(17):
                gen.shuffle(labels);trial={}
                for t in labels+labels[::-1]:
                    z=visit(t,n);assert z[2:]==ref[t];j=trial.setdefault(t,[0,0]);j[0]+=z[0];j[1]+=z[1]
                blocks.append(trial)
            data[selection+'/'+str(mode)]=dict(reps=n,once=one,ref=ref,cycles=blocks)
        save('restored-iced',data)

