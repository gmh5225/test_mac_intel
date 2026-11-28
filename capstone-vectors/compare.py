import hashlib, math, os, random, subprocess as sp
def run_programs(root,w,cases,foreign,save):
    keys=('base','lane','word')
    tags={x+s:x for x in keys for s in ('','+copy')}
    results={}
    def one(name, family, args, count):
        path=w/(family+'-selected')
        hashes={binary:hashlib.sha256((w/(family+'-'+binary)).read_bytes()).hexdigest() for binary in ('selected','trace')}
        def visit(tag,n,diagnostic=False):
            exe=w/(family+'-trace') if diagnostic else path
            cmd=['setarch',os.uname().machine,'-R',exe,*args(n)]
            proc=sp.run(cmd,env=dict(os.environ,STUDY_ADDRESS_PROJECTOR=tag),capture_output=True,text=True,check=True)
            fields=list(map(int,proc.stdout.split()))
            calls=list(map(int,proc.stderr.split('address-translations ')[-1].split())) if diagnostic else None
            return fields,calls
        controls={k:visit(k,1,True) for k in keys}
        refs,observed=controls['base']
        assert all(v[0][2:]==refs[2:] and v[1]==observed for v in controls.values())
        if family=='foreign':assert observed==[0,0]
        if name=='private/libmvec-amd64/2':assert observed[0]>0
        warm=visit('base',1)[0]
        stock=list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',w/(family+'-stock'),*args(1)]).split()))
        assert warm[2:]==refs[2:]==stock[2:]
        n=max(1,math.ceil(15e6/warm[0]))
        checks={k:visit(v,n)[0][2:]for k,v in tags.items()};assert all(z==checks['base'] for z in checks.values())
        order=list(tags);rng=random.Random('same-address-projection/'+name);blocks=[]
        for _ in range(count):
            rng.shuffle(order);block={}
            for label in order+order[::-1]:
                sample=visit(tags[label],n)[0];assert sample[2:]==checks[label]
                pair=block.setdefault(label,[0,0]);pair[0]+=sample[0];pair[1]+=sample[1]
            blocks.append(block)
        results[name]=dict(n=n,checks=checks,blocks=blocks,calls=observed,inode=path.stat().st_ino,sha=hashes)
        save('timings',results)
    for key,(mode,blob,ext,bits) in cases.items():
        for route in ('private','capstone'):
            def args(n):return [route,str(mode),str(n),blob,ext,str(bits)]
            name=key.split('/')[0]
            one(route+'/'+key,'x86',args,35 if name in ('libmvec-amd64','putty-32-0.85','jpeg-avx2-i386') else 17)
    for row in foreign:
        for mode in (0,1,2):
            def args(n):return [row['arch'],w/(row['name']+'.text'),str(mode),str(n)]
            one('foreign/'+row['name']+'/'+str(mode),'foreign',args,17)
    assert len(results)==51

