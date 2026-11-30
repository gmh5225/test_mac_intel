"""Count exclusive events inside the same release benchmark loop and attach exact matching decoder line records."""
from collections import Counter,defaultdict
from pathlib import Path
import hashlib,json,re,shlex,subprocess as sp
from elftools.elf.elffile import ELFFile

def symbols(path):
    out=defaultdict(list)
    with path.open('rb')as f:
        elf=ELFFile(f);tab=elf.get_section_by_name('.symtab')
        load=min((s['p_vaddr'] for s in elf.iter_segments()if s['p_type']=='PT_LOAD'),default=0)
        secdata={}
        for sym in tab.iter_symbols():
            if sym['st_info']['type']!='STT_FUNC' or not isinstance(sym['st_shndx'],int)or sym['st_size']==0:continue
            idx=sym['st_shndx'];sec=elf.get_section(idx)
            if idx not in secdata:secdata[idx]=sec.data()
            start=sym['st_value']-sec['sh_addr'];n=sym['st_size']
            out[sym.name].append((sec.name,sym['st_value'],n,hashlib.sha256(secdata[idx][start:start+n]).hexdigest()))
    return out,load

def source_maps(build,work,program,save):
    exe,bias=symbols(program);maps=defaultdict(list);proof={}
    for row in json.loads((build/'compile_commands.json').read_text()):
        src=Path(row['file']);name=src.name
        if name not in ('cs.c','SStream.c','MCInst.c','X86DisassemblerDecoder.c','X86Disassembler.c','X86Mapping.c','X86IntelInstPrinter.c','X86Vex32Output.c','X86Sse64Output.c','X86VectorFallback64.c','X86VectorOutput.c','X86Vex3MemoryOutput.c','X86VexRegisterImmediate.c'):continue
        parts=shlex.split(row['command']);key=parts.index('-o')+1;original=Path(row['directory'])/parts[key];debug=work/'lines.o';parts[key]=str(debug)
        sp.run([*parts,'-gline-tables-only'],cwd=row['directory'],check=True)
        orig,_=symbols(original);dbg,_=symbols(debug)
        text=sp.check_output(['objdump','-d','-l','--no-show-raw-insn',debug],text=True);section=fn=None;loc=None;positions={}
        for line in text.splitlines():
            if line.startswith('Disassembly of section '):section=line.split()[-1].rstrip(':');fn=None
            elif match:=re.match(r'\s*([0-9a-f]+) <(.+)>:',line):
                fn=match[2];loc=None;positions[(section,fn)]={}
            elif match:=re.search(r'(/\S+?\.(?:c|h|inc)):(\d+)',line):
                file=Path(match[1]);loc=((str(file).split('/arch/',1)[-1] if '/arch/'in str(file) else file.name),int(match[2]))
            elif fn and loc and (match:=re.match(r'^\s*([0-9a-f]+):',line)):positions[section,fn][int(match[1],16)]=loc
        valid=[]
        for fn,ls in orig.items():
            if len(ls)!=1 or dbg.get(fn)!=ls:continue
            section,at,n,digest=ls[0]; targets=[v[1]for v in exe.get(fn,())if v[2]==n]
            if len(targets)!=1:continue
            delta={pc-at:v for pc,v in positions.get((section,fn),{}).items()if at<=pc<at+n}
            if delta:maps[fn].append((targets[0],n,delta));valid.append([fn,n,digest])
        proof[name]=dict(original_functions=len(orig),matched=valid)
        debug.unlink()
    save('source-maps',proof)
    return maps,bias

def costs(output,maps,bias):
    self_ir=Counter();calls=Counter();events=Counter();lines=Counter();edges=Counter();next_edge=None;fn=callee='';positions=[];fields=[];total=None
    for line in output.read_text().splitlines():
        if line.startswith('positions:'):positions=line.split()[1:]
        elif line.startswith('events:'):fields=line.split()[1:]
        elif line.startswith('fn='):fn=line[3:]
        elif line.startswith('cfn='):callee=line[4:]
        elif line.startswith('calls='):
            calls[callee]+=int(line[6:].split()[0]);next_edge=callee
        elif line.startswith('totals:'):total=int(line.split()[1])
        elif line and line[0].isdigit():
            v=line.split();counts=[int(x)for x in v[len(positions):]];pc=int(v[positions.index('instr')],0)
            if next_edge is not None:
                if counts:edges[fn+' -> '+next_edge]+=counts[0]
                next_edge=None;continue
            if not counts:continue
            for name,x in zip(fields,counts):events[name]+=x
            ir=counts[0];self_ir[fn]+=ir
            for start,size,locations in maps.get(fn,()):
                offset=pc-start if start<=pc<start+size else pc+bias-start
                if offset in locations:
                    path,n=locations[offset];lines[(fn,path,n)]+=ir;break
    assert fields and fields[0]=='Ir' and (total is None or total==events['Ir']),(fields,total,events['Ir'])
    return dict(events=dict(events),functions=dict(self_ir.most_common(80)),calls=dict(calls.most_common(80)),edges=dict(edges.most_common(35)),
                lines=[[*k,v]for k,v in lines.most_common(75)],mapped_ir=sum(lines.values()))

def profile_work(program,index,data,bits,mode,engine,work,maps,bias,rows,spans):
    reps=2;args=[str(program),engine,str(mode),str(reps),str(data),str(index),str(bits)]
    native=list(map(int,sp.check_output(args,text=True).split()))[2:]
    assert native[0]==rows*reps and native[1]==0
    target=work/'one.callgrind';log=work/'callgrind.log'
    names=['_ZZ4mainENK3$_0clEj','*main*operator()*']
    for pattern in names:
        cmd=['valgrind','--tool=callgrind','--cache-sim=yes','--branch-sim=yes','--dump-instr=yes','--collect-jumps=no','--collect-atstart=no','--toggle-collect='+pattern,'--compress-strings=no','--compress-pos=no','--demangle='+('no'if pattern==names[0]else'yes'),'--log-file='+str(log),'--callgrind-out-file='+str(target),*args]
        p=sp.run(cmd,capture_output=True,text=True)
        if p.returncode:raise RuntimeError((p.returncode,p.stderr[-2000:],log.read_text()[-2000:]))
        observed=list(map(int,p.stdout.split()))[2:];assert native==observed
        cost=costs(target,maps,bias);target.unlink();log.unlink()
        if cost['events'].get('Ir',0)>rows:break
    assert cost['events'].get('Ir',0)>rows and any('main' in name for name in cost['functions']),(pattern,cost)
    # One warm pass and two timed passes all go through the same checked outer loop.
    return dict(**cost,observed=native,records=rows*(1+reps),spans=spans*(1+reps),toggle=pattern)

