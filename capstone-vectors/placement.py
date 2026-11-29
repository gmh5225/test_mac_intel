"""Hold the linked iterator sections at the same absolute addresses in two independently built source archives."""
from pathlib import Path
import hashlib,json,math,os,platform,random,shutil,subprocess as sp
from elftools.elf.elffile import ELFFile
from fixed_program import FixedProgram

def group(r,w,base,build,lib,ice,flags,save,m,cases):
    stages=('base','shifted','fused','basepage','fusedpage')
    get=lambda *a:sp.check_output(a,text=True).strip()
    sha=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    arch=platform.machine()
    sources=json.loads((r/'source.json').read_bytes())
    def link(archive,path,padding=None):
        args=[]
        if padding is not None:
            asm=w/'spacing.s';obj=w/'spacing.o'
            asm.write_text('.text\n'+('.space %d, 0\n'%padding if padding else '')+'.section .note.GNU-stack,"",%progbits\n')
            sp.run(['clang','-c',asm,'-o',obj],check=True)
            args=[obj]
        sp.run(['clang++',w/'driver.o',archive,ice,*args,*flags,'-o',path],check=True)
    def layout(path):
        with path.open('rb') as f:
            elf=ELFFile(f)
            ex={s.name:[s['sh_addr'],s['sh_size']]for s in elf.iter_sections()if s['sh_flags']&4 and s['sh_size']}
            sy={}
            for sym in elf.get_section_by_name('.symtab').iter_symbols():
                if sym.entry.st_info.type!='STT_FUNC' or not sym.entry.st_size or not isinstance(sym.entry.st_shndx,int):continue
                s=elf.get_section(sym.entry.st_shndx);key=s.name+'/'+sym.name
                sy.setdefault(key,[]).append([sym.entry.st_value,sym.entry.st_size])
            for v in sy.values():v.sort()
            readonly={s.name:[s['sh_addr'],s['sh_size'],hashlib.sha256(s.data()).hexdigest()]for s in elf.iter_sections()if s.name in ('.rodata','.data.rel.ro','.eh_frame','.got','.got.plt')}
            page=max(seg['p_align']for seg in elf.iter_segments() if seg['p_type']=='PT_LOAD')
            return dict(sections=ex,functions=sy,page=page,readonly=readonly,elf=sha(path))
    out=lambda tag:w/('score-'+tag)
    archives={};images={};pads={};changes={}
    for tag in ('base','header','fused'):
        if tag!='base':
            patch=r/(tag+'.patch');q=sources[tag];assert sha(patch)==q['sha256']
            sp.run(['git','-C',base,'apply','--index',patch],check=True);assert get('git','-C',base,'write-tree')==q['tree']
        if tag=='header':continue
        if tag=='fused':sp.run(['cmake','--build',build,'--target','capstone_static','--parallel','4'],check=True)
        a=w/(tag+'.a');shutil.copyfile(lib,a);archives[tag]=sha(a);link(a,out(tag));images[tag]=layout(out(tag));pads[tag]=0
    assert sha(out('base'))==sha(w/'runner')
    names={k for k in images['base']['sections']if k.startswith('.cs_')}
    key='.cs_x86_i386_text';first=min(names,key=lambda n:images['base']['sections'][n][0]);assert first=='.cs_x86_feature_text' and key in names
    x,y=[images[k]['sections'][first][0]for k in ('base','fused')];delta=y-x
    assert delta=={'x86_64':9520,'aarch64':10384}[arch] and all(images['fused']['sections'][k][0]-images['base']['sections'][k][0]==delta for k in names)
    assert all(images['fused']['sections'][k][1]==images['base']['sections'][k][1]for k in names)
    page=images['base']['page'];assert page==images['fused']['page'] and page>=4096 and page&(page-1)==0
    y2=x+math.ceil(delta/page)*page
    if y2==y:y2+=page
    for dest,src,target in [('shifted','base',y),('basepage','base',y2),('fusedpage','fused',y2)]:
        archive=w/(src+'.a');orig=images[src];count=target-orig['sections'][first][0]
        for _ in range(5):
            assert count>=0;link(archive,out(dest),count);img=layout(out(dest))
            diff=target-img['sections'][first][0]
            if diff==0:break
            count+=diff
        else:raise ValueError((src,dest,count,target,img['sections'][first]))
        move=target-orig['sections'][first][0]
        assert all(img['sections'][n]==[orig['sections'][n][0]+move,orig['sections'][n][1]]for n in names)
        assert all(img['functions'][k]==rows for k,rows in orig['functions'].items()if k.startswith('.text/'))
        images[dest]=img;pads[dest]=count
    for a,b in [('shifted','fused'),('basepage','fusedpage')]:
        assert all(images[a]['sections'][n]==images[b]['sections'][n]for n in names)
        assert all(images[a]['functions'][k]==rows for k,rows in images[b]['functions'].items()if k.partition('/')[0] in names)
    for tag in stages:
        shutil.copyfile(out(tag),out(tag+'-copy'))
    save('placement',dict(archives=archives,images=images,source=sources,original_shift=delta,second_address=y2,first_section=first,static_padding=pads))
    # Toggle collection at the API function in the existing timed ELF. Count
    # both warm-up and timed traversals. The original driver needs no probes.
    from counter import profile
    import collections,re
    windows=json.loads((r/'windows.json').read_bytes())[arch]
    keep=[k for k in windows if k.startswith('putty-32-0.85/') or (k.startswith('openssl-expanded/')and k.endswith('/bypass'))]
    assert len(keep)==6
    counts={}
    for tag in stages:
        counts[tag]={}
        for key in keep:
            name,mode,kind=key.split('/');_,data,_,bits=cases[name+'/'+mode];view=windows[key];ix=w/'work-window.tsv'
            ix.write_text(''.join('%d %d %d\n'%tuple(row) for row in view['windows']))
            assert sha(ix)==view['span_sha'];row={}
            for api,fn in [('private','X86_disasmIterText'),('capstone','cs_disasm_iter')]:
                args=[out(tag),api,mode,'1',data,ix,bits]
                ordinary=list(map(int,get(*args).split()))[2:];assert ordinary[:3]==view['checks']
                dump=w/'epoch-counts'
                cmd=['valgrind','--tool=callgrind','--collect-atstart=no','--toggle-collect='+fn,'--cache-sim=yes','--branch-sim=yes','--dump-instr=no','--dump-line=yes','--compress-pos=no','--compress-strings=no','--callgrind-out-file='+str(dump),'--log-file='+str(w/'callgrind.log'),*args]
                metrics=list(map(int,get(*cmd).split()))[2:];assert metrics==ordinary
                perf=profile(dump);by=collections.Counter();ix_ir=perf['events'].index('Ir')
                for sym,values in perf['exclusive'].items():by[re.sub(r"'\d+$",'',sym)]+=values[ix_ir]
                assert by[fn]>0,(key,tag,fn,by.most_common(5))
                row[api]=dict(checks=ordinary,records=ordinary[0]*2,events=dict(zip(perf['events'],perf['totals'])),exclusive_ir=dict(by),entry=fn)
                dump.unlink()
            counts[tag][key]=row;save('work',counts)
    save('complete',dict(complete=True,source=sources,isa=arch,delta=delta,windows=keep,observed_elfs={k:sha(out(k))for k in stages}))

