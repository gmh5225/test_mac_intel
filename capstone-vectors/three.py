from pathlib import Path
from bisect import bisect_right
from elftools.elf.elffile import ELFFile
import hashlib,json,os,subprocess as sp

def group(r,w,base,build,lib,ice_lib,flags,save,manifest,cases):
    exe=w/'runner';sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    ref=json.loads((r/'record-reference.json').read_bytes());src=json.loads((r/'source.json').read_bytes())['base']
    assert sha(exe)==ref['score_program'] and sha(lib)==ref['archive']
    assert sp.check_output(['git','-C',base,'write-tree'],text=True).strip()==src['tree']
    with exe.open('rb') as fd:
        elf=ELFFile(fd);assert elf['e_type']=='ET_EXEC'
        funcs=sorted((s['st_value'],s['st_size'],s.name) for s in elf.get_section_by_name('.symtab').iter_symbols() if s['st_info']['type']=='STT_FUNC' and s['st_size'])
    starts=[v[0] for v in funcs]
    def frame(pc):
        if pc==1:return ['<shared-library>',0]
        i=bisect_right(starts,pc)-1
        if i>=0 and funcs[i][0]+funcs[i][1]>pc:return [funcs[i][2],pc-funcs[i][0]]
        return ['<unresolved>',pc]
    observer=w/'lengths.so';sp.run(['clang','-std=c11','-Werror','-O2','-fPIC','-shared','-fno-builtin-strlen',r/'lengths.c','-ldl','-o',observer],check=True)
    rows={}
    for name in ('libmvec-amd64','openssl-ifma','jpeg-avx2-i386','libssl3t64-i386','putty-32-0.85','putty-64-0.85'):
        _,data,index,bits=cases[name+'/0']
        for mode in ('1','2'):
            for api in ('private','capstone','fast'):
                obs=[];oracles=[]
                for n in (1,2):
                    args=[exe,api,mode,str(n),data,index,bits]
                    want=list(map(int,sp.check_output(args,text=True).split()))[2:]
                    path=w/'sites.tsv';z=sp.run(args,capture_output=True,text=True,env=dict(os.environ,LD_PRELOAD=str(observer),DECODER_LENGTH_SITES=str(path)))
                    assert z.returncode==0 and list(map(int,z.stdout.split()))[2:]==want,(name,api,mode,z.returncode,z.stderr[-700:])
                    obs.append({int(k,16):[int(c),int(b)] for k,c,b in (l.split() for l in path.read_text().splitlines())});path.unlink();oracles.append(want)
                assert oracles[1][:2]==[2*v for v in oracles[0][:2]] and oracles[0][0]>0
                first,second=obs;sites=[]
                for pc in first.keys()|second.keys():
                    hits,size=(b-a for a,b in zip(first.get(pc,(0,0)),second.get(pc,(0,0))))
                    assert hits>=0 and size>=0
                    if hits:sites.append(dict(pc=hex(pc),frame=frame(pc),calls=hits,bytes=size))
                if api!='fast':assert sum(v['calls'] for v in sites)>=2*oracles[0][0]
                rows[name+'/'+mode+'/'+api]=dict(oracle=oracles[0],sites=sorted(sites,key=lambda v:(-v['calls'],v['pc'])),text=sha(data),ranges=sha(index))
                save('lengths',rows)
    assert len(rows)==36
    save('complete',dict(complete=True,archive=sha(lib),executable=sha(exe),source=src))

