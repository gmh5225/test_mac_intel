"""Collect the actual format strings seen by SStream_concat before choosing a specialization."""
import hashlib, io, json, os, platform, subprocess as sp
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda f:json.loads(f.read_bytes())
    digest=lambda b:hashlib.sha256(b).hexdigest()
    targets=[];proof={};foreign={}
    for k,(mode,raw,index,bits) in cases.items():
        if mode:continue
        name=k.rsplit('/',1)[0]
        for syntax in ('intel','att'):
            for public in ('public','private'):
                for detail in (0,1):
                    key='/'.join((name,syntax,public,str(detail)))
                    targets.append((key,'x86',[raw,index,bits,str(detail),str(int(public=='private')),str(int(syntax=='att'))]))
    for sample in rd(r/'training.json'):
        arch=sample['arch'];deb=w/(arch+'.deb')
        sp.run(['curl','-fsSL','--retry','3','--max-time','120',sample['url'],'-o',deb],check=True)
        assert digest(deb.read_bytes())==sample['package_sha256']
        binary=deb_binary(deb,'ls');deb.unlink()
        sec=ELFFile(io.BytesIO(binary)).get_section_by_name('.text')
        text=sec.data();p=w/(arch+'-foreign.text');p.write_bytes(text)
        foreign[arch]=dict(binary=digest(binary),text=digest(text),address=sec['sh_addr'],bytes=len(text),package=sample['package_sha256'])
        for mode in (0,1,2):
            targets.append((arch+'/'+str(mode),'foreign',['aarch64' if arch=='arm64' else arch,p,str(mode),'1',str(sec['sh_addr'])]))
    assert foreign==rd(r/'fixture-reference.json') and len(targets)==87
    save('foreign-inputs',foreign)
    counts={};archives={};record_summary={}
    for stage in ('base','trace'):
        if stage=='trace':
            file=base/'SStream.c';src=file.read_text()
            call='ret = cs_vsnprintf(ss->buffer + ss->index, remaining + 1, fmt, ap);'
            assert src.count(call)==1
            file.write_text(src.replace(call,call+'\n\textern void cs_bench_note_format(const char *, int, size_t);\n\tcs_bench_note_format(fmt, ret, remaining);'))
            sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        archives[stage]=digest(lib.read_bytes())
        for name,file in [('x86','records.cpp'),('foreign','split-timing.cpp')]:
            sp.run(['clang++','-O2','-std=c++17','-I',base,'-I',base/'include',r/file,r/'observe.cpp',lib,*flags,'-o',w/name],check=True)
        for key,arch,args in targets:
            report=w/'format.tsv'
            report.unlink(missing_ok=True)
            content=sp.check_output([w/arch,*args],text=True,env=dict(os.environ,CS_BENCH_FORMATS=str(report)))
            head=list(map(int,content.splitlines()[0].split()))
            # Foreign output starts with two clock observations. Both drivers include record fingerprints.
            basis=content if arch=='x86' else ' '.join(map(str,head[2:]))
            proof_hash=digest(basis.encode())
            rows={}
            for line in report.read_text().splitlines():
                fmt,calls,nbytes,trunc,failed=line.split('\t');s=bytes.fromhex(fmt).decode('ascii')
                rows[s]=list(map(int,(calls,nbytes,trunc,failed)))
            if stage=='base':
                assert not rows
                proof[key]=proof_hash
                record_summary[key]=head if arch=='x86' else head[2:]
            else:
                assert proof[key]==proof_hash,key
                counts[key]=rows
    assert archives['trace']!=archives['base'] and counts and len(counts)==len(proof)
    save('counts',counts);save('summaries',record_summary);save('record-hashes',proof)
    save('complete',dict(complete=True,isa=platform.machine(),archives=archives,source=rd(r/'tree.json'),cases=len(proof)))
