from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from pe_vectors import prepare
from profile_corpus import deb_binary
from layout import describe,verify
import hashlib,io,json,math,os,platform,random,shutil,struct,subprocess as sp,zipfile

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    spec=rd(r/'source.json'); host=platform.machine();official=rd(r/'pe-inputs.json')
    meta=prepare(w,official);assert meta==official;save('inputs',meta)
    sources={k:(w/'libjpeg-pe32.text',w/(k+'.tsv'),'32') for k in meta['sets']}
    for k in ('putty-32-0.85','jpeg-avx2-i386','libmvec-amd64'):
        sources[k]=cases[k+'/0'][1:]
    ref=rd(r/'extensions.json')
    package=w/'python312.zip';run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',ref['url'],'-o',package);assert sha(package)==ref['package']
    q=ref['modules']['python312.dll']
    with zipfile.ZipFile(package) as zp:member=zp.read('python312.dll')
    package.unlink();assert hashlib.sha256(member).hexdigest()==q['file_sha256']
    pe=struct.unpack_from('<I',member,60)[0];n=struct.unpack_from('<H',member,pe+6)[0];beg=pe+24+struct.unpack_from('<H',member,pe+20)[0]
    hdr,=[k for k in range(beg,beg+n*40,40) if member[k:k+8].rstrip(b'\0')==b'.text']
    size,_,_,at=struct.unpack_from('<IIII',member,hdr+8);binary=w/'python.text';binary.write_bytes(member[at:at+size]);assert sha(binary)==q['text_sha256'] and size==q['bytes']
    ix=w/'python.tsv';ix.write_text(f"0 {size} {q['base']}\n");sources['cpython-pe32']=(binary,ix,'32')
    foreign={};known=rd(r/'previous-inputs.json')
    for q in rd(r/'training.json'):
        name=q['arch']
        if name in foreign:continue
        deb=w/(name+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb);assert sha(deb)==known[name]['package']
        raw=deb_binary(deb,'ls');section=ELFFile(io.BytesIO(raw)).get_section_by_name('.text');f=w/(name+'-ls.text');f.write_bytes(section.data());assert sha(f)==known[name]['text'];foreign[name]=('aarch64' if name=='arm64' else name,f,section['sh_addr']);deb.unlink()
    assert len(foreign)==5
    driver=w/'att.o';run('clang++','-std=c++17','-O3','-DNDEBUG','-I',base,'-I',base/'include','-c',r/'att-driver.cpp','-o',driver)
    control=w/'public.o';run('clang++','-std=c++17','-O3','-DNDEBUG','-I',base/'include','-c',r/'public-only.cpp','-o',control)
    labels=[*spec,'byte_generic','both_generic'];layouts={};redirects={};semantic={}
    archives={}
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
        archives[tag]=sha(lib)
        if tag in ('byte','both'):
            unit=w/'stream';run('clang','-std=c11','-O2','-DCAPSTONE_HAS_X86','-DX86_ATT_REGISTER_OUTPUT','-DCAPSTONE_USE_SYS_DYN_MEM','-I',base,'-I',base/'include',r/'stream.c',lib,'-lm','-o',unit)
            semantic[tag]=int(get(unit));assert semantic[tag]==rd(r/'stream-size.json')['states']
        for choice in ([tag,tag+'_generic'] if tag in ('byte','both') else [tag]):
            alias=['X86_ATT_appendU8'] if choice!=tag else []
            args=[v for name in alias for v in ('-Wl,--wrap='+name,'-Wl,--defsym=__wrap_'+name+'=SStream_concat')]
            for family,obj in [('api',control),('att',driver)]:
                exe=w/(family+'-'+choice);run('clang++',obj,*args,'-Wl,--build-id=none',lib,*([ice_lib] if family=='att' else []),*flags,'-o',exe)
                shutil.copyfile(exe,w/(exe.name+'-copy'))
                if tag in ('byte','both'):
                    info=describe(exe);layouts.setdefault(family,{})[choice]=info
                    if alias:redirects[family+'/'+choice]=verify(exe,w/(family+'-'+tag),info,layouts[family][tag],alias)
    save('matched-layout',redirects);save('images',layouts);save('streams',semantic)
    assert len(redirects)==4
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});times={}
    def bench(family,experiments):
        fixed=FixedProgram(w,family,save,labels)
        for key,arguments,repeat_slot in experiments:
            tags=[l+c for l in labels for c in ('','-copy')]
            def one(label,n):
                args=list(arguments);args[repeat_slot]=str(n)
                v=list(map(int,get('setarch',host,'-R',fixed.select(label),*args).split()));assert len(v)==6 and min(v[:2])>0;return v
            once=[one(t,1) for t in tags];assert all(v[2:]==once[0][2:] for v in once)
            reps=max(1,math.ceil(6e6/min(v[0] for v in once)));want=one(tags[0],reps)[2:]
            rng=random.Random(key+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID']);blocks=[]
            for _ in range(19):
                rng.shuffle(tags);block={}
                for tag in tags+tags[::-1]:
                    val=one(tag,reps);assert val[2:]==want;pair=block.setdefault(tag,[0,0]);pair[0]+=val[0];pair[1]+=val[1]
                blocks.append(block)
            times[key]=dict(records=once[0][2:],repetitions=reps,blocks=blocks);save('timings',times)
    jobs=[]
    for name,(f,ix,bits) in sources.items():
        for api in ('capstone','private'):
            for mode in (1,2):
                jobs.append((f'att/{name}/{api}/{mode}',[api,str(mode),'1',f,ix,bits],2))
    bench('att',jobs);jobs=[]
    for name,(arch,path,address) in foreign.items():
        for mode in (0,1,2):
            jobs.append((f'control/{name}-ls/{mode}',[arch,path,str(mode),'1',str(address)],3))
    for name in ('putty-32-0.85','jpeg-avx2-i386','libmvec-amd64'):
        f,ix,bits=sources[name];addr,={int(s[2])-int(s[0]) for s in (l.split() for l in ix.read_text().splitlines())}
        for mode in (0,1,2):jobs.append((f'control/{name}/{mode}',['i386' if bits=='32' else 'amd64',f,str(mode),'1',str(addr)],3))
    bench('api',jobs)
    assert len(times)==48
    save('complete',dict(complete=True,source=spec,isa=host,rows=len(times),archives=archives,streams=semantic,layout=redirects,hashes={k:[sha(v[0]),sha(v[1])] for k,v in sources.items()}))
