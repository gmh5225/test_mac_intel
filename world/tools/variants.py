"""Single-object crossovers, same client and archive order. Not for distribution."""
from pathlib import Path
import shlex
import shutil
import subprocess as sp

build = Path("build")
src = Path("capstone-word")
asm = Path("evidence")
cmds = sp.check_output(["ninja", "-C", "build/word", "-t", "commands", "capstone_static"], text=True).splitlines()


def compile_one(name, path, data, header=None):
    folder = build / name
    folder.mkdir(exist_ok=True)
    cmd = next(shlex.split(line) for line in cmds if line.endswith("/" + path))
    trial = folder / Path(path).name
    trial.write_text(data)
    if header:
        (folder / "X86WordDecode.h").write_text(header)
    obj = folder / (trial.name + ".o")
    sp.run(cmd[:cmd.index("-MD")] + ["-I" + str((src / path).parent), "-I" + str(src),
           "-c", trial, "-o", obj], check=True)
    return obj


def archive(name):
    return build / name / "capstone/libcapstone.a"


def get(lib, obj):
    return sp.check_output(["ar", "p", archive(lib), obj])


def link(name, objects=(), parent="word"):
    lib = archive(name)
    if objects:
        lib.parent.mkdir(exist_ok=True, parents=True)
        shutil.copyfile(archive(parent), lib)
        sp.run(["ar", "rsD", lib, *objects], check=True)
        for obj in objects:
            assert get(name, obj.name) == obj.read_bytes()
        lib_list = lambda k: sp.check_output(["ar", "t", archive(k)])
        assert lib_list(name) == lib_list(parent)
    out = build / ("world-" + name)
    root = build / "word"
    line = sp.check_output(["ninja", "-C", root, "-t", "commands", "world"], text=True).splitlines()[-1]
    command = shlex.split(line)
    command = command[command.index("&&") + 1:]
    command = command[:command.index("&&")]
    assert "capstone/libcapstone.a" in command
    command[command.index("capstone/libcapstone.a")] = str(lib.resolve())
    command[command.index("-o") + 1] = str(out.resolve())
    sp.run(command, cwd=root, check=True)
    if name in ("word", "old"):
        assert out.read_bytes() == (build / name / "world").read_bytes()
    with (asm / (name + ".txt")).open("w") as f:
        for line in sp.check_output(["nm", "-nS", out], text=True).splitlines():
            if any(k in line for k in ("cs_disasm_iter", "_next", "cs_decode_full", "_getInstruction", "_printer")):
                print(line, file=f)
    if objects:
        lib.unlink()

link("word")
arch = "arch/X86/X86WordDecoder.c"

import re
def project(p,name):
 s=p.split('} x86_scan64 = {')[1].split('/* ids */')[0]
 v=[int(k)for k in re.findall(r'\d+',s)]
 assert len(v)==17*512
 if 'fold' in name or 'join' in name or 'pext' in name:
    assert max((a>>3)&15 for a in v)<15
    v=v[:512]+[a+8 if a else a for a in v[512:]]
 if 'pext' in name:
    v=v[:512]+[v[(j+1)*512+i]for i in range(512)for j in range(16)]
 if 'light' in name or 'guard' in name or 'tail' in name:
    assert max(v)>>16 < 16384
    assert all(((t>>8)&255) in (0,255) for t in v)
    if 'light' in name:
        v=[(t>>8&255)|(t&127)<<8|(t&0xffff0000)for t in v]
    if 'guard' in name:
        v=[(t&0xffff0000)|((t&127)<<1)|(1 if t&0xff00 else 0) for t in v]
    if 'tail' in name:
        v=[(t&0xffff0000)|((t>>8)&255)|((t>>3)&15)<<8|(t&7)<<12 for t in v]
 if 'skip' in name:
    assert all(v[i]==v[i+512]for i in range(512))
    v=v[:512]+v[1024:]
    p=p.replace('primary[8704]','primary[8192]')
 return p.replace(s,'\n/* primary */\n{\n'+', '.join(map(str,v))+'\n},\n')
