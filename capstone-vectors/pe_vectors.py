"""Recover extents from the official i386 DLL's linked COFF symbols."""
from bisect import bisect_right
import hashlib
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess as sp

URL='https://github.com/libjpeg-turbo/libjpeg-turbo/releases/download/3.1.3/libjpeg-turbo-3.1.3-gcc-x86.exe'
PACKAGE='406709bea143a8a1094e9c6db05854e3548c5e6d734a7bf886ec46b6e131bb84'
MEMBER='bin/libjpeg-62.dll'
def digest(data):return hashlib.sha256(data).hexdigest()

def extract(work):
    archive=work/'jpeg-i386.exe'
    try:
        sp.run(['curl','-fsSL','--retry','4','--retry-all-errors','--max-time','150','-o',archive,URL],check=True)
        assert digest(archive.read_bytes())==PACKAGE
        extractor=shutil.which('7zz') or shutil.which('7z')
        dll=sp.check_output([extractor,'x','-so',archive,MEMBER])
    finally:
        archive.unlink(missing_ok=True)
    pe,=struct.unpack_from('<I',dll,0x3c)
    assert dll[:2]==b'MZ' and dll[pe:pe+4]==b'PE\0\0'
    machine,nsec,_,table,count,optsize,_=struct.unpack_from('<HHIIIHH',dll,pe+4)
    opt=pe+24
    assert machine==0x14c and struct.unpack_from('<H',dll,opt)[0]==0x10b
    base,=struct.unpack_from('<I',dll,opt+28)
    sections=[opt+optsize+40*i for i in range(nsec)]
    sec,=[i for i,s in enumerate(sections,1) if dll[s:s+8].rstrip(b'\0')==b'.text']
    length,rva,raw_size,offset=struct.unpack_from('<IIII',dll,sections[sec-1]+8)
    assert 0<length<=raw_size and offset+length<=len(dll)
    text=dll[offset:offset+length]
    strings=table+18*count
    slen,=struct.unpack_from('<I',dll,strings)
    assert strings+slen<=len(dll)
    at=0;syms=[];contrib=[]
    while at<count:
        where=table+18*at
        raw,value,section,typ,cl,aux=struct.unpack_from('<8sIhHBB',dll,where)
        at+=1+aux
        if section!=sec:continue
        if raw[:4]==bytes(4):
            nameoff,=struct.unpack_from('<I',raw,4);assert 4<=nameoff<slen
            a=strings+nameoff;name=dll[a:dll.index(0,a,strings+slen)].decode('ascii')
        else:name=raw.rstrip(b'\0').decode('ascii')
        if name=='.text' and cl==3 and aux:
            size,=struct.unpack_from('<I',dll,where+18)
            if size:contrib.append((value,value+size))
        syms.append((name,value,cl,typ))
    assert at==count
    return dict(url=URL,package=PACKAGE,member=MEMBER,dll=digest(dll),text=digest(text),bytes=len(text),address=base+rva),text,syms,contrib


def prepare(work,expected=None):
    meta,text,syms,contrib=extract(work)
    entries=sorted({val for _,val,cl,_ in syms if cl==2})
    rows={}
    for family,expected_count in [('sse2',55),('avx2',45)]:
        group=[]
        for name,start,cl,_ in syms:
            if cl!=2 or not re.fullmatch('_jsimd_[A-Za-z0-9_]+_'+family,name):continue
            bounds=[end for at,end in contrib if at<=start<end]
            assert len(bounds)==1,(name,bounds)
            following=bisect_right(entries,start)
            end=min(bounds[0],entries[following] if following<len(entries) else len(text))
            assert start<end<=len(text)
            group.append((start,end-start,meta['address']+start,name))
        group.sort()
        assert len(group)==expected_count and all(a[0]+a[1]<=b[0] for a,b in zip(group,group[1:]))
        tsv=''.join('%d %d %d'%row[:3]+chr(10) for row in group).encode()
        rows['libjpeg-pe32-'+family]=dict(functions=len(group),bytes=sum(k[1] for k in group),index=digest(tsv),symbols=group)
        (work/('libjpeg-pe32-'+family+'.tsv')).write_bytes(tsv)
    meta['sets']=rows
    obj=json.loads(json.dumps(meta))
    if expected is not None:assert obj==expected
    (work/'libjpeg-pe32.text').write_bytes(text)
    return obj
