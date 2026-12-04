from pathlib import Path
from collections import Counter
import hashlib,json,os,platform,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,manifest,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    run=lambda *a:sp.run(a,check=True)
    get=lambda *a:sp.check_output(a,text=True).strip()
    ref=rd(r/'record-reference.json');source=rd(r/'source.json')['base'];original=w/'runner'
    assert sha(lib)==ref['archive'] and sha(original)==ref['score_program'] and get('git','-C',base,'write-tree')==source['tree']
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    option='-DCAPSTONE_X86_COMPACT_SCALAR_ROWS'
    assert all(option in q['command'] for q in rd(build/'compile_commands.json') if Path(q['file']).name in ('X86Sse64Output.c','X86Disassembler.c','X86OutputIterator.c'))
    common=['-O3','-DNDEBUG',option,'-I',base,'-I',base/'include','-I',r]
    replay=w/'replay'
    run('clang++','-std=gnu++17','-Wno-c99-designator',*common,r/'replay.cpp','-o',replay)
    test=get(replay,'--self','1').split()
    assert test[0]=='shapes' and list(map(int,test[1:4]))==[2552,319,121] and list(map(int,test[-3:]))==[328,624,80],test
    header=base/'arch/X86/X86SimpleOutput.h';text=header.read_text()
    anchor='\tmemset(detail, 0, offsetof(cs_detail, x86) + sizeof(cs_x86));';assert text.count(anchor)==1
    header.write_text(text.replace(anchor,'''	extern void observe_scalar_detail(const struct X86SimpleOutput *, uint8_t, uint8_t, uint8_t, uint16_t, uint16_t);
	observe_scalar_detail(row, opcode, rex, modrm, first, second);
'''+anchor))
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    cap=w/'capture.o';run('clang','-std=c11',*common,'-c',r/'capture.c','-o',cap)
    exe=w/'traced';run('clang++',w/'driver.o',cap,lib,ice_lib,*flags,'-o',exe)
    claims=rd(r/'live-sites.json');results={}
    for name,minimum in claims.items():
        _,data,index,bits=cases[name+'/0'];trace=w/'shape-input.bin'
        args=['private','3','1',data,index,bits]
        truth=list(map(int,get(original,*args).split()))[2:]
        z=sp.run([exe,*args],text=True,capture_output=True,env=dict(os.environ,SCALAR_DETAIL_TRACE=str(trace)))
        assert z.returncode==0 and list(map(int,z.stdout.split()))[2:]==truth,(name,z.returncode,z.stderr[-600:])
        with trace.open('r+b') as file:
            length=os.fstat(file.fileno()).st_size;assert length%(2*80)==0 and length//160>=minimum>0,(name,length,minimum)
            half=length//2;first=file.read(half);second=file.read();assert first==second
            checksum=hashlib.sha256(first).hexdigest();file.truncate(half)
        seed=int(hashlib.sha256((name+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID']).encode()).hexdigest()[:8],16)
        lines=get('setarch',platform.machine(),'-R',replay,trace,str(seed)).splitlines();trace.unlink()
        head,*blocks=lines;word,*profile=head.split();assert word=='shapes';counts=list(map(int,profile));assert counts[0]==half//80 and counts[-3:]==[328,624,80]
        observations={};digests={}
        for row in blocks:
            mask,b,m,cpu,wall,digest=map(int,row.split())
            assert mask in (0,31) and 0<=b<19 and 0<=m<3 and min(cpu,wall)>0 and digests.setdefault(mask,digest)==digest
            pair=observations.setdefault(str(mask),{}).setdefault(str(b),{}).setdefault(str(m),[0,0,0])
            pair[0]+=cpu;pair[1]+=wall;pair[2]+=1
        assert len(blocks)==2*19*3*2 and all(len(b)==19 and all(len(g)==3 and all(z[-1]==2 for z in g.values()) for g in b.values()) for b in observations.values())
        results[name]=dict(records=truth,trace_hash=checksum,shapes=counts,output=digests,samples=observations,text=sha(data),ranges=sha(index))
        save('replays',results)
    save('complete',dict(complete=True,source=source,reference=ref,traced=sha(exe),replay=sha(replay),cases=len(results),cpu=get('lscpu')))

