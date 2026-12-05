from pathlib import Path
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
from profile_corpus import deb_binary
import hashlib,io,json,math,os,platform,random,shutil,subprocess as sp
def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    def run(*a):sp.run(a,check=True)
    def get(*a):return sp.check_output(a,text=True).strip()
    sha=lambda b:hashlib.sha256(b).hexdigest();rd=lambda f:json.loads(f.read_bytes())
    spec=rd(r/'source.json');host=platform.machine();assert host=='aarch64'
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert sha(patch.read_bytes())==node['sha256'] and get('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==node['tree']
        run('cmake','--build',build,'--parallel','4','--target','capstone_static');shutil.copyfile(lib,w/(tag+'.a'))
    leaf=w/'X86ATTRegisterOutput.c.o';leaf.write_bytes(sp.check_output(['ar','p',w/'reg.a',leaf.name]))
    assert leaf.name not in get('ar','t',w/'base.a').splitlines()
    scopes={};data={};keys=['cs_disasm_iter','PPC_LLVM_getInstruction','RISCV_getInstruction','RISCV_LLVM_printInstruction','ARM_getInstruction','AArch64_getInstruction','cs_decode_full_insn']
    for tag,archive,extra in [('base','base',[]),('dormant','base',[leaf]),('active','reg',[])]:
        exe=w/('api-'+tag)
        run('clang++','-O3','-std=c++17','-I',base/'include',r/'public-only.cpp',w/(archive+'.a'),*extra,*flags,'-o',exe)
        shutil.copyfile(exe,w/(exe.name+'-copy'))
        with exe.open('rb') as stream:
            elf=ELFFile(stream);text=elf.get_section_by_name('.text');syms=elf.get_section_by_name('.symtab');sections={s.name:[s['sh_addr'],s['sh_size']] for s in elf.iter_sections() if s.name in ('.text','.rodata','.cs_x86_att_register_text','.eh_frame','.data','.bss')}
            symbol={}
            for k in keys:
                rows=syms.get_symbol_by_name(k)
                if not rows:continue
                sym=rows[0];section=elf.get_section(sym['st_shndx']);pos=sym['st_value']-section['sh_addr'];n=sym['st_size']
                symbol[k]=dict(address=sym['st_value'],size=n,sha256=sha(section.data()[pos:pos+n]))
            assert all(k in symbol for k in keys[:4]);ro=elf.get_section_by_name('.rodata')
            scopes[tag]=dict(sections=sections,symbols=symbol,rodata_hash=sha(ro.data()),executable=sha(exe.read_bytes()))
    assert scopes['active']['sections']['.cs_x86_att_register_text'][1]==scopes['dormant']['sections']['.cs_x86_att_register_text'][1]
    save('layout',scopes)
    ref=rd(r/'previous-inputs.json')
    for q in rd(r/'training.json'):
        arch=q['arch']
        if arch not in ('arm','arm64','ppc64el','riscv64') or arch+'-ls' in data:continue
        deb=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',deb);assert sha(deb.read_bytes())==q['package_sha256']==ref[arch]['package']
        for cmd in (('ls','cat','cp') if arch=='riscv64' else ('ls',)):
            buf=deb_binary(deb,cmd);sec=ELFFile(io.BytesIO(buf)).get_section_by_name('.text');raw=sec.data()
            if cmd=='ls':assert sha(raw)==ref[arch]['text']
            path=w/(arch+'-'+cmd+'.text');path.write_bytes(raw);data[arch+'-'+cmd]=('aarch64' if arch=='arm64' else arch,path,sec['sh_addr'])
        deb.unlink()
    for name in ('putty-32-0.85','jpeg-avx2-i386','libmvec-amd64'):
        _,f,index,bits=cases[name+'/0'];addr,={int(v.split()[2])-int(v.split()[0]) for v in index.read_text().splitlines()};data[name]=('i386' if bits=='32' else 'amd64',f,addr)
    fixed=FixedProgram(w,'api',save,('base','dormant','active'));os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});times={}
    for name,(arch,f,addr) in data.items():
        for mode in ((1,2) if arch in ('riscv64','arm','aarch64') else (0,1,2)):
            key=name+'/'+str(mode)
            def visit(label,n):
                z=list(map(int,get('setarch',host,'-R',fixed.select(label),arch,f,str(mode),str(n),str(addr)).split()));assert len(z)==6 and min(z[:3])>0;return z
            labels=[t+c for t in scopes for c in ('','-copy')];one=[visit(t,1) for t in labels];assert all(z[2:]==one[0][2:] for z in one)
            n=max(1,math.ceil(10e6/min(z[0] for z in one)));want=visit('base',n)[2:];rng=random.Random(key+os.environ['RUNNER_NAME']+os.environ['GITHUB_RUN_ID']);blocks=[]
            for _ in range(19):
                rng.shuffle(labels);block={}
                for label in labels+labels[::-1]:
                    z=visit(label,n);assert z[2:]==want
                    pos=block.setdefault(label,[0,0]);pos[0]+=z[0];pos[1]+=z[1]
                blocks.append(block)
            times[key]=dict(repetitions=n,domain=want,blocks=blocks);save('timings',times)
    save('complete',dict(complete=True,source=spec,programs=len(data),rows=len(times),inputs={n:sha(v[1].read_bytes()) for n,v in data.items()}))
