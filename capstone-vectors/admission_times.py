import math,os,random,subprocess as sp

def measure(w,cases,save):
    prefix=['setarch',os.uname().machine,'-R'];rows={};traces={};modes={}
    def get(args):
        return list(map(int,sp.check_output(prefix+list(map(str,args)),text=True).split()))
    def verify(bits,detail,scenario,f,rg):
        group={t:get([w/'trace',t,bits,detail,scenario,f,rg])for t in ('stock','checked','hoisted','extent')}
        assert group['stock'][:4]==group['checked'][:4] and group['checked']==group['hoisted'] and group['extent'][:4]==group['stock'][:4],(bits,detail,scenario,group)
        return group
    for bits in (32,64):
        for detail in (0,1):
            for sc in (1,2,3):
                modes[f'{bits}/{detail}/{sc}']=verify(bits,detail,sc,'-','-')
    save('live-formatter-options',modes)
    for key,(mode,blob,rg,bits)in cases.items():
        if mode==0:continue
        traces[key]=verify(bits,int(mode==2),0,blob,rg);save('scope-records',traces)
        def read(tag,reps):
            image,engine=tag.split('/');return get([w/image,engine,mode,reps,blob,rg,bits])
        names=[i+'/'+t for i in ('ab','ba')for t in ('inner','checked','hoisted','extent','private','fast')]
        warm={t:read(t,1)for t in names}
        def verify_counts(z):
            for t,a in z.items():
                assert len(a)==6 and min(a[:2])>0 and a[2:5]==z['ab/private'][2:5],(key,t,a)
                if not t.endswith('fast'):assert a[2:]==z['ab/private'][2:]
        verify_counts(warm)
        reps=max(1,math.ceil(12000000/min(v[0]for v in warm.values())))
        reference={t:read(t,reps) for t in names};verify_counts(reference)
        gen=random.Random('live-extent/'+key);cycles=[]
        for i in range(17):
            gen.shuffle(names);pair={}
            for t in names+names[::-1]:
                a=read(t,reps);assert a[2:]==reference[t][2:];z=pair.setdefault(t,[0,0]);z[0]+=a[0];z[1]+=a[1]
            cycles.append(pair)
        rows[key]=dict(reps=reps,cycles=cycles,records={t:v[2:]for t,v in reference.items()});save('scope-timings',rows)

