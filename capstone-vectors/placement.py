"""Relink the original AT&T executable with inert section tails to isolate the PE32 layout effect."""
from pathlib import Path
import hashlib,math,os,platform,random,shutil,statistics,subprocess as sp
from elftools.elf.elffile import ELFFile
from writer_layout import capture
from fixed_program import FixedProgram

def relevant(path):
    names={'tryOutput32','X86_disasmIter32','X86_decodeOutputMiss32','cs_decode_full_insn','X86_ATT_printInst','X86_getInstruction','X86_writeVexOutputMiss','X86_writeVexIndexedTransfer'}
    with path.open('rb') as file:
        elf=ELFFile(file)
        sections={s.name:[s['sh_addr'],s['sh_size']]for s in elf.iter_sections()if s['sh_flags']&2}
        funcs={}
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            if sym.name not in names or sym['st_info']['type']!='STT_FUNC':continue
            s=elf.get_section(sym['st_shndx']);off=sym['st_value']-s['sh_addr'];data=s.data()[off:off+sym['st_size']]
            funcs[sym.name]=[sym['st_value'],sym['st_size'],hashlib.sha256(data).hexdigest()]
    return dict(sections=sections,functions=funcs)

def compare(w,ice,flags,save,cases):
    targets=('base','code','data','both','address','member')
    text='.cs_x86_vex3_memory_text';ro='.cs_x86_vex3_memory_rodata'
    layouts={st:relevant(w/('att-'+st))for st in ('base','address','member')}
    a,b=[layouts[x]['sections']for x in ('address','base')]
    delta={k:a[k][1]-b[k][1]for k in (text,ro)}
    assert delta=={text:1795,ro:240},delta
    for st in targets:
        out=w/('controlled-'+st)
        if st in layouts:shutil.copyfile(w/('att-'+st),out)
        else:
            content=''
            for section,mask,field in [(text,'ax','code'),(ro,'a','data')]:
                if st not in (field,'both'):continue
                content+='.section '+section+',"'+mask+'",@progbits\n.zero '+str(delta[section])+'\n'
            # The extra object occupies only the tail of an existing input section.
            (w/'extent.s').write_text(content+'.section .note.GNU-stack,"",@progbits\n')
            sp.run(['clang','-c',w/'extent.s','-o',w/'extent.o'],check=True)
            sp.run(['clang++',w/'att.o',w/'shipping-transfer.a',ice,*flags,w/'extent.o','-o',out],check=True)
            layouts[st]=relevant(out)
        shutil.copyfile(out,w/('controlled-'+st+'-copy'))
    hot=('tryOutput32','X86_disasmIter32','X86_decodeOutputMiss32','X86_ATT_printInst','X86_getInstruction','cs_decode_full_insn')
    controls={st:{k:layouts[st]['functions'].get(k)==layouts['address']['functions'].get(k)
                  for k in hot if k in layouts['address']['functions'] or k in layouts[st]['functions']}
              for st in ('base','code','data','both','member')}
    assert 'X86_disasmIter32' in controls['both']
    save('placement-layout',dict(delta=delta,layouts=layouts,match=controls))
    fixed=FixedProgram(w,'controlled',save,targets)
    mode,blob,index,bits=cases['putty-32-0.85/1']
    assert int(bits)==32 and int(mode)==1
    labels=[st+copy for st in targets for copy in ('','-copy')]
    def run(k,n):
        s=sp.check_output(['setarch',platform.machine(),'-R',fixed.select(k),'private','1',str(n),blob,index,str(bits)],text=True)
        return list(map(int,s.split()))
    first={k:run(k,1)for k in labels};assert len({tuple(v[2:]) for v in first.values()})==1
    reps=max(1,math.ceil(18e6/min(v[0]for v in first.values())));expected=run('base',reps)[2:]
    blocks=[];rand=random.Random('PuTTY 32 AT&T layout '+os.environ['GITHUB_RUN_ID']+platform.node())
    for _ in range(35):
        rand.shuffle(labels);block={}
        for k in labels+labels[::-1]:
            v=run(k,reps);assert v[2:]==expected
            pair=block.setdefault(k,[0,0]);pair[0]+=v[0];pair[1]+=v[1]
        blocks.append(block)
    pairs={}
    for low,high in [('base','address'),('base','member'),('base','code'),('base','data'),('base','both'),('both','address'),('code','both'),('data','both')]:
        intervals=[]
        for suf in ('','-copy'):
            for end in ('','-copy'):
                for col in (0,1):
                    values=sorted(row[low+suf][col]/row[high+end][col]for row in blocks)
                    intervals.append([statistics.median(values), values[11],values[-12]])
        pairs[high+'/'+low]=dict(cpu=statistics.median(v[0]for v in intervals[::2]),intervals=intervals,direction=int(all(v[1]>1 for v in intervals))-int(all(v[2]<1 for v in intervals)))
    save('placement-timings',dict(blocks=blocks,reps=reps,records=expected,comparisons=pairs))

