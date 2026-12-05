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
    # A false return selects the original canonical fallback for the same bytes.
    # Every timing image gets the same inert function, including the normal image.
    probe=w/'decline.c'
    probe.write_text('#include <capstone/capstone.h>\nstruct cs_struct; __attribute__((noinline,used,section(".cs_diag_decline"))) bool cs_diag_decline(struct cs_struct *h,const uint8_t*c,size_t n,cs_insn*i,uint16_t*l){return false;}\n')
    decl=w/'decline.o';run('clang','-O2','-I',base/'include','-c',probe,'-o',decl)
    gas=w/'gas';gas.mkdir();ic=r.parent/'iced-source'
    assert get('git','-C',ic,'rev-parse','HEAD')==m['iced_revision']
    (gas/'Cargo.toml').write_text((r/'Cargo.toml').read_text().replace('ICED_ROOT',str(ic)).replace('"intel"','"gas"'))
    rust=(r/'iced.rs').read_text().replace('IntelFormatter','GasFormatter')+(r/'gas-smoke.rs').read_text()
    (gas/'iced.rs').write_text(rust);shutil.copyfile(r/'Cargo.lock',gas/'Cargo.lock')
    sp.run(['cargo','test','--release','--locked','--lib'],cwd=gas,check=True);sp.run(['cargo','build','--release','--locked'],cwd=gas,check=True)
    gas_lib=gas/'target/release/libiced_compare.a';iced=w/'iced-gas';run('clang++','-O3','-DNDEBUG','-std=c++17',r/'gas-only.cpp',gas_lib,*flags,'-o',iced);iced.chmod(0o555)
    assert ' cs_disasm_iter' not in get('nm','--defined-only',iced);iced_hash=sha(iced)
    from call_cost import cost
    objs={};driver_names=dict(att='att-driver.cpp',api='public-only.cpp');all_costs={};raw={};layout={}
    for family,filename in driver_names.items():
        source=(r/filename).read_text()
        for counted in (False,True):
            target=w/(family+('-count' if counted else '')+'.o')
            orig=source
            if counted:
                if family=='att':
                    mark='    Result timed=run(reps);';assert orig.count(mark)==1;orig=orig.replace(mark,'    CALLGRIND_ZERO_STATS;\n'+mark+'\n    CALLGRIND_DUMP_STATS_AT("measured decode");')
                else:
                    a='  const auto start = std::chrono::steady_clock::now();';b='  const uint64_t cpu_ns ='
                    assert orig.count(a)==orig.count(b)==1
                    orig=orig.replace(a,'  CALLGRIND_ZERO_STATS;\n'+a).replace(b,'  CALLGRIND_DUMP_STATS_AT("measured decode");\n'+b)
                orig='#include <valgrind/callgrind.h>\n'+orig
            loc=target.with_suffix('.cpp');loc.write_text(orig);run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',r,'-I',base/'include','-c',loc,'-o',target);objs[family,counted]=target
    variants=['base','early','early_off','records','records_off'];helper='X86_writeAttPackedMemory32'
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch)==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        if patch.stat().st_size:run('git','-C',base,'apply','--index',patch)
        assert get('git','-C',base,'write-tree')==node['tree'];run('cmake','--build',build,'--parallel','4','--target','capstone_static')
        for (family,counted),obj in objs.items():
            prefix=family+('-count' if counted else '')
            for choice in ([tag] if tag=='base' else [tag,tag+'_off']):
                off=choice.endswith('_off');args=['-Wl,-u,'+helper] if tag!='base' else []
                if off:args+=['-Wl,--wrap='+helper,'-Wl,--defsym=__wrap_'+helper+'=cs_diag_decline']
                exe=w/(prefix+'-'+choice);run('clang++',obj,decl,*args,'-Wl,--build-id=none',lib,*([gas_lib] if family=='att' else []),*flags,'-o',exe)
                if not counted:shutil.copyfile(exe,w/(exe.name+'-copy'))
                if tag!='base':
                    info=describe(exe);raw.setdefault(prefix,{})[choice]=info
                    if off:layout[prefix+'/'+tag]=verify(exe,w/(prefix+'-'+tag),info,raw[prefix][tag],[helper])
    assert len(layout)==8;save('matched-layout',layout);save('images',raw)
    records={};timings={};jobs={'att':[],'api':[]};aff=os.sched_getaffinity(0);os.sched_setaffinity(0,{min(aff)})
    for name in ('libjpeg-pe32-sse2','libjpeg-pe32-avx2','putty-32-0.85','cpython-pe32','libmvec-amd64'):
        buf,index,bits=sources[name]
        for mode in (1,2):
            for api in (('capstone','private') if name.startswith('libjpeg') else ('capstone',)):
                jobs['att'].append((name+'/'+api+'/'+str(mode),[api,str(mode),'1',buf,index,bits],2))
    for name,(arch,buf,addr) in foreign.items():
        for mode in (0,2):jobs['api'].append((name+'-ls/'+str(mode),[arch,buf,str(mode),'1',str(addr)],3))
    for family,samples in jobs.items():
        fixed=FixedProgram(w,family,save,variants)
        for key,args,index in samples:
            def one(label,n):
                z=list(args);z[index]=str(n)
                if label.startswith('iced'):z[0]='iced';exe=iced
                else:exe=fixed.select(label)
                values=list(map(int,get('setarch',host,'-R',exe,*z).split()));assert len(values)==6 and min(values[:2])>0;return values
            names=variants+(['iced'] if family=='att' else []);labels=[n+c for n in names for c in ('','-copy')]
            first={t:one(t,1) for t in labels};assert len({tuple(v[2:5]) for v in first.values()})==1 and len({v[5] for k,v in first.items() if not k.startswith('iced')})==1
            reps=max(1,math.ceil(7e6/min(v[0] for v in first.values())));truth={t:one(t,reps)[2:] for t in labels};blocks=[];rng=random.Random(key+os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME'])
            for _ in range(19):
                rng.shuffle(labels);block={}
                for t in labels+labels[::-1]:
                    row=one(t,reps);assert row[2:]==truth[t];v=block.setdefault(t,[0,0]);v[0]+=row[0];v[1]+=row[1]
                blocks.append(block)
            name=family+'/'+key;timings[name]=dict(records=first['base'][2:],blocks=blocks);save('timings',timings)
            if os.environ['RECORD_REPLICA']=='1' and key in ('libjpeg-pe32-sse2/capstone/2','libjpeg-pe32-avx2/capstone/1','libmvec-amd64/capstone/2','riscv64-ls/0','ppc64el-ls/2'):
                for tag in variants:
                    result=cost(w,[w/(family+'-count-'+tag),*args]);assert result['domain']==first[tag][2:5];all_costs.setdefault(name,{})[tag]=result
                save('profiles',all_costs)
    assert len(timings)==24 and len(all_costs)==(5 if os.environ['RECORD_REPLICA']=='1' else 0) and sha(iced)==iced_hash
    save('complete',dict(complete=True,isa=host,source=spec,rows=len(timings),iced=iced_hash,layout=layout,samples=meta))
