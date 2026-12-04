import json,subprocess as sp
def measure(r,w,base,build,lib,save,images,sha):
    path=base/'arch/X86/X86MemoryOutputImpl.h';orig=path.read_text();mark='insn->id = row->id;'
    assert orig.count(mark)==1
    counted='#if defined(X86_MEMORY_IMMEDIATE) && !X86_IMMEDIATE_WIDE\n\tif (opcode == 0xf7) {\n\t\textern void capstoneTestDwordHit(unsigned);\n\t\tcapstoneTestDwordHit(disp_size);\n\t}\n#endif\n\t'+mark
    def rebuild():sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    data={}
    try:
        path.write_text(orig.replace(mark,counted));rebuild();exe=w/'dword-reach'
        sp.run(['clang','-std=c11','-O2','-I',base/'include',r/'reach.c',lib,'-lm','-o',exe],check=True)
        shapes=json.loads((r/'extensions.json').read_bytes())['modules']
        for name,ref in shapes.items():
            modes=[list(map(int,sp.check_output([exe,w/(name+'.bin'),str(ref['base']),str(detail)],text=True).split())) for detail in (0,1)]
            assert modes[0]==modes[1] and modes[0][:2]==ref['results']['0'][:2] and modes[0][2]==sum(modes[0][3:])
            data[name]=modes[0]
        assert data['python312.dll'][2]>0 and data['sqlite3.dll'][2]>0
        save('dword-reach',data)
    finally:path.write_text(orig);rebuild()
    assert sha(lib)==images['records']['archive']

