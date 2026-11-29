"""Execute both encodings on a native Linux x86 CPU in compatibility and 64-bit code."""
from pathlib import Path
import platform
import subprocess

def probes(work):
    if platform.system() != 'Linux' or platform.machine() != 'x86_64':
        return dict(available=False, reason='different host ISA or kernel')
    info=Path('/proc/cpuinfo').read_text().split('\n\n',1)[0]
    cpu={k.strip():v.strip() for k,v in (s.split(':',1) for s in info.splitlines() if ':' in s)}
    if 'avx2' not in cpu['flags'].split():
        return dict(available=False, reason='CPU lacks AVX2', vendor=cpu['vendor_id'])
    results={}
    for bits in (32,64):
        code=['.text','.globl _start','_start:','vpcmpeqd %ymm1,%ymm1,%ymm1','vpcmpeqd %ymm3,%ymm3,%ymm3','vxorps %ymm6,%ymm6,%ymm6',
              'mov $source, %eax' if bits==32 else 'lea source(%rip), %rax']
        if bits==64: code.append('vxorps %ymm9,%ymm9,%ymm9')
        n=0
        for op in (0x4a,0x4b,0x4c):
            for wide in (False,True):
                for memory in (False, True):
                    for low in range(16):
                        for high in (1,9):
                            imm=(high<<4)|low
                            full=(1<<(32 if wide else 16))-1
                            expect=0 if bits==64 and high==9 else full
                            data=[0xc4,0xe3,0x49|int(wide)*4,op,0x10 if memory else 0xd3,imm]
                            code.extend(['.byte '+','.join(map(str,data)),f'vpmovmskb %{"ymm" if wide else "xmm"}2, %edx',f'cmp \x24{expect}, %edx','jne failed'])
                            n+=1
        code.extend(['xor %ebx,%ebx','jmp done','failed:','mov $1,%ebx','done:'])
        code.extend(['mov $1,%eax','int $0x80'] if bits==32 else ['mov %ebx,%edi','mov $60,%eax','syscall'])
        code.extend(['.section .rodata','.balign 32','source:','.fill 32,1,0xff','.section .note.GNU-stack,"",@progbits'])
        src=work/f'blend{bits}.s';obj=src.with_suffix('.o');binary=src.with_suffix('')
        src.write_text('\n'.join(code)+'\n')
        subprocess.run(['as','--'+str(bits),'-o',obj,src],check=True)
        subprocess.run(['ld','-m','elf_i386' if bits==32 else 'elf_x86_64','-o',binary,obj],check=True)
        ident=binary.read_bytes()[:6];assert ident[:4]==b'\x7fELF' and ident[4]==(1 if bits==32 else 2)
        subprocess.run([binary],check=True)
        results[str(bits)]=n
    return dict(available=True,vendor=cpu['vendor_id'],model=cpu['model name'],passed=results)

