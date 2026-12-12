import hashlib
import json
import subprocess as sp

from openblas import prepare as openblas
from vlc import cases as vlc_cases
from paired import attribute


def group(r, w, base, build, lib, ice, flags, save, config, cases):
    run = lambda *args: sp.run(args, check=True)
    get = lambda *args: sp.check_output(args, text=True).strip()
    read = lambda path: json.loads(path.read_bytes())
    src = read(r / "source.json")
    assert get("git", "-C", base, "write-tree") == src["base"]["tree"]
    save("cpu", read_json(get("lscpu", "--json")))
    blas, blas_meta = openblas(w, read(r / "openblas.json"))
    vlc, vlc_meta = vlc_cases(w, read(r / "vlc.json"))
    save("inputs", dict(openblas=blas_meta, vlc=vlc_meta))
    patch=r/'entry.patch'
    assert hashlib.sha256(patch.read_bytes()).hexdigest()==src['entry']['sha256']
    run('git','-C',base,'apply','--index',patch)
    assert get('git','-C',base,'write-tree')==src['entry']['tree']
    f=base/'cs.c'
    original=f.read_text()
    pivot='if (handle->arch == CS_ARCH_X86 && (!batch ||'
    assert original.count(pivot)==1
    f.write_text(original.replace(pivot,'if (handle->arch == CS_ARCH_X86) { fprintf(stderr,"MISS "); for (size_t ii=0;ii<*insn_size;ii++) fprintf(stderr,"%02x",code[ii]); fprintf(stderr," %s %s\\n",insn->mnemonic,insn->op_str); }\n\t'+pivot))
    run("cmake", "-S", build.parent / "project", "-B", build, "-DCMAKE_C_FLAGS=-gline-tables-only")
    run("cmake", "--build", build, "--target", "capstone_static",
        "capstone_x86_printer_access", "--parallel", "4")
    archive, = build.rglob("libcapstone_x86_printer_access.a")
    wrap = ["-Wl,--wrap=" + name for name in ("X86_get_op_access", "X86_option",
            "X86_postprinter", "X86_scanNativeBatch", "X86_decodeRegisterFallback32",
            "X86_decodeATT32VectorMiss", "X86_getInstructionAfterExtensions", "X86_get_insn_id", "cs_option")]
    linker = [archive, *wrap, "-Wl,-T," + str(base / "arch/X86/X86PrinterAccess.ld")]
    driver_flags = ["clang++", "-O3", "-DNDEBUG", "-std=c++17", "-DFIRST_BYTE", "-I", base, "-I", base / "include"]
    from collections import Counter
    exe=w/'intel'
    run(*driver_flags, r/'intel-driver.cpp',lib,*flags,*linker,'-o',exe)
    data={}
    targets=vlc|blas
    targets.update({k:cases[k+'/0'][1:]for k in ('libmvec-amd64','putty-complete','putty-64-0.85','putty-32-0.85')})
    for name in ('libmvec-amd64','putty-complete','putty-64-0.85','putty-32-0.85','vlc-x264-sse2','vlc-avcodec-avx2','openblas-i386-nehalem','openblas-i386-core2'):
        infile,index,bits=targets[name]
        for mode in ("1","2"):
            res=sp.run([exe,"capstone",mode,"1",infile,index,bits],text=True,capture_output=True,check=True)
            counts=Counter()
            examples={}
            for line in res.stderr.splitlines():
                if not line.startswith("MISS "): continue
                _,raw,mn,*ops=line.split()
                buf=bytes.fromhex(raw)
                i=0
                while i+1<len(buf) and (buf[i] in (0x66,0xf2,0xf3,0x67,0x2e,0x64,0x65,0xf0) or (bits=='64' and 0x40<=buf[i]<=0x4f)):i+=1
                code=buf[i:i+(2 if buf[i]==15 else 1)].hex()
                key=' '.join((mn,code,('mem' if '[' in line else 'reg'),str(len(buf))))
                counts[key]+=1
                examples.setdefault(key,raw+' '+line.split(' ',2)[2])
            total=int(res.stdout.strip().split()[2]);assert sum(counts.values())%2==0
            data[name+'/'+mode]=dict(total=total,miss=sum(counts.values())//2,forms=[[k,v//2,examples[k]] for k,v in counts.most_common(120)])
    f.write_text(original)
    save('mix',data)
    save('complete',dict(complete=True,source=src,diagnostic=True))
def read_json(text):return json.loads(text)
