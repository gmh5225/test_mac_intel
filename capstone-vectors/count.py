"""Measure actual secondary-writer successes in a separate binary after capturing the four timed images."""
import subprocess as sp
def count(base,build,lib,src,w,inputs,save):
    p=base/'arch/X86/X86PlainEvexOutput.c';s=p.read_text()
    f='bool X86_writePlainEvexRegisters(';k='\treturn writeVectorRegisters(code,'
    assert s.count(f)==s.count(k)==1
    s=s.replace(f,'unsigned long long measured_destination_widths[3][3];\n'+f).replace(k,'\t++measured_destination_widths[ll][plan >> 14];\n'+k)
    p.write_text(s)
    sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    exe=w/'count';sp.run(['clang++','-O2','-std=c++17','-I',base/'include',src/'count.cpp',lib,'-o',exe],check=True)
    counted={n:list(map(int,sp.check_output([exe,f,rg]).split())) for n,(f,rg,bits) in inputs.items() if int(bits)==64}
    assert len(counted)==3 and all(len(v)==10 for v in counted.values())
    assert sum(counted['libmvec-amd64'][1+3*i+j]for i in range(3)for j in range(i))>0
    save('width-population',dict(columns=['instructions','128/128','128/256','128/512','256/128','256/256','256/512','512/128','512/256','512/512'],programs=counted))
