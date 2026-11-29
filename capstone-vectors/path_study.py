"""Cross executable pathname length and file identity using the very same ELF bytes."""
import hashlib,os,random,subprocess as sp

def run(w,programs,save):
    first=w/'bulk-base';other=w/'bulk-base-copy'
    assert first.stat().st_ino!=other.stat().st_ino
    assert first.read_bytes()==other.read_bytes()
    short=w/'bulk-aa01';same_length=w/'bulk-aa02';long=w/'bulk-aa01-copy'
    other_short=w/'bulk-bb01';fixed=w/'bulk-choice'
    for p in (short,same_length,long):os.link(first,p)
    os.link(other,other_short)
    paths={'short':short,'same-length':same_length,'long':long,'fixed-a':fixed,'fixed-b':fixed}
    tags=list(paths);out={}
    for k,detail in (('arm64-cat',0),('ppc64el-cat',1),('putty-64-0.85',0)):
        f,unused,guest=programs[k];ranges=w/(k+'.natural')
        # arrays.check writes the original complete functions with a fourth column.
        assert ranges.is_file()
        def invoke(tag,n):
            p=paths[tag]
            if p==fixed:
                fixed.unlink(missing_ok=True);fixed.symlink_to((other_short if tag=='fixed-b'else short).name)
            assert p.stat().st_ino==(other if tag=='fixed-b'else first).stat().st_ino
            v=list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',p,'time',guest,f,ranges,str(detail),str(n),'-1'],text=True).split()))
            assert len(v)==8 and min(v[:2])>0
            return v
        probe=invoke('short',1);n=max(1,round(20_000_000/max(probe[:2])))
        expected=invoke('short',n)[2:];rng=random.Random('array-path-length/'+k);blocks=[]
        for unused in range(25):
            order=tags.copy();rng.shuffle(order);row={}
            for t in order+order[::-1]:
                v=invoke(t,n);assert v[2:]==expected
                x=row.setdefault(t,[0,0]);x[0]+=v[0];x[1]+=v[1]
            blocks.append(row)
        out[k]=dict(reps=n,fields=expected,cycles=blocks);save('pathname-cost',out)
    save('pathname-files',dict(sha256=hashlib.sha256(first.read_bytes()).hexdigest(),first=first.stat().st_ino,other=other.stat().st_ino,path_bytes={n:len(os.fsencode(p)) for n,p in paths.items()}))

