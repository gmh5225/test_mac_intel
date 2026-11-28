from pathlib import Path
import hashlib, json, os, shlex, shutil, subprocess as sp

def prepare(r,w,base,build,shipping,ice,flags,q,candidates,save):
    header=base/'arch/X86/X86DisassemblerTranslator.h'
    original=header.read_text()
    row=next(z for z in json.loads((build/'compile_commands.json').read_bytes()) if Path(z['file']).name=='X86DisassemblerDecoder.c')
    def build_one(source,target,extra=()):
        args=shlex.split(row['command'])
        args[args.index('-c')+1]=str(source)
        args[args.index('-o')+1]=str(target)
        sp.run([*args,'-I'+str(base),*extra],cwd=row['directory'],check=True)
    def git(*args):return sp.check_output(['git','-C',base,*args],text=True).strip()
    def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
    def restore():git('restore','--source='+q['commit'],'--staged','--worktree','--','.')
    group={}
    raw={}
    for tag in ('base','lane','word'):
        restore()
        if tag!='base':
            v=candidates[tag];f=r/(tag+'.patch')
            assert v['parent']==q['commit'] and sha(f)==v['sha256']
            git('apply','--index',str(f));assert git('write-tree')==v['tree']
        source=w/'one.c'
        includes=['cs_priv.h','utils.h','arch/X86/X86Disassembler.h','arch/X86/X86Mapping.h','arch/X86/X86DisassemblerTranslator.h']
        body=['#include "'+h+'"' for h in includes]
        for name,flag in [('emit','true'),('validate','false')]:
            body+=['bool proj_%s_%s(MCInst *mi, InternalInstruction *raw, OperandType type)'%(tag,name),'{','    return translateRMMemoryImpl(mi,raw,type,'+flag+');','}']
        source.write_text('\n'.join(body)+'\n')
        out=w/('proj-'+tag+'.o');build_one(source,out)
        code=w/'projection-text.bin';sp.run(['objcopy','--dump-section','.text='+str(code),out],check=True)
        group[tag]=out;raw[tag]=dict(sha=sha(out),text=sha(code),text_bytes=code.stat().st_size)
    restore();assert header.read_text()==original
    start=original.index('static bool translateRMMemoryFull(')
    prefix='extern bool selected_address_emit(MCInst *, InternalInstruction *, OperandType);\nextern bool selected_address_validate(MCInst *, InternalInstruction *, OperandType);\n\n'
    src=original[:start]+prefix+original[start:]
    for val,func in [('true','emit'),('false','validate')]:
        a='return translateRMMemoryImpl(mcInst, insn, type, '+val+');'
        assert src.count(a)==1
        src=src.replace(a,'return selected_address_'+func+'(mcInst, insn, type);')
    header.write_text(src)
    sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
    lib,=build.rglob('libcapstone.a')
    assert sha(lib)!=sha(shipping)
    replica=os.environ['ADDRESS_PROJECTOR_REPLICA']
    assert replica in ('1','2')
    order=('base','lane','word') if replica=='1' else ('word','lane','base')
    images={}
    for family,consumer in [('x86',[w/'driver.o']),('foreign',[w/'foreign.o',w/'ref.o'])]:
        libraries=[ice] if family=='x86' else []
        sp.run(['clang++',*consumer,shipping,*libraries,*flags,'-o',w/(family+'-stock')],check=True)
        for diag in ('selected','trace'):
            sel=w/'sel.o'
            build_one(r/'selection.c',sel,['-DTRACE_PROJECTIONS'] if diag=='trace' else [])
            executable=w/(family+'-'+diag)
            sp.run(['clang++',*consumer,sel,*(group[t] for t in order),lib,*libraries,*flags,'-o',executable],check=True)
            symbols={v[-1]:int(v[0],16)for ln in sp.check_output(['nm','-n','--defined-only',executable],text=True).splitlines()for v in [ln.split()]if len(v)>=3 and v[-1] in {p+s for p in ('proj_base_','proj_lane_','proj_word_','selected_address_') for s in ('emit','validate')}}
            assert len(symbols)==8 and sorted(order,key=lambda tag:symbols['proj_'+tag+'_emit'])==list(order)
            images[family+'/'+diag]=dict(sha=sha(executable),inode=executable.stat().st_ino,symbols=symbols)
    save('reader-image',dict(order=order,source=candidates,baseline=q,images=images,raw_objects={t:z['sha']for t,z in raw.items()},projection_objects=raw))

