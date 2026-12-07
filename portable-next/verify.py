from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib
import json
import os
import re
import subprocess as sp

p=Path(__file__).resolve().parent
src=p.parent/'source'
out=p.parent/'evidence'
out.mkdir(exist_ok=True)
rd=lambda f:json.loads(f.read_bytes())
sha=lambda b:hashlib.sha256(b).hexdigest()
get=lambda *a:sp.check_output(a,text=True).strip()
run=lambda *a:sp.run(a,check=True)
def save(name,data):
    (out/(name+'.json')).write_text(json.dumps(data,indent=2)+'\n')

source=rd(p/'source.json')['base']
assert get('git','-C',src,'rev-parse','HEAD')==source['commit']
assert get('git','-C',src,'write-tree')==source['tree']
with TemporaryDirectory(dir=os.environ['RUNNER_TEMP']) as directory:
    w=Path(directory)
    corpus={}
    inputs={}
    for package in rd(p/'input.json'):
        kind=package['arch']
        dest=w/(kind+'.deb')
        run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',package['url'],'-o',dest)
        assert sha(dest.read_bytes())==package['package_sha256']
        unpack=w/kind
        run('dpkg-deb','-x',dest,unpack)
        for name in ('cat','ls'):
            path,=(f for f in unpack.rglob(name) if f.is_file() and not f.is_symlink())
            sections=get('readelf','-WS',path)
            m=re.search(r'\[\s*\d+\]\s+\.text\s+PROGBITS\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)',sections)
            assert m,path
            address,offset,length=(int(cell,16) for cell in m.groups())
            raw=path.read_bytes()
            code=raw[offset:offset+length]
            assert len(code)==length
            header=get('readelf','-Wh',path)
            entry=int(re.search(r'Entry point address:\s+0x([0-9a-f]+)',header)[1],16)
            mode='thumb' if kind=='arm' and (entry&1) else kind
            stem=kind+'-'+name
            text=w/(stem+'.text')
            text.write_bytes(code)
            inputs[stem]=dict(binary=sha(raw),text=sha(code),bytes=length,mode=mode,entry=entry,address=address)
            corpus[stem]=(text,str(address),mode)
    assert len(corpus)==2
    save('inputs',inputs)
    (w/'CMakeLists.txt').write_text(
        'cmake_minimum_required(VERSION 3.22)\nproject(profile_decode C CXX)\n'
        'add_subdirectory("'+str(src)+'" capstone)\n'
        'add_executable(probe "'+str(p/'probe.c')+'")\n'
        'target_link_libraries(probe PRIVATE capstone_static m)\n'
        'target_include_directories(probe PRIVATE "'+str(src)+'")\n'
        'target_link_options(probe PRIVATE LINKER:--wrap=RISCV_add_cs_detail_0)\n')
    opts=['-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++',
          '-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF',
          '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF',
          '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF']
    opts += [f'-DCAPSTONE_{arch}_SUPPORT=ON' for arch in ('ARM','AARCH64','MIPS','PPC','RISCV','X86')]
    b=w/'build'
    run('cmake','-S',w,'-B',b,'-G','Ninja',*opts)
    run('cmake','--build',b,'--parallel','4','--target','probe')
    exe=b/'probe'
    assert ' __wrap_RISCV_add_cs_detail_0' in get('nm','--defined-only',exe)
    reports={}
    for name,case in corpus.items():
        rows=[list(map(int,line.split())) for line in get(exe,*case,'1').splitlines()]
        count,check,invalid=rows[0]
        ordinary,overrides=rows[1]
        categories=dict(rows[2:])
        assert count>0 and check>0 and categories[ordinary]>0
        reports[name]=dict(records=count,checksum=check,invalid=invalid,ordinary=categories[ordinary],
                           total=sum(categories.values()),overrides=overrides,categories=categories)
    save('profile',reports)
    removed=sum(f.stat().st_size for f in w.rglob('*') if f.is_file())
assert not w.exists()
save('complete',dict(complete=True,source=source,cases=list(reports)))
save('cleanup',dict(removed=True,bytes=removed))
