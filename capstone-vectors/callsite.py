from pathlib import Path
from bisect import bisect_right
import os,subprocess as sp
def link_wrap(w,r,tag,lib,ice,base):
    if not (w/'copies.o').exists():
        sp.run(['clang','-O2','-std=c11','-fno-builtin','-I',base/'include','-c',r/'copies.c','-o',w/'copies.o'],check=True)
    wrap=['-Wl,--wrap='+f for f in ('clock','cs_malloc','strlen','memcpy','memmove','memset')]
    sp.run(['clang++',w/'driver.o',w/'copies.o',lib,ice,'-lpthread','-lm','-ldl','-no-pie',*wrap,'-o',w/('wrap-'+tag)],check=True)
def verify_copy_calls(w,cases,save):
    byprog={}
    for tag in ('base','lane','word'):
        app=w/('wrap-'+tag)
        allsym=[line.split() for line in sp.check_output(['nm','-Sn','--defined-only',app],text=True).splitlines()]
        ranges=[(int(z[0],16),int(z[1],16))for z in allsym if len(z)==4 and z[3]=='writeMemory32']
        assert len(ranges)==1;start,extent=ranges[0]
        for nm in ('putty-32-0.85','libssl3t64-i386'):
            _,blob,spans,bits=cases[nm+'/1'];args=['private','1','1',blob,spans,str(bits)]
            pre=['setarch',os.uname().machine,'-R'];expected=sp.check_output(pre+[w/('x86-'+tag),*args],text=True).split()[2:]
            dest=w/'copy-sites.tsv'
            result=sp.check_output(pre+[app,*args],env=dict(os.environ,CAPSTONE_TRANSFER_LOG=str(dest)),text=True).split()[2:]
            assert expected==result
            found=[z for line in dest.read_text().splitlines()if (z:=line.split()) and z[1:3]==['1','2'] and start<=int(z[0],16)-1<start+extent]
            calls=sum(int(z[3])for z in found);copied=sum(int(z[4])for z in found)
            assert (calls>40000 if tag=='base' else calls==0),(nm,tag,calls)
            if calls:assert all(int(z[5])==2 and int(z[6])==7 for z in found)
            byprog.setdefault(nm,{})[tag]=dict(calls=calls,bytes=copied,checks=expected)
    save('exact-copy-sites',byprog)

