import hashlib,math,os,random,statistics,subprocess as sp

def measure(w,cases,save):
    exe=w/'same-image'
    def sha():return hashlib.sha256(exe.read_bytes()).hexdigest()
    before=sha();inode=exe.stat().st_ino;rows={}
    for name in ('libmvec-amd64','libssl3t64-amd64','putty-32-0.85','libssl3t64-i386'):
        for mode in (1,2):
            key=name+'/'+str(mode);_,blob,ext,bits=cases[key]
            def visit(tag,reps):
                env={**os.environ,'CS_MEASURE_MEMORY_RECORD':str(int(tag.startswith('on')))}
                return list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',exe,'private',str(mode),str(reps),blob,ext,bits],env=env).split()))
            order=['off','on','off-copy','on-copy']
            rates=[visit(tag,1)[0] for tag in order]
            reps=max(1,math.ceil(15e6/min(rates)));records={tag:visit(tag,reps)[2:]for tag in order}
            assert all(v==records['off'] for v in records.values())
            rng=random.Random('same-vex-memory/'+key);blocks=[]
            for i in range(35):
                rng.shuffle(order);block={}
                for tag in order+order[::-1]:
                    nums=visit(tag,reps);assert nums[2:]==records[tag]
                    pair=block.setdefault(tag,[0,0])
                    pair[0]+=nums[0];pair[1]+=nums[1]
                blocks.append(block)
            rows[key]=dict(reps=reps,observations=records,blocks=blocks)
            save('same-image-times',rows)
    assert sha()==before and inode==exe.stat().st_ino
    save('same-image',dict(sha256=before,inode=inode,programs=list(rows),visit_order='shuffled and reversed within each block; same inode, setarch -R and equal-length selector values'))
