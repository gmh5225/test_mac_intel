"""Exercise cleanup on ordinary and exceptional returns and inspect Clang's exception guard for MSVC C."""
from pathlib import Path
from tempfile import TemporaryDirectory
import argparse,hashlib,json,os,shutil,subprocess as sp
cli=argparse.ArgumentParser();cli.add_argument('--out',type=Path,required=True);cli.add_argument('--cc',default='clang');cli.add_argument('--cxx',default='clang++');args=cli.parse_args()
def run(seq):return sp.run(list(map(str,seq)),capture_output=True,text=True,timeout=90)
def sha(x):return hashlib.sha256(x).hexdigest()
body="""#ifndef __EXCEPTIONS
#error compile C with exception handling enabled
#endif
extern void note_release(int *);
extern void invoke_body(int);
void through_c(int value) {
    int owned __attribute__((cleanup(note_release))) = value;
    invoke_body(value);
}
"""
caller="""struct Signal { int value; };
static int calls, released, count;
extern "C" void note_release(int *v) { released = *v; ++count; }
extern "C" void invoke_body(int v) { ++calls; if (v == 73) throw Signal{v + 1}; }
extern "C" void through_c(int);
int main() {
    through_c(41);
    if (calls != 1 || count != 1 || released != 41) return 1;
    try { through_c(73); return 2; }
    catch (const Signal &s) { if (s.value != 74 || calls != 2 || count != 2 || released != 73) return 3; }
    return 0;
}
"""
cc=Path(shutil.which(args.cc) or args.cc);cxx=Path(shutil.which(args.cxx) or args.cxx)
def version(cc):return run([cc,'--version']).stdout.splitlines()[0]
rows={};os_label=os.name
with TemporaryDirectory(prefix='neverd-objc-eh-') as d:
    root=Path(d);src=root/'layer.c';cpp=root/'caller.cpp';src.write_text(body);cpp.write_text(caller)
    for triple,target in [('native',[]),('msvc',['--target=x86_64-pc-windows-msvc'])]:
        rows[triple]={}
        for opt in ['-O0','-O2']:
            for config,flags in [('default-eh',['-fexceptions']),('gnu-c-eh',['-fno-ms-compatibility','-fexceptions']),('gnu-c-disabled',['-fno-ms-compatibility','-fno-exceptions'])]:
                obj=root/'layer.obj';exe=root/'check.exe';obj.unlink(missing_ok=True);exe.unlink(missing_ok=True)
                a=run([cc,*target,opt,'-x','c','-std=gnu11',*flags,'-Werror','-c',src,'-o',obj])
                rec=dict(compiled=a.returncode)
                if a.returncode:rec['diagnostic']=a.stderr;assert 'compile C with exception handling enabled' in a.stderr
                else:
                    ir=run([cc,*target,opt,'-x','c','-std=gnu11',*flags,'-S','-emit-llvm',src,'-o','-'])
                    assert ir.returncode==0 and 'invoke ' in ir.stdout and 'note_release' in ir.stdout
                    rec['ir']=sha(ir.stdout.encode());rec['personality']=[l.strip() for l in ir.stdout.splitlines() if 'personality ptr' in l][0]
                    if triple=='native':
                        link=run([cxx,'-std=gnu++17','-fexceptions','-Werror',opt,cpp,obj,'-o',exe])
                        assert link.returncode==0,link.stderr
                        rec['exit']=run([exe]).returncode;assert rec['exit']==0
                want=(config!='gnu-c-disabled' and not(config=='default-eh' and (triple=='msvc' or os_label=='nt')))
                assert (a.returncode==0)==want,(triple,opt,config,rec)
                rows[triple][opt+'/'+config]=rec
args.out.parent.mkdir(parents=True,exist_ok=True)
args.out.write_text(json.dumps(dict(os=os_label,cc=version(cc),cxx=version(cxx),input=sha(body.encode()),harness=sha(caller.encode()),results=rows),indent=2)+'\n')
print(os_label,version(cc),'normal and exceptional release at O0/O2')
