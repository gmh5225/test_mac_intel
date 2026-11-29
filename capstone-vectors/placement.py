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
    selected={'putty-32-0.85':(0,1,2),'libssl3t64-i386':(1,2),'jpeg-avx2-i386':(1,2),'openssl-expanded':(1,2)}
    cycles={};fixed=FixedProgram(w,'score',save);affinity=['setarch',arch,'-R']
    for name,modes in selected.items():
        for mode in modes:
            case=name+'/'+str(mode);_,data,ix,bits=cases[case]
            tags=[s+'/'+api+copy for s in stages for api in ('private','capstone')for copy in ('','-copy')]
            def visit(t,reps):
                s,api=t.split('/');copy=api.endswith('-copy');api=api.removesuffix('-copy')
                return list(map(int,get(*affinity,fixed.select(s+('-copy' if copy else '')),api,str(mode),str(reps),data,ix,bits).split()))
            once={t:visit(t,1)for t in tags};assert len({tuple(x[2:5])for x in once.values()})==1
            reps=max(1,math.ceil(5e6/min(x[0]for x in once.values())));dig={t:visit(t,reps)[2:]for t in tags}
            assert all(dig[t]==dig['base/'+t.split('/')[1].removesuffix('-copy')]for t in tags)
            rng=random.Random('evex ELF placement '+case);blocks=[]
            for _ in range(19):
                rng.shuffle(tags);block={}
                for tag in tags+tags[::-1]:
                    z=visit(tag,reps);assert dig[tag]==z[2:] and min(z[:2])>0
                    sums=block.setdefault(tag,[0,0]);sums[0]+=z[0];sums[1]+=z[1]
                blocks.append(block)
            cycles[case]=dict(repetitions=reps,checks=dig,blocks=blocks);save('timings',cycles)
    save('complete',dict(complete=True,source=sources,cases=len(cycles),isa=arch,delta=delta,cpu=get('lscpu')))

