from pathlib import Path
import hashlib,math,os,platform,random,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def get(*args):return sp.check_output(args,text=True).strip()
    def run(*args):sp.run(args,check=True)
    def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
    assert platform.machine()=='x86_64'
    path=base/'cs.c';code=path.read_text();key='\tsize_t off = 0;\n\twhile (off < sizeof(insn->mnemonic) - 1'
    assert code.count(key)==1
    path.write_text(code.replace(key,'''	extern void capture_mnemonic(const char *source, size_t length);
	if (stream_length_valid && OS->index >= 7)
		capture_mnemonic(CS_SPLIT_TEXT, OS->index);
'''+key))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    run('clang++','-O3','-std=c++17','-I',base/'include',r/'capture.cpp',lib,'-o',w/'capture')
    run('clang++','-O3','-std=c++17','-Werror','-I',r,r/'replay.cpp','-o',w/'replay')
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    rows={};timing={}
    for k,(mode,raw,idx,bits) in cases.items():
        if mode==0:continue
        sample=w/'mnemonics.bin'
        decoded,traced=map(int,get(w/'capture',raw,idx,bits,str(mode),sample).split())
        distribution=list(map(int,get(w/'replay',sample,'verify','1').split()))
        assert len(distribution)==10 and sum(distribution[1:])==traced and 0<traced<=decoded and sample.stat().st_size==32*traced,(k,distribution,traced,decoded)
        rows[k]=dict(decoded=decoded,eligible=traced,sha256=sha(sample),prefix_marker=distribution[0],offset_of_first_stop=distribution[1:])
        def visit(engine,n):return list(map(int,get('setarch','x86_64','-R',w/'replay',sample,engine,str(n)).split()))
        first=visit('scalar',1);n=max(1,math.ceil(6e6/first[0]));target=first[2]*n
        tags=['scalar','scalar-copy','vector','vector-copy'];rng=random.Random(k+os.environ['GITHUB_RUN_ID']+os.environ.get('RUNNER_NAME',platform.node()));blocks=[]
        for _ in range(23):
            rng.shuffle(tags);block={}
            for t in tags+tags[::-1]:
                v=visit(t.split('-')[0],n);assert v[2]==target and min(v[:2])>0
                x=block.setdefault(t,[0,0]);x[0]+=v[0];x[1]+=v[1]
            blocks.append(block)
        timing[k]=dict(repeats=n,blocks=blocks,checksum=target);save('eligible',rows);save('replay-timing',timing);sample.unlink()
    assert len(rows)==len(timing)==18
    save('complete',dict(complete=True,source=m['base_commit'],cases=len(rows),replay_binary=sha(w/'replay')))

