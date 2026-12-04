from collections import Counter,defaultdict
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram
import hashlib,json,math,os,platform,random,shutil,statistics,subprocess as sp

def inspect(exe):
    with exe.open('rb') as f:
        elf=ELFFile(f);assert elf['e_type']=='ET_EXEC'
        end=max(seg['p_vaddr']+seg['p_memsz'] for seg in elf.iter_segments() if seg['p_type']=='PT_LOAD')
        sections={s.name:[s['sh_addr'],s['sh_size'],s['sh_addralign']] for s in elf.iter_sections() if s['sh_flags']&2}
        syms=defaultdict(list)
        for s in elf.get_section_by_name('.symtab').iter_symbols():
            if not isinstance(s['st_shndx'],int) or not s['st_size'] or s['st_info']['type'] not in ('STT_OBJECT','STT_FUNC'):continue
            sec=elf.get_section(s['st_shndx'])
            if not sec['sh_flags']&2:continue
            syms[(sec.name,s.name)].append((s['st_value'],s['st_size']))
        syms={k:sorted(z) for k,z in syms.items()}
    return end,sections,syms

def interventions(r,w,lib,ice_lib,flags,save,cases):
    host=platform.machine()
    plans=[('att', 'capstone', 'cpython-pe32', 1), ('att', 'capstone', 'cpython-pe32', 2), ('att', 'capstone', 'libssl3t64-i386', 1), ('att', 'capstone', 'putty-32-0.85', 1), ('att', 'capstone', 'putty-complete', 1), ('att', 'capstone', 'sqlite-pe32', 1), ('att', 'private', 'cpython-pe32', 1), ('score', 'capstone', 'libmvec-amd64', 1), ('score', 'capstone', 'sqlite-pe32', 1), ('att', 'private', 'putty-32-0.85', 2)]
    dig=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    controls={};targets={}
    for stem,obj in [('score','driver.o'),('att','att.o')]:
        y=w/(stem+'-base');base_end,base,mapping=inspect(y)
        high=(base_end+65535)//65536*65536
        new=w/(stem+'-relocated')
        sp.run(['clang++',w/obj,lib,ice_lib,*flags,'-Wl,--section-start=.cs_x86_linked_record='+hex(high),'-Wl,--section-start=.cs_x86_linked_record32='+hex(high+65536),'-o',new],check=True)
        shutil.copyfile(new,w/(new.name+'-copy'));report={}
        for tag in ('base','records','relocated'):
            exe=w/(stem+'-'+tag);_,sections,syms=inspect(exe)
            if tag=='relocated':assert sections['.cs_x86_linked_record'][0]==high and sections['.cs_x86_linked_record32'][0]==high+65536 and high>=base_end
            if tag=='base': assert not {'.cs_x86_linked_record','.cs_x86_linked_record32'} & sections.keys()
            shifts=defaultdict(Counter);hot={}
            for (section,name),before in mapping.items():
                after=syms.get((section,name),[])
                if len(before)!=len(after):continue
                for j,((a,n),(b,m)) in enumerate(zip(before,after)):
                    shifts[section][b-a]+=1
                    if name in ('tryOutput64','tryOutput32','X86_disasmIterText','X86_reg_access','X86_getInstruction','readOperands','cs_decode_full_insn','readModRM','printOperand','X86_Intel_printInst','X86_ATT_printInst','X86_decodeRegisterFallback32','x86_simple_outputs','x86_amd64_modrm_plans','AArch64_printInst','X86_ATT_appendRegister','cs_disasm_iter','X86_decodeLinkedRecord','X86_decodeLinkedRecord32'):
                        hot[name+'/'+str(j)]=[hex(a),b-a,n,m-n]
            report[tag]=dict(image=dig(exe),sections=sections,symbol_offsets={k:dict(v) for k,v in shifts.items()},hot=hot)
        controls[stem]=report;save('layout',controls);targets[stem]=FixedProgram(w,stem,save,stages=('base','records','relocated'))
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))});rows={}
    for stem,engine,name,mode in plans:
        _,data,idx,bits=cases[name+'/0'];tags=['base','base-copy','records','records-copy','relocated','relocated-copy']
        def read(tag,n):
            return list(map(int,sp.check_output(['setarch',host,'-R',targets[stem].select(tag),engine,str(mode),str(n),data,idx,bits],text=True).split()))
        one=[read(t,1) for t in tags];assert all(v[2:]==one[0][2:] for v in one)
        reps=max(1,math.ceil(18000000/min(v[0] for v in one)));expected=read('base',reps)[2:];blocks=[]
        rng=random.Random(os.environ['GITHUB_RUN_ID']+os.environ['RUNNER_NAME']+name+str(mode))
        for _ in range(21):
            rng.shuffle(tags);block={}
            for t in tags+tags[::-1]:
                z=read(t,reps);assert z[2:]==expected and min(z[:2])>0
                v=block.setdefault(t,[0,0]);v[0]+=z[0];v[1]+=z[1]
            blocks.append(block)
        key='/'.join((stem,engine,name,str(mode)));rows[key]=dict(reps=reps,expected=expected,blocks=blocks);save('paired-layout',rows)
