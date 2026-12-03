from pathlib import Path
from collections import Counter,defaultdict
import hashlib,json,platform,re,shlex,subprocess as sp
from elftools.elf.elffile import ELFFile

def field(section,start,size,values):
    result=bytearray(section.data()[start:start+size])
    for offset,length in values:
        if start<=offset<start+size:result[offset-start:offset-start+length]=bytes(length)
    return result

def object_functions(path,names):
    found=[]
    with path.open('rb') as f:
        elf=ELFFile(f);rels=defaultdict(list)
        for section in elf.iter_sections():
            if section['sh_type'] not in ('SHT_RELA','SHT_REL'):continue
            for rel in section.iter_relocations():
                typ=rel['r_info_type'];length={1:8,2:4,4:4,9:4,10:4,11:4,41:4,42:4}.get(typ,0)
                rels[section['sh_info']].append((rel['r_offset'],length))
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            if sym.name not in names or sym['st_info']['type']!='STT_FUNC':continue
            idx=sym['st_shndx'];sec=elf.get_section(idx);start=sym['st_value'];length=sym['st_size']
            rs=[(r-start,n) for r,n in rels[idx] if start<=r<start+length]
            if any(n==0 for _,n in rs):continue
            found.append((sym.name,sec.name,start,length,bytes(field(sec,start,length,[])),rs))
    return found

def group(r,w,base,build,lib,ice,flags,save,m,cases):
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    src=json.loads((r/'source.json').read_bytes());ref=json.loads((r/'base-images.json').read_bytes())['x86_64'];exe=w/'runner'
    assert sha(exe)==ref['score_program'] and sha(lib)==ref['archive']
    obs=json.loads((r/'instruction-points.json').read_bytes());names=set(obs['functions']);windows={};sites={}
    with exe.open('rb') as f:
        elf=ELFFile(f)
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            name=sym.name
            if name not in names or sym['st_info']['type']!='STT_FUNC':continue
            sec=elf.get_section(sym['st_shndx']);ip=sym['st_value'];size=sym['st_size'];off=sec['sh_offset']+ip-sec['sh_addr']
            f.seek(off);windows[name,off]=(ip,f.read(size))
    for (fn,off),(ip,data) in windows.items():
        pcs=sorted({int(p,16) for rows in obs['points'].values() for p in rows.get(fn,{}) if off<=int(p,16)<off+len(data)})
        if not pcs:continue
        body=sp.check_output(['objdump','-dw','--start-address='+str(ip),'--stop-address='+str(ip+len(data)),exe],text=True)
        inst={int(a,16):op.strip() for a,op in re.findall(r'^\s*([a-f0-9]+):\s+(?:[a-f0-9]{2}\s+)+\s*(\S.*)$',body,re.M)}
        for pc in pcs:
            assert ip+pc-off in inst,(fn,hex(pc));sites[hex(pc)]=dict(fn=fn,start=off,offset=pc-off,asm=inst[ip+pc-off])
    commands=json.loads((build/'compile_commands.json').read_bytes());proof={};scrub=lambda b,rs: bytes(0 if any(k<=i<k+n for k,n in rs) else x for i,x in enumerate(b))
    for c in commands:
        source=Path(c['file'])
        if not source.name.startswith('X86') or source.suffix!='.c':continue
        cwd=Path(c['directory']);cmd=c.get('arguments') or shlex.split(c['command']);oi=cmd.index('-o')+1;original=cwd/cmd[oi]
        if not original.is_file():continue
        objects=object_functions(original,names)
        if not objects:continue
        debug=w/(source.name+'.debug.o');cmd=list(cmd);cmd[oi]=str(debug);cmd+=['-gline-tables-only','-gdwarf-4'];sp.run(cmd,cwd=cwd,check=True)
        rows=object_functions(debug,names)
        for name,section,start,length,raw,rs in objects:
            matches=[q for q in rows if q[0]==name and q[1]==section and q[3]==length and q[4]==raw and q[5]==rs]
            for (fn,off),(ip,linked) in windows.items():
                pcs=sorted((pc,x) for pc,x in sites.items() if x['fn']==fn and x['start']==off)
                if fn!=name or not pcs:continue
                if len(linked)!=length:continue
                linked_clean,raw_clean=scrub(linked,rs),scrub(raw,rs)
                exact=linked_clean==raw_clean
                opts=[q for q in rows if q[0]==name and q[1]==section]
                if len(opts)!=1:continue
                dbg=opts[0];ddata=dbg[4];matched=[];spans={}
                for pc,x in pcs:
                    at=x['offset']
                    for width in (80,56,40,32):
                        left=max(0,at-width//2);right=min(len(raw),left+width);left=max(0,right-width)
                        if left>at or at>=right or right-left<32:continue
                        if raw_clean[left:right]!=linked_clean[left:right]:continue
                        needle=raw[left:right];z=ddata.find(needle)
                        if z==-1 or raw.count(needle)!=1 or ddata.count(needle)!=1 or sum(b!=0 for b in needle)<12:continue
                        offset=z+(at-left)
                        matched.append((pc,x,dbg[2]+offset));spans[pc]=[left,right,z,hashlib.sha256(needle).hexdigest()]
                        break
                if not matched:continue
                args=['addr2line','-e',debug,'-j',section,*[hex(off_dbg) for pc,x,off_dbg in matched]]
                lines=sp.check_output(args,text=True).splitlines();assert len(lines)==len(matched)
                proof[fn+'/'+hex(off)]=dict(unit=source.name,section=section,size=length,debug_size=dbg[3],relocations=len(rs),full_link_match=exact,full_debug_match=ddata==raw,windows=spans)
                for (pc,x,_),line in zip(matched,lines):
                    loc=re.match(r'^(.*?):(\d+)',line)
                    if not loc or not int(loc[2]):continue
                    file=Path(loc[1]);lineno=int(loc[2])
                    if file.is_file() and base in file.resolve().parents:
                        linesrc=file.read_text(errors='replace').splitlines()
                        x.update(source=str(file.resolve().relative_to(base)),line=lineno,code=linesrc[lineno-1].strip())

    save('sites',sites);save('proof',proof)
    assert any(x['fn']=='tryOutput32' and 'line' in x for x in sites.values()),proof
    save('complete',dict(complete=True,source=src,isa=platform.machine(),program=sha(exe),archive=sha(lib),inputs=sha(r/'instruction-points.json'),matched=len(proof),sites=len(sites),lines=sum('line' in x for x in sites.values())))
