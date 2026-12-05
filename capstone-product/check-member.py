from pathlib import Path
import subprocess as sp
import tempfile
from public_member import main

with tempfile.TemporaryDirectory() as tmp:
    w=Path(tmp)
    def obj(name,body):
        src=w/(name+'.c');out=w/(name+'.o');src.write_text(body)
        sp.run(['cc','-O2','-c',src,'-o',out],check=True)
        return out
    caller=obj('Decoder.cpp','extern int X86_disasmIterText(int); int decode(int v){return X86_disasmIterText(v);}')
    lib=obj('library','int X86_disasmIterText(int x){return x+1;} int cs_disasm_iter(int x){return X86_disasmIterText(x)+2;}')
    probe=obj('probe','extern int cs_disasm_iter(int); int neverd_probe_public_iter(int v){return cs_disasm_iter(v);}')
    archive=w/'libNeverDDecode.a';sp.run(['ar','rcs',archive,caller],check=True)
    member=w/'public.o';main(archive,member)
    for objfile,expected in [(caller,1),(member,3)]:
        driver=obj('main','extern int decode(int); int main(void){return decode(0)!='+str(expected)+';}')
        exe=w/'check';sp.run(['cc',driver,objfile,archive,probe,lib,'-o',exe],check=True);sp.run([exe],check=True)

