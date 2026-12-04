import hashlib,io,json,os,subprocess as sp
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
from costs import parse,events

def collect(r,w,save,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    epoch=w/'epoch.so'
    sp.run(['clang','-std=c11','-fPIC','-shared','-O2',r/'epoch.c','-ldl','-o',epoch],check=True)
    descriptors={}
    for key in ('cpython-pe32','sqlite-pe32','libmvec-amd64'):
        mode='1' if key=='libmvec-amd64' else '0'
        _,body,index,bits=cases[key+'/'+mode]
        descriptors[key]=('score-'+mode,'score',['capstone',mode,'REPLAY',body,index,bits])
    _,body,index,bits=cases['putty-32-0.85/0'];address,={int(x.split()[2])-int(x.split()[0]) for x in index.read_text().splitlines()}
    descriptors['putty-pe32']=('api-0','api',['i386',body,'0','REPLAY',str(address)])
    spec,=[s for s in rd(r/'training.json') if s['arch']=='riscv64'];deb=w/'rv.deb';sp.run(['curl','-fsSL','--retry','4','--retry-all-errors',spec['url'],'-o',deb],check=True)
    assert sha(deb)==spec['package_sha256'];image=ELFFile(io.BytesIO(deb_binary(deb,'ls')));section=image.get_section_by_name('.text');body=w/'rv-ls.text';body.write_bytes(section.data());deb.unlink()
    chk=rd(r/'riscv-mode-inputs.json')['riscv64-ls'];assert sha(body)==chk['text'] and section['sh_addr']==chk['address']
    descriptors['riscv-ls']=('options-6','options',['riscv64',body,'6','REPLAY',str(chk['address'])])
    rows={};shapes={}
    for key,(case,stem,form) in descriptors.items():
        for tag in ('base','entry','records'):
            exe=w/(stem+'-'+tag);exe.chmod(0o755);results=[];counts=[]
            for n in (1,2):
                args=[exe,*[str(n) if t=='REPLAY' else t for t in form]]
                truth=list(map(int,sp.check_output(args,text=True).split()))[2:];dump=w/'trace.profile'
                z=sp.run(['valgrind','--tool=callgrind','--instr-atstart=no','--dump-instr=yes','--dump-line=no','--compress-strings=no','--compress-pos=no','--cache-sim=yes','--branch-sim=yes','--callgrind-out-file='+str(dump),*args],capture_output=True,text=True,env=dict(os.environ,LD_PRELOAD=str(epoch)),timeout=750)
                assert z.returncode==0 and 'decoder-profile-edges=2' in z.stderr and list(map(int,z.stdout.split()))[2:]==truth,(key,tag,z.stderr[-1400:])
                file=dump.with_name(dump.name+'.1');counts.append(parse(file,exe));results.append(truth);file.unlink();dump.unlink()
            assert results[1][:2]==[2*x for x in results[0][:2]]
            (ta,fa,ca),(tb,fb,cb)=counts
            totals={e:tb[e]-ta[e] for e in events}
            funcs={name:{e:fb[name][e]-fa[name][e] for e in events} for name in fa.keys()|fb.keys()}
            assert all(totals[e]==sum(row[e] for row in funcs.values()) for e in events)
            hot=sorted(funcs,key=lambda s:-funcs[s]['Ir'])[:25]
            always=('cs_disasm_iter','cs_decode_full_insn','X86_disasmIterText','X86_disasmIter32','RISCV_getInstruction','RISCV_LLVM_printInstruction','tryOutput32','tryOutput64')
            owners={name:f for name,f in funcs.items() if f['Ir'] and (name in hot or any(x in name for x in always))}
            edges={n:cb[n]-ca[n] for n in ca.keys()|cb.keys() if cb[n]>ca[n] and any(x in n for x in always)}
            rows[key+'/'+tag]=dict(case=case,oracle=results,totals=totals,owners=owners,edges=edges)
            with exe.open('rb') as stream:
                elf=ELFFile(stream);syms={}
                names={s.rsplit('/',1)[-1] for s in owners}|set(always)
                for symbol in elf.get_section_by_name('.symtab').iter_symbols():
                    name=symbol.name
                    if name not in names or symbol['st_info']['type']!='STT_FUNC' or not isinstance(symbol['st_shndx'],int):continue
                    sec=elf.get_section(symbol['st_shndx']);start=symbol['st_value']-sec['sh_addr'];size=symbol['st_size'];raw=sec.data()[start:start+size]
                    syms.setdefault(name,[]).append([symbol['st_value'],size,hashlib.sha256(raw).hexdigest()])
                shapes[key+'/'+tag]=dict(sha256=sha(exe),symbols=syms)
            save('counts',rows);save('layout',shapes)
    assert len(rows)==15
