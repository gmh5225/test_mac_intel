from pathlib import Path
from tempfile import TemporaryDirectory
import hashlib
import json
import os
import re
import struct
import subprocess as sp

p=Path(__file__).resolve().parent
src=p.parent/'source'
out=p.parent/'evidence'
out.mkdir(exist_ok=True)
rd=lambda f:json.loads(f.read_bytes())
sha=lambda b:hashlib.sha256(b).hexdigest()
get=lambda *a:sp.check_output(a, text=True).strip()
def run(*args):
    sp.run(args,check=True)
def save(name,data):
    (out/(name+'.json')).write_text(json.dumps(data,indent=2)+'\n')

meta=rd(p/'source.json')
assert get('git','-C',src,'rev-parse','HEAD')==meta['base']['commit']
input=rd(p/'input.json')
refs=rd(p/'ppc.json')

def elf_text(path):
    data=path.read_bytes()
    assert data[:6]==b"\x7fELF\x02\x01"
    offset=struct.unpack_from("<Q",data,40)[0]
    entry_size, count, index=struct.unpack_from("<HHH",data,58)
    assert entry_size==64 and 0<index<count and offset+entry_size*count<=len(data)
    names_offset, names_size=struct.unpack_from("<QQ",data,offset+entry_size*index+24)
    names=data[names_offset:names_offset+names_size]
    for i in range(count):
        at=offset+entry_size*i
        name=struct.unpack_from("<I",data,at)[0]
        if names[name:names.find(b"\0",name)]==b".text":
            address,offset_in_file,size=struct.unpack_from("<QQQ",data,at+16)
            assert offset_in_file+size<=len(data)
            return address,data[offset_in_file:offset_in_file+size]
    raise ValueError("missing ELF .text section")
reports={}
with TemporaryDirectory(dir=os.environ['RUNNER_TEMP']) as directory:
    w=Path(directory)
    package=w/'coreutils.deb'
    run('curl','-fsSL','--retry','4','--retry-all-errors','--max-time','160',input['url'],'-o',package)
    assert sha(package.read_bytes())==input['package_sha256']
    run('dpkg-deb','-x',package,w/'coreutils')
    corpus={}
    for command in ('ls', 'cat', 'cp'):
        f,=(f for f in (w/'coreutils').rglob(command) if f.is_file() and sha(f.read_bytes())==refs['ppc64el-'+command]['binary'])
        text=w/(command+'.text')
        address,code=elf_text(f)
        ref=refs['ppc64el-'+command]
        assert address==ref['address']
        text.write_bytes(code)
        assert len(text.read_bytes())==ref['bytes'] and sha(text.read_bytes())==ref['text']
        corpus[command]=(text,str(ref['address']))
    (w/'CMakeLists.txt').write_text(
        'cmake_minimum_required(VERSION 3.22)\nproject(ppc_profile C CXX)\n'
        'add_subdirectory("'+str(src)+'" capstone)\n'
        'add_executable(ppc_probe "'+str(p/'probe.c')+'")\n'
        'target_link_libraries(ppc_probe PRIVATE capstone_static m)\n')
    b=w/'build'
    options=['-DCMAKE_BUILD_TYPE=Release','-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++',
             '-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF',
             '-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF',
             '-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCAPSTONE_BUILD_CSTEST=OFF']
    options += [f'-DCAPSTONE_{arch}_SUPPORT=ON' for arch in ('ARM','AARCH64','MIPS','PPC','RISCV','X86')]
    for name,node in meta.items():
        patch=p/(name+'.patch')
        assert sha(patch.read_bytes())==node['sha256']
        if patch.stat().st_size:
            run('git','-C',src,'apply','--index',patch)
        assert get('git','-C',src,'write-tree')==node['tree']
        run('cmake','-S',w,'-B',b,'-G','Ninja',*options)
        run('cmake','--build',b,'--parallel','4','--target','ppc_probe')
        exe=b/'ppc_probe'
        symbols=get('nm','--defined-only',exe)
        assert ' PPC_init_cs_detail' in symbols and ' PPC_getInstruction' in symbols
        mode={}
        for command,case in corpus.items():
            for detail in ('0','1'):
                profile=w/('callgrind-'+command+'-'+detail)
                log=get('valgrind','--tool=callgrind','--instr-atstart=no','--branch-sim=yes',
                        '--callgrind-out-file='+str(profile),exe,*case,detail)
                count,checksum=map(int,log.split())
                assert count>=len(case[0].read_bytes())//8 and checksum>0
                text=get('callgrind_annotate','--threshold=100','--auto=no','--show=Ir,Bc,Bcm,Bi,Bim',profile)
                rows=[line.strip() for line in text.splitlines() if re.match(r'^\s*[0-9,]+\s+\(',line)]
                assert rows and 'PROGRAM TOTALS' in rows[0] and len(rows)>20
                mode[command+'/'+detail]=dict(records=count,checksum=checksum,profile=rows[:26])
                profile.unlink()
        reports[name]=mode
    for key,baseline in reports['base'].items():
        assert all(variant[key]['records']==baseline['records'] and
                   variant[key]['checksum']==baseline['checksum'] for variant in reports.values())
    size=sum(f.stat().st_size for f in w.rglob('*') if f.is_file())
    save('profile',reports)
assert not w.exists()
save('complete',dict(complete=True,isa='x86_64',source=meta,cases=list(reports['base'])))
save('cleanup',dict(removed=True,bytes=size))
