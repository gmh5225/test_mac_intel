"""Measure actual secondary-writer successes in a separate binary after capturing the four timed images."""
import subprocess as sp
def count(base,build,lib,src,w,inputs,save):
    p=base/'arch/X86/X86Sse64Output.c';s=p.read_text()
    k='static bool writeExtraOutput64(';assert s.count(k)==1
    s=s.replace(k,'unsigned long long measured_memory_immediates[256];\n\n'+k)
    a=s.index('\t\treturn writeMemoryImmediate64(');b=s.index(');',a)+2
    x=s[a:b].replace('return writeMemoryImmediate64(','if (writeMemoryImmediate64(')[:-1]+') {\n\t\t\t++measured_memory_immediates[primary];\n\t\t\treturn true;\n\t\t}\n\t\treturn false;'
    p.write_text(s[:a]+x+s[b:])
    sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    exe=w/'count';sp.run(['clang++','-O2','-std=c++17','-I',base/'include',src/'count.cpp',lib,'-o',exe],check=True)
    counted={n:list(map(int,sp.check_output([exe,f,rg]).split())) for n,(f,rg,bits) in inputs.items() if int(bits)==64}
    assert len(counted)==3 and counted['libmvec-amd64'][3]>0
    save('secondary-population',dict(columns=['decoded','C6 MOV','C7 MOV','F6 TEST','F7 TEST'],programs=counted))

