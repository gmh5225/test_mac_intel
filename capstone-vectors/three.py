import json
import subprocess as sp

def group(r,w,base,build,lib,ice,flags,save,config,cases):
    def get(*a):
        return sp.check_output(a,text=True).strip()
    sp.run(['cmake','--build',build,'--target','capstone_x86_printer_access','--parallel','4'],check=True)
    helper, = build.rglob('libcapstone_x86_printer_access.a')
    options=['-Wl,--wrap='+name for name in ('X86_get_op_access','X86_option','X86_postprinter',
        'cs_option','X86_scanNativeBatch','X86_decodeRegisterFallback32','X86_decodeATT32VectorMiss',
        'X86_getInstructionAfterExtensions')]
    options+=['-Wl,-T,'+str(base/'arch/X86/X86PrinterAccess.ld')]
    exe=w/'route'
    sp.run(['clang','-O2','-I',base,'-I',base/'include',r/'route.c',lib,*flags,helper,*options,'-o',exe],check=True)
    from elftools.elf.elffile import ELFFile
    from hashlib import sha256
    from io import BytesIO
    from profile_corpus import deb_binary
    sources=json.loads((r/'training.json').read_bytes())
    origin,= [row for row in sources if row['arch']=='mips64el']
    deb=w/'mips64el.deb'
    sp.run(['curl','-fsSL','--retry','4','--max-time','160',origin['url'],'-o',deb],check=True)
    assert sha256(deb.read_bytes()).hexdigest()==origin['package_sha256']
    rows={}
    for command in ('ls','cat','cp'):
        key='mips64el-'+command
        binary=deb_binary(deb,command)
        segment=ELFFile(BytesIO(binary)).get_section_by_name('.text')
        text=segment.data()
        data,index=w/(key+'.text'),w/(key+'.spans')
        data.write_bytes(text)
        index.write_text(f"0 {len(text)} {segment['sh_addr']}\n")
        totals,*classes=[list(map(int,line.split())) for line in get(exe,data,index).splitlines()]
        assert len(totals)==4 and 0 < totals[2] < totals[1] <= totals[0]
        assert sum(z[1] for z in classes)==totals[3] and sum(z[2] for z in classes)==totals[2]
        rows[key]={'totals':totals,'primary':classes}
    spec=json.loads((r/'source.json').read_bytes())
    save('routes',rows)
    save('complete',dict(complete=True,source=spec,reports=len(rows)))