def trial(c,h,name):
 if 'bzhi' in name:
    c=c.replace('(__mmask16)((1u << size) - 1)','(__mmask16)_bzhi_u32(0xffffu, size)')
    assert '_bzhi_u32' in c
 if 'early' in name:
    i=h.index('x86_write_header(insn, id, where, length, at, masked)')
    j=h.index('handle->errnum',i)
    k=h.index('return true;',j)
    h=h[:i]+h[j:k]+h[i:j]+h[k:]
 if 'fold' in name or 'join' in name or 'pext' in name:
    h=h.replace('1 + ((b >> 3) & 15) + (b & tail_b)', '((b >> 3) & 15) + (b & tail_b)').replace('length = rex + ((plan >> 3) & 15) +','length = ((plan >> 3) & 15) +')
    assert 'rex + ((plan' not in h
 if 'skip' in name:
    h=h.replace('((first & 15) + 1) * 512','(first & 15) * 512')
 if 'guard' in name or 'tail' in name or 'light' in name:
    assert 'join' not in name
    h=h.replace('#if X86_WIDE && defined(X86_SVE_SCAN)\n\t\tif (split_map)','#if 0\n\t\tif (split_map)')
    old='length = ((plan >> 3) & 15) + (plan & tail);'
    row='id = ids[(plan >> 16) + ((plan >> 8) & modrm & 255)];'
    assert old in h and row in h and 'fold' in name
    choose='(plan>>16) + (plan & modrm & 255)'
    l='((plan>>11)&15)+((plan>>8)&tail)'
    if 'tail' in name:l='((plan>>8)&15)+((plan>>12)&tail)'
    if 'guard' in name:
        choose='(plan & 1) ? (plan>>16) + (modrm & 255) : (plan>>16)'
        l='((plan>>4)&15)+((plan>>1)&tail)'
    h=h.replace(old,'if(X86_WIDE) length='+l+';else '+old)
    h=h.replace(row, 'if(X86_WIDE)id=ids['+choose+'];else '+row)
 if 'join' in name or 'pext' in name:
    start=h.index('const unsigned base =',h.index('/* On SSE2 hosts selecting'))
    end=h.index('const uint32_t tail = lengths',start)
    orig=h[start:end]
    index='((first & 15)+1)*512 + ((first>>8)&255)'
    esc='((first & 15)+1)*512 + 256 + ((first>>16)&255)'
    if 'pext' in name:
        index='512+((first&0xff0f)>>4 & 4080)+(first&15)'
        esc='512+4096+((first>>16&255)*16)+(first&15)'
    h=h[:start]+'''uint32_t plan, modrm;
        if(X86_WIDE) {
            unsigned key = WORD_CHOICE(rex)?('''+index+'''):(first&255);
            if(WORD_UNLIKELY(escaped)){
                 key = WORD_CHOICE(rex)?('''+esc+'''):256+(first>>8&255);
                 modrm = (uint32_t)(bytes>>16);
            }else modrm=(uint32_t)(bytes>>8);
            plan=plans[key];
        } else {
    '''+orig.replace('uint32_t plan, modrm;','')+'}\n'+h[end:]
 if 'direct' in name:
    row='id = ids[(plan >> 16) + ((plan >> 8) & modrm & 255)];'
    h=h.replace(row,'if(X86_WIDE && !(plan&0xff00)) id=plan>>16; else '+row)
 return c,h

labels=['control', 'bzhi', 'early', 'earlybzhi', 'direct', 'skip', 'fold', 'foldlight', 'foldguard', 'foldtail', 'join', 'pext', 'joinbzhi', 'joinearly']
folder=src/'arch/X86'
p=(folder/'X86GenWordScan.inc').read_text()
c=(src/arch).read_text()
h=(folder/'X86WordDecode.h').read_text()
for name in labels:
    trialpath=build/name
    trialpath.mkdir(exist_ok=True)
    (trialpath/'X86GenWordScan.inc').write_text(project(p,name) if any(a in name for a in ('skip','fold','join','pext')) else p)
    data,header=trial(c,h,name)
    obj=compile_one(name,arch,data,header)
    link(name,[obj])
    if name=='control':assert (build/'world-control').read_bytes()==(build/'world-word').read_bytes()
    with (asm/(name+'.asm')).open('wb')as f:
        sp.run(['llvm-objdump-18','-dr','--no-show-raw-insn',obj],stdout=f,check=True)
