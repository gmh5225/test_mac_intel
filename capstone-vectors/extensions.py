from fixed_program import FixedProgram
import hashlib,io,json,math,os,random,struct,subprocess as sp,zipfile

def measure(r,w,base,save,arch):
    ref=json.loads((r/'extensions.json').read_bytes())
    sha=lambda b:hashlib.sha256(b).hexdigest()
    def out(*a):return sp.check_output(a,text=True).strip()
    blob=sp.check_output(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url']])
    assert sha(blob)==ref['package']
    compare=w/'extension-compare'
    sp.run(['clang++','-std=c++17','-O2','-I',base/'include',r/'extension-compare.cpp','-ldl','-o',compare],check=True)
    primary=w/'primary-compare'
    sp.run(['clang++','-std=c++17','-O2','-I',base/'include',r/'pe32-real-full.cpp','-ldl','-o',primary],check=True)
    records={};paths={}
    with zipfile.ZipFile(io.BytesIO(blob)) as package:
        for name,shape in ref['modules'].items():
            data=package.read(name);pe=struct.unpack_from('<I',data,60)[0]
            assert sha(data)==shape['file_sha256'] and data[pe:pe+4]==b'PE\0\0'
            machine,n,_,_,_,opt,_=struct.unpack_from('<HHIIIHH',data,pe+4);start=pe+24;assert machine==0x14c
            sec,=[o for o in range(start+opt,start+opt+40*n,40) if data[o:o+8].rstrip(b'\0')==b'.text']
            size,rva,rawsz,raw=struct.unpack_from('<4I',data,sec+8);body=data[raw:raw+min(size,rawsz)]
            address=struct.unpack_from('<I',data,start+28)[0]+rva
            assert sha(body)==shape['text_sha256'] and address==shape['base'] and len(body)==shape['bytes']
            f=w/(name+'.bin');idx=w/(name+'.tsv');f.write_bytes(body);idx.write_text(f'0 {len(body)} {address}\n');paths[name]=(f,idx)
            records[name]={}
            for tag in ('entry','records'):
                values=[list(map(int,out(primary if shape.get('primary') else compare,w/'base.so',w/(tag+'.so'),f,idx,'32',str(route)).split())) for route in range(8)]
                assert all(v==shape['results'][str(i)] for i,v in enumerate(values)),(name,tag,values)
                records[name][tag]=values
    save('extension-records',records)
    timers={stem:FixedProgram(w,stem,save) for stem in ('score','att')}
    tags=['base','base-copy','entry','entry-copy','records','records-copy']
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    results={}
    for name,(f,idx) in paths.items():
        for stem,program in timers.items():
            for engine in ('capstone','private'):
                for mode in (1,2):
                    key='/'.join((stem,engine,name,str(mode)))
                    def visit(tag,n):
                        values=list(map(int,out('setarch',arch,'-R',program.select(tag),engine,str(mode),str(n),f,idx,'32').split()))
                        assert len(values)==6 and min(values[:2])>0
                        return values
                    first=[visit(t,1) for t in tags]
                    shape=ref['modules'][name]['results']['0']
                    assert all(v[2:]==first[0][2:] and v[2:4]==shape[:2] for v in first),(key,first,shape)
                    n=max(1,math.ceil(8e6/min(v[0] for v in first)));truth=visit('base',n)[2:]
                    rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+key);blocks=[]
                    for _ in range(19):
                        rng.shuffle(tags);block={}
                        for tag in tags+tags[::-1]:
                            row=visit(tag,n);assert row[2:]==truth
                            total=block.setdefault(tag,[0,0]);total[0]+=row[0];total[1]+=row[1]
                        blocks.append(block)
                    results[key]=dict(one=first[0][2:],expected=truth,reps=n,blocks=blocks)
                    save('extension-timings',results)
    assert len(results)==88
