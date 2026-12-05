from pathlib import Path
from collections import defaultdict
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
import hashlib,io,json,os,re,subprocess as sp

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    sha=lambda b:hashlib.sha256(b).hexdigest()
    def get(*args):return sp.check_output(args,text=True).strip()
    def run(*args):sp.run(args,check=True)
    spec=rd(r/'source.json');ref=rd(r/'previous-inputs.json');inputs={};data={};domains={};stats={}
    for q in rd(r/'training.json'):
        arch=q['arch']
        if arch not in ('arm','arm64','riscv64','ppc64el') or arch in data:continue
        archive=w/(arch+'.deb');run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',q['url'],'-o',archive);assert sha(archive.read_bytes())==q['package_sha256']==ref[arch]['package']
        code=deb_binary(archive,'ls');sec=ELFFile(io.BytesIO(code)).get_section_by_name('.text');buf=sec.data();assert sha(buf)==ref[arch]['text'] and sha(code)==ref[arch]['binary']
        target=w/(arch+'.text');target.write_bytes(buf);data[arch]=('aarch64' if arch=='arm64' else arch,target,sec['sh_addr']);inputs[arch]=sha(buf);archive.unlink()
    for name in ('putty-32-0.85','putty-64-0.85','jpeg-avx2-i386','libmvec-amd64'):
        _,f,index,bits=cases[name+'/0'];addr,={int(line.split()[2])-int(line.split()[0]) for line in index.read_text().splitlines()};data[name]=('i386' if bits=='32' else 'amd64',f,addr);inputs[name]=sha(f.read_bytes())
    assert len(data)==8
    f=w/'public-cost.cpp';s=(r/'public-only.cpp').read_text();a='  for (unsigned rep';assert s.count(a)==1;s=s.replace('#include <chrono>','#include <chrono>\n#include <valgrind/callgrind.h>').replace(a,'  CALLGRIND_ZERO_STATS;\n'+a);a='  const uint64_t cpu_ns';s=s.replace(a,'  CALLGRIND_DUMP_STATS_AT("public record interval");\n'+a);f.write_text(s)
    for tag,v in spec.items():
        patch=r/(tag+'.patch');assert sha(patch.read_bytes())==v['sha256'] and get('git','-C',base,'write-tree')==v['from_tree'];run('git','-C',base,'apply','--index',patch);assert get('git','-C',base,'write-tree')==v['tree']
        run('cmake','--build',build,'--parallel','4','--target','capstone_static');exe=w/'public-cost';run('clang++','-O3','-std=c++17','-I',base/'include',f,lib,*flags,'-o',exe)
        assembly={}
        for label in ['cs_disasm_iter','decodeScanResultFallback','decodeI386OrGenericScan','tryI386Vex2Scan','decodeScanResultGeneric','decodeGenericScan','PPC_getInstruction','PPC_LLVM_getInstruction','PPC_LLVM_printInstruction','RISCV_getInstruction','cs_decode_full_insn']:
            symbols=[line.split() for line in get('nm','-S','--defined-only',exe).splitlines() if line.split() and line.split()[-1].split('.')[0]==label]
            for word,size,kind,name in symbols:
                text=get('objdump','--no-show-raw-insn','-d','--disassemble='+name,exe)
                ops=[line.strip() for line in text.splitlines() if re.match(r'^\s*[0-9a-f]+:\s+\S',line)]
                assert ops
                assembly[name]=dict(address=int(word,16),bytes=int(size,16),operations=ops)
        assert 'cs_disasm_iter' in assembly
        save('assembly-'+tag,assembly)
        for key,(arch,path,address) in data.items():
            modes=(0,1) if key in ('arm','ppc64el') else (0,)
            for mode in modes:
                desc=key+'/'+str(mode);args=[exe,arch,path,str(mode),'1',str(address)];native=list(map(int,get(*args).split()))
                dump=w/'route-cost';log=w/'valgrind.log';actual=list(map(int,get('valgrind','--quiet','--tool=callgrind','--instr-atstart=yes','--callgrind-out-file='+str(dump),'--log-file='+str(log),*args).split()))
                assert len(actual)==6 and actual[2:]==native[2:];domains.setdefault(desc,actual[2:]);assert domains[desc]==actual[2:]
                pf,=[a for a in w.glob('route-cost.*') if 'public record interval' in a.read_text()[:4000]];lines=pf.read_text().splitlines()
                total=int(next(line.split()[1] for line in lines if line.startswith('totals:')));cost=defaultdict(int);names={};cur=callee='';calls=defaultdict(int);arc=False;pos=1
                for line in lines:
                    if line.startswith('positions:'):pos=len(line.split())-1
                    if line.startswith(('fn=','cfn=')):
                        n=line.split('=',1)[1];m1=re.fullmatch(r'\((\d+)\)(?: (.+))?',n)
                        if m1:
                            n=m1[1]
                            if m1[2]:names[n]=m1[2]
                        if line.startswith('fn='):cur=n
                        else:callee=n
                    elif line.startswith('calls='):
                        calls[callee]+=int(line[6:].split()[0]);arc=True
                    elif line.startswith(('jump=','jcnd=')):arc=True
                    elif re.match(r'^[0-9*+-]',line):
                        cells=line.split()
                        if not arc and len(cells)>pos:cost[cur]+=int(cells[pos])
                        arc=False
                assert sum(cost.values())==total>0
                selected=sorted(([n,names.get(k,k).replace(str(w),'<build>')] for k,n in cost.items()),reverse=True)
                selector_calls={names.get(k,k):c for k,c in calls.items() if any(x in names.get(k,k) for x in ('decodeI386OrGenericScan','tryI386Vex2Scan','decodeScanResultGeneric','decodeScanResultFallback','decodeGenericScan'))}
                stats[desc+'/'+tag]=dict(selector_calls=selector_calls,guest=total,per_record=round(total/(actual[2]+actual[3]),3),top=selected[:25],routes={name:n for n,name in selected if name in ('cs_disasm_iter','cs_decode_full_insn','X86_decodeSelectedFormat','X86_readPackedScanRecord')})
                save('profile',stats);dump.unlink();pf.unlink()
    assert len(stats)==30
    save('complete',dict(complete=True,source=spec,inputs=inputs,domains=domains))
