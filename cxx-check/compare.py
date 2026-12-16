from pathlib import Path
import hashlib,subprocess as sp
p=Path('cxx-check/ehpath.c')
s=p.read_text(encoding='utf8')
print('SOURCE',hashlib.sha256(s.encode()).hexdigest())
def run(shape,mode,align,extra=[]):
    code=s
    if shape.startswith('manual'):
        code=code.replace('_Alignas(16) struct frame_','struct frame_').replace('} stack_storage;', '''};
    unsigned char store[sizeof(struct frame_401530)+15];
    struct frame_401530 *aligned = (struct frame_401530 *)(((uintptr_t)store+15)&~(uintptr_t)15);''').replace('stack_storage.', 'aligned->')
    if shape.endswith('barrier'):
        before='\n                        t74_377 ='
        assert code.count(before)==1
        code=code.replace(before,'\n                        __asm__ __volatile__("" ::: "memory");'+before)
    if shape.endswith('early'):
        before='\n                        aligned->var_m4C = aligned->var_m4C + 1;\n                        t74_377 ='
        assert code.count(before)==1
        code=code.replace(before,'\n                        __asm__ __volatile__("" ::: "memory");'+before)
    name=shape+'-'+mode+'-'+str(align)+('-ni' if extra else '')
    f=Path(name+'.c');f.write_text(code);exe=name+'.exe'
    flags=['--target=i686-pc-windows-msvc','/clang:-fno-strict-aliasing','/clang:-fno-delete-null-pointer-checks','/clang:-fwrapv']
    if align:flags+=['/clang:-mstack-alignment='+str(align)]
    r=sp.run(['clang-cl',*flags,'/nologo','/EHa','/std:c11','/TC','/'+mode,*extra,'/Fe:'+exe,str(f)],capture_output=True,text=True)
    if r.returncode:
        print('COMPILE',name,r.returncode,(r.stdout+r.stderr)[:177],flush=True)
        return False
    trial=sp.run([str(Path(exe).resolve())],capture_output=True,text=True,timeout=12)
    print('OUTCOME',name,hex(trial.returncode & 0xffffffff),trial.stdout.splitlines()[-2:],flush=True)
    return trial.returncode==0 and 'OK 48' in trial.stdout
for shape in ['old','manual','old-barrier','manual-barrier','manual-early']:
    for align in [0,16]:
        run(shape,'O2',align)
for level in ['Od','O1','O2','Ox']:
    run('manual-early',level,4)
    run('manual-early',level,32)
run('old','O2',16,['/clang:-fno-inline-functions'])
