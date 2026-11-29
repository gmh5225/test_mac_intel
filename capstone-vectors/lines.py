from collections import Counter
from pathlib import Path
import hashlib,json,re,shlex,shutil,subprocess as sp
from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

def verified_lines(r,w,hot,symbols,starts,locate,exe_name,save):
    build=w/'build';s=r.parent/'source';runner=w/'runner'
    config=json.loads((build/'compile_commands.json').read_bytes());lib,=build.rglob('libcapstone.a');archive=w/'lines.a';shutil.copy(lib,archive)
    units={'X86Vex32Output.c','X86Sse64Output.c','cs.c','X86Disassembler.c','X86DisassemblerDecoder.c','X86IntelInstPrinter.c'}
    def run(*args):sp.run(args,check=True)
    def out(*args):return sp.check_output(args,text=True)
    def sha(data):return hashlib.sha256(data).hexdigest()
    debug=w/'line-objects';debug.mkdir();provenance={};definition={}
    def object_code(path):
        result={}
        with path.open('rb')as f:
            e=ELFFile(f);sym=e.get_section_by_name('.symtab');idx={}
            for sec in e.iter_sections():
                if not isinstance(sec,RelocationSection):continue
                target=sec['sh_info'];tab=e.get_section(sec['sh_link']);row=[]
                for rel in sec.iter_relocations():
                    symref=tab.get_symbol(rel['r_info_sym']);ref=symref.name
                    if not ref and isinstance(symref['st_shndx'],int):ref=e.get_section(symref['st_shndx']).name
                    row.append((rel['r_offset'],rel['r_info_type'],ref,rel.entry.get('r_addend',0)))
                idx[target]=row
            for v in sym.iter_symbols():
                if v['st_info']['type']!='STT_FUNC' or not v['st_size']or not isinstance(v['st_shndx'],int):continue
                sec=e.get_section(v['st_shndx']);val=v['st_value'];size=v['st_size'];ins=sec.data()[val:val+size]
                fix=[(off-val,typ,ref,add)for off,typ,ref,add in idx.get(v['st_shndx'],[])if val<=off<val+size]
                result[v.name]=(sha(ins),size,sha(json.dumps(fix).encode()))
        return result
    ar_entries=out('ar','t',archive).splitlines()
    for c in config:
        f=Path(c['file'])
        if f.name not in units:continue
        args=shlex.split(c['command']);i=args.index('-o')+1;orig=Path(c['directory'])/args[i];obj=debug/orig.name;args[i]=str(obj);args.append('-gline-tables-only');sp.run(args,cwd=c['directory'],check=True)
        assert ar_entries.count(obj.name)==1 and sp.check_output(['ar','p',archive,obj.name])==orig.read_bytes()
        base=object_code(orig);with_lines=object_code(obj)
        for n,signature in base.items():
            if with_lines.get(n)==signature:definition.setdefault(n,[]).append(dict(source=f.name,body=signature))
        run('ar','rcs',archive,obj)
        provenance[f.name]=dict(machine_functions=len(base),exact=sum(v==with_lines.get(n)for n,v in base.items()),release=sha(orig.read_bytes()),debug=sha(obj.read_bytes()))
    assert set(provenance)==units
    dbg=w/'line-runner';run('clang++',w/'driver.o',archive,w/'adapter/target/release/libiced_compare.a','-lpthread','-lm','-ldl','-no-pie','-o',dbg)
    ds={};rs={}
    for path,table in [(dbg,ds),(runner,rs)]:
        for ln in out('nm','-Sn','--defined-only',path).splitlines():
            parts=ln.split(maxsplit=3)
            if len(parts)==4 and parts[2] in ('T','t') and int(parts[1],16):
                table.setdefault(parts[3],[]).append((int(parts[0],16),int(parts[1],16)))
    targets=['tryOutput64','tryOutput32','X86_writeSimpleDetail','cs_decode_full_insn','X86_getInstruction','decodeInstructionFull','X86_Intel_printInst','printInstruction']
    addresses={};verified={}
    for fn in targets:
        release=rs.get(fn,[]);other=ds.get(fn,[]);defs=definition.get(fn,[])
        if len(release)!=1 or len(other)!=1 or len(defs)!=1 or release[0][1]!=other[0][1] or defs[0]['body'][1]!=release[0][1]:continue
        verified[fn]=dict(release=release[0],debug=other[0],object=defs[0])
    assert 'tryOutput64' in rs and 'tryOutput32' in rs
    grouped={};line_stats={}
    for case,events in hot.items():
        for event,tags in events.items():
            for tag,counts in tags.items():
                if tag not in ('private','capstone'):continue
                key='/'.join((case,event,tag));samples={}
                for ip,n in counts.items():
                    fn=locate(ip,exe_name).partition('@')[0]
                    if fn not in verified:continue
                    obj=verified[fn];delta=ip-obj['release'][0];assert 0<=delta<obj['release'][1]
                    address=obj['debug'][0]+delta;addresses[address]=fn;samples[address]=n
                grouped[key]=samples
    valid=sorted(addresses);loc={}
    if valid:
        lines=sp.check_output(['addr2line','-e',dbg],input=''.join(hex(ip)+'\n'for ip in valid),text=True).splitlines();assert len(lines)==len(valid)
        examples=[];repo=s.resolve()
        for ip,z in zip(valid,lines):
            if len(examples)<24 and z not in examples:examples.append(z)
            line=re.match(r'^(.*?):(\d+)(?::\d+)?(?: \(discriminator.*)?$',z)
            if not line or not int(line[2]):continue
            file=Path(line[1])
            for candidate in ([file]if file.is_absolute()else[build/file,s/file]):
                path=candidate.resolve()
                if path.is_relative_to(repo) and path.is_file():
                    loc[ip]=dict(unit=str(path.relative_to(repo)),line=int(line[2]),function=addresses[ip]);break
        save('line-map-diagnostics',dict(first_locations=examples,linked_debug_sections=[v.split()[-1]for v in out('objdump','-h',dbg).splitlines()if '.debug_'in v],units=sorted(units),numerical=len(valid),resolved=len(loc)))
        counts={k:{hex(ip):n for ip,n in v.items()}for k,v in grouped.items()}
        save('sampled-line-addresses',dict(symbols=verified,pc=counts,locations={hex(ip):z for ip,z in zip(valid,lines)}))
        for key,samples in grouped.items():
            table=Counter()
            for address,n in samples.items():
                if address in loc:
                    row=loc[address];table[(row['function'],row['unit'],row['line'])]+=n
            line_stats[key]=dict(mapped=sum(table.values()),sampled=sum(samples.values()),top=[dict(function=fn,file=file,line=line,count=n,source=(s/file).read_text().splitlines()[line-1].strip())for (fn,file,line),n in table.most_common(36)])
    save('verified-lines',dict(objects=provenance,targets=targets,verified=verified,data=line_stats,visible=len(loc),sampled_sites=len(valid)))


    if valid:assert len(loc)>len(valid)//2,(len(loc),len(valid),examples)
