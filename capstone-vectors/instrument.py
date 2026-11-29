from pathlib import Path
import hashlib,json,shlex,shutil,subprocess as sp

def build(r,w,base,build,lib,ice_lib,flags,save):
    def run(*a,**kw):sp.run(a,check=True,**kw)
    def digest(file):return hashlib.sha256(file.read_bytes()).hexdigest()
    shutil.copy2(w/'runner',w/'stock')
    assert (w/'stock').stat().st_mode & 0o111
    commands=json.loads((build/'compile_commands.json').read_text())
    records={};outer_objects=[];header=base/'arch/X86/measure_span.inc';header.write_bytes((r/'span.inc').read_bytes())
    externs=[];choice=[]
    for tag,unit in [('32','X86Vex32Output.c'),('64','X86Sse64Output.c'),('generic','X86DisassemblerDecoder.c')]:
        row=next(v for v in commands if Path(v['file']).name==unit)
        src=base/'arch/X86'/unit
        def body(name,next_func):
            return '#define MEASURE_SPAN '+name+chr(10)+'#define MEASURE_NEXT '+next_func+chr(10)+'#include "measure_span.inc"'+chr(10)
        inside='measured_inner_'+tag;outside='measured_outer_'+tag
        original=src.read_text()
        src.write_text(original+chr(10)+body(inside,'cs_disasm_iter_core'))
        thunk=w/(outside+'.c')
        thunk.write_text('#include "arch/X86/X86ScanAdapter.h"'+chr(10)+body(outside,'cs_disasm_iter' if tag=='generic' else 'X86_disasmIterText'))
        obj=w/(outside+'.o');cmd=shlex.split(row['command'])
        cmd[cmd.index('-o')+1]=str(obj);cmd[cmd.index('-c')+1]=str(thunk)
        run(*cmd,'-I',base,'-I',header.parent,cwd=row['directory']);outer_objects.append(obj)
        records[tag]=dict(stock_source=hashlib.sha256(original.encode()).hexdigest(),options=row['command'])
        for sym in (inside,outside):
            externs.append('extern "C" void '+sym+'(csh,const uint8_t *,size_t,uint64_t,cs_insn *,unsigned,MeasuredTotal *);')
    run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    driver=(r/'driver.cpp').read_text();mark='static double process_cpu_ns()';assert driver.count(mark)==1
    typedef='struct MeasuredTotal { uint64_t count,rejected,boundaries,values; };'
    driver=driver.replace(mark,typedef+chr(10)+chr(10).join(externs)+chr(10)+mark)
    marker='&& engine!="fast") return 6;';assert driver.count(marker)==1
    driver=driver.replace(marker,'&& engine!="fast" && engine!="outer" && engine!="inner" && engine!="generic-outer" && engine!="generic-inner") return 6;')
    mark='        else iced_run(';assert driver.count(mark)==1
    driver=driver.replace(mark,'''        else if(engine=="outer" || engine=="inner" || engine=="generic-outer" || engine=="generic-inner") {
          MeasuredTotal v;
          auto fn = engine=="generic-outer" ? measured_outer_generic :
                    engine=="generic-inner" ? measured_inner_generic :
                    bits==32 ? (engine=="inner" ? measured_inner_32 : measured_outer_32) :
                               (engine=="inner" ? measured_inner_64 : measured_outer_64);
          fn(handle,bytes.data()+f.offset,f.size,f.ip,insn,mode,&v);
          row.instructions=v.count;row.rejected=v.rejected;row.boundaries=v.boundaries;row.values=v.values;
        }
'''+mark)
    (w/'span-main.cpp').write_text(driver)
    run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',w/'span-main.cpp','-o',w/'span-main.o')
    exe=w/'experiment';run('clang++',w/'span-main.o',*outer_objects,lib,ice_lib,*flags,'-o',exe)
    for tag in records:
        for kind in ('inner','outer'):
            name='measured_'+kind+'_'+tag
            body=sp.check_output(['objdump','-d','--disassemble='+name,exe],text=True)
            assert '<'+name+'>:' in body
            records[tag][kind]=body
    save('span-code',dict(experiment=digest(exe),stock=digest(w/'stock'),archive=digest(lib),code=records))
