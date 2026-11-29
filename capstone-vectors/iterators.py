import math,os,random,subprocess as sp
def compare(w,cases,foreign,save):
    from fixed_program import FixedProgram
    programs={k:FixedProgram(w,k,save) for k in ('iter','foreign')}
    workloads={}
    for k,(mode,file,ranges,bits) in cases.items():
        for route in ('private','capstone'):
            workloads[route+'/'+k]=('iter',[route,str(mode)], [file,ranges,bits])
    for f in foreign:
        for mode in (0,1,2):workloads['foreign/'+f['name']+'/'+str(mode)]=('foreign',[f['arch'],w/(f['name']+'.text'),str(mode)],[])
    assert len(workloads)==57
    tags=[t+s for t in ('base','minimal','fixed') for s in ('','-copy')];results={}
    for key,(kind,before,after) in workloads.items():
        def invoke(t,n):return list(map(int,sp.check_output(['setarch',os.uname().machine,'-R',programs[kind].select(t),*before,str(n),*after],text=True).split()))
        one={t:invoke(t,1) for t in tags};assert all(v[2:]==one['base'][2:]for v in one.values()) and one['base'][2]>0
        n=max(1,math.ceil(10000000/min(v[0]for v in one.values())));ref=invoke('base',n)[2:];gen=random.Random('real-array-iterator/'+key);order=list(tags);blocks=[]
        for i in range(17):
            gen.shuffle(order);trial={}
            for t in order+order[::-1]:
                z=invoke(t,n);assert z[2:]==ref and min(z[:2])>0
                v=trial.setdefault(t,[0,0]);v[0]+=z[0];v[1]+=z[1]
            blocks.append(trial)
        results[key]=dict(reps=n,once=one['base'][2:],cycles=blocks);save('other-iterator-times',results)
