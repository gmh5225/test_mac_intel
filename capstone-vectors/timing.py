def run_guard(r,w,save,cases):
    from profile_corpus import deb_binary
    from elftools.elf.elffile import ELFFile
    from fixed_program import FixedProgram
    import hashlib,io,json,math,os,platform,random,subprocess as sp
    get=lambda *a:sp.check_output(a,text=True).strip()
    ref=json.loads((r/'final-images.json').read_bytes());stemlist=('score','att','foreign','api')
    targets={stem:FixedProgram(w,stem,save)for stem in stemlist}
    for stem in stemlist:
        for stage in ('base','leaf'):
            natural=hashlib.sha256((w/(stem+'-'+stage)).read_bytes()).hexdigest()
            if stage=='base':assert natural==ref[stem]['natural'][stage]
            ref[stem]['natural'][stage]=natural
            if stage=='base':assert targets[stem].hashes[stage]==ref[stem]['timed'][stage]
            ref[stem]['timed'][stage]=targets[stem].hashes[stage]
    actual={}
    for item in json.loads((r/'training.json').read_bytes()):
        name=item['arch']
        if name not in ('arm64','ppc64el','riscv64'):continue
        deb=w/(name+'.deb')
        sp.run(['curl','-fsSL','--retry','3','--max-time','120',item['url'],'-o',deb],check=True)
        assert hashlib.sha256(deb.read_bytes()).hexdigest()==item['package_sha256']
        elf=ELFFile(io.BytesIO(deb_binary(deb,'ls')));sec=elf.get_section_by_name('.text')
        raw=w/(name+'.text');raw.write_bytes(sec.data());deb.unlink();actual[name]=(raw,str(sec['sh_addr']))
    rows=[]
    for key in ('libssl3t64-amd64/0','openssl-expanded/0','libmvec-amd64/0','libmvec-amd64/1','putty-64-0.85/1','putty-complete/1','openssl-ifma/1','putty-32-0.85/1','putty-32-0.85/2'):
        mode,path,index,bits=cases[key]
        apis=('private','capstone') if mode==0 else (('capstone',) if key.startswith('putty-32') else ('private',))
        for api in apis:rows.append(('score',api+'/'+key,[api,str(mode),None,path,index,bits]))
    for key in ('putty-32-0.85/1','putty-32-0.85/2'):
        mode,path,index,bits=cases[key]
        rows.append(('att','capstone/'+key,['capstone',str(mode),None,path,index,bits]))
    for key in ('libmvec-amd64/0','libmvec-amd64/1'):
        mode,path,index,bits=cases[key];start,={int(z.split()[2])-int(z.split()[0]) for z in index.read_text().splitlines()}
        rows.append(('api',key,[{'64':'amd64','32':'i386'}[bits],path,str(mode),None,str(start)]))
    for name,outputs in (('ppc64el',(0,1,2)),('arm64',(0,1,2)),('riscv64',(2,))):
        raw,addr=actual[name];arch='aarch64' if name=='arm64' else name
        for mode in outputs:rows.append(('foreign',name+'/'+str(mode),[arch,raw,str(mode),None,addr]))
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});tags=['base','base-copy','leaf','leaf-copy'];answers={}
    for stem,key,args in rows:
        def visit(tag,n):
            exe=targets[stem].select(tag);cmd=['setarch',platform.machine(),'-R',exe,*[str(n) if x is None else x for x in args]]
            return list(map(int,get(*cmd).split()))
        first=visit('base',1);n=max(1,math.ceil(24e6/first[0]));truth=visit('base',n)[2:]
        blocks=[];rng=random.Random('mixed precise '+stem+key+os.environ['GITHUB_RUN_ID']+os.environ.get('RUNNER_NAME',platform.node()))
        for _ in range(31):
            rng.shuffle(tags);block={}
            for tag in tags+tags[::-1]:
                v=visit(tag,n);assert v[2:]==truth and min(v[:2])>0,(stem,key,tag)
                nums=block.setdefault(tag,[0,0]);nums[0]+=v[0];nums[1]+=v[1]
            blocks.append(block)
        answers[stem+'/'+key]=dict(blocks=blocks,repeats=n,truth=truth);save('recheck',answers)
    save('precise-complete',dict(complete=True,rows=len(rows),images=ref,cpu=get('lscpu'),isa=platform.machine()))

