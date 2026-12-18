from pathlib import Path
import hashlib,io,json,os,platform,shutil,struct,subprocess as sp,sys,tarfile,tempfile,urllib.request,time
r=Path(__file__).resolve().parent;src=r.parent/'source';ev=r.parent/'evidence';ev.mkdir(exist_ok=True)
rd=lambda f:json.loads(f.read_bytes());manifest=rd(r/'source.json');profile=os.environ['SCAN_PROFILE'];host=platform.machine()
sha=lambda b:hashlib.sha256(b).hexdigest()
def run(*a):sp.run(a,check=True)
def get(*a):return sp.check_output(a,text=True).strip()
def save(k,z):(ev/(k+'.json')).write_text(json.dumps(z,indent=2)+'\n')
def ar_identity(path):
    data=bytearray(path.read_bytes());assert data[:8]==b'!<arch>\n'
    pos=8;members=[]
    while pos<len(data):
        head=data[pos:pos+60];assert len(head)==60 and head[58:60]==b'`\n'
        name=bytes(head[:16]).decode().rstrip();size=int(head[48:58].strip());mtime=bytes(head[16:28]).decode().strip()
        body=data[pos+60:pos+60+size];assert len(body)==size
        if name.startswith('#1/'):
            n=int(name[3:]);name=body[:n].rstrip(b'\0').decode();body=body[n:]
        members.append([name,len(body),sha(body),mtime]);data[pos+16:pos+28]=b' '*12;pos+=60+size+(size&1)
    assert pos==len(data) and len(members)>10
    return dict(sha_without_member_times=sha(data),members=members)

def compile_client(b,kind,file,stem,private=False):
    if os.name=='nt':
        exe=b/(stem+'-'+kind+'.exe');runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (b/'CMakeCache.txt').read_text() else '/MD'
        run('cl','/nologo','/std:c11','/O2',*(['/DRELEASE_REFERENCE'] if tag=='entry' else []),*(['/DFIXED_ITER'] if private else []),runtime,'/I'+str(src/'include'),file,b/'capstone.lib','/Fo:'+str(w/'client.obj'),'/Fe:'+str(exe))
    else:
        exe=b/(stem+'-'+kind)
        lib=b/('libcapstone.a' if kind=='static' else 'libcapstone.dylib' if sys.platform=='darwin' else 'libcapstone.so')
        run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2',*(['-DRELEASE_REFERENCE'] if tag=='entry' else []),*(['-DFIXED_ITER'] if private else []),'-I',src/'include',file,lib,'-lm','-Wl,-rpath,'+str(b),'-o',exe)
    return exe
def measure(b,kind):
    result={}
    for private in ([False,True] if kind=='static' else [False]):
        name='fixed' if private else 'public';exe=compile_client(b,kind,r/'records.c',name,private)
        row=list(map(int,get(exe).split()));assert len(row)==6 and row[0]==(12-row[3])*4*2*2*10*11 and 0<=row[1]<=row[0] and row[4]==12-row[3] and row[5]>0 and (row[1]>0 or profile=='reduced'),(name,row)
        result[name]=row
    return result
assert get('git','-C',src,'rev-parse','HEAD')==manifest['checkout']
assert get('git','-C',r.parent,'hash-object',r/'records.c')==manifest['oracle']['driver']
frozen=rd(r/'reference-records.json')[host+'/'+profile]
w=Path(tempfile.mkdtemp());results={}
try:
    cache=['-DCMAKE_BUILD_TYPE=Release','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON']
    cache+=dict(full=[],clang=['-DCMAKE_C_COMPILER=clang','-DCMAKE_CXX_COMPILER=clang++'],gcc=['-DCMAKE_C_COMPILER=gcc','-DCMAKE_CXX_COMPILER=g++'],reduced=['-DCAPSTONE_X86_REDUCE=ON'],diet=['-DCAPSTONE_BUILD_DIET=ON'],noatt=['-DCAPSTONE_X86_ATT_DISABLE=ON'])[profile]
    linux=sys.platform.startswith('linux')
    for tag,node in manifest['stages'].items():
        patch=sp.check_output(['git','-C',r.parent,'cat-file','blob','HEAD:portable-next/'+tag+'.patch'])
        assert sha(patch)==node['sha256'] and get('git','-C',src,'write-tree')==node['from_tree']
        if patch:
            sp.run(['git','-C',src,'apply','--index','-'],input=patch,check=True)
        assert get('git','-C',src,'write-tree')==node['tree']
        assert linux and host=='x86_64'and profile=='clang'
        rows={}
        for shape in ('mixed-static','mixed-static-gc'):
            archs=['ARM','AARCH64','MIPS','PPC','X86','RISCV'];config='Release'
            if linux:
                probe=w/('probe-'+shape)
                probe.mkdir(exist_ok=True)
                c=r'''#include <capstone/capstone.h>
#include <stdio.h>
int main(void)
{
    const uint8_t code[] = { 0x66, 0x0f, 0xfd, 0xc1, 0xc5, 0xfd, 0xfd, 0xc1 };
    csh h;
    if (cs_open(CS_ARCH_X86, CS_MODE_32, &h) ||
        cs_option(h, CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT) ||
        cs_option(h, CS_OPT_DETAIL, CS_OPT_ON))
        return 1;
    const uint8_t *cursor = code;
    size_t remaining = sizeof(code);
    uint64_t address = 0;
    cs_insn *insn = cs_malloc(h);
    if (!insn)
        return 2;
    unsigned decoded = 0;
    while (cs_disasm_iter(h, &cursor, &remaining, &address, insn)) {
        printf("%s %s %u %u %u %u %u\n", insn->mnemonic, insn->op_str,
               insn->detail->x86.op_count, insn->detail->x86.operands[0].access,
               insn->detail->x86.operands[1].access, insn->detail->regs_write_count,
               insn->detail->groups_count);
        ++decoded;
    }
    cs_free(insn, 1);
    if (decoded != 2 || remaining != 0)
        return 3;
    return cs_close(&h);
}
'''
                (probe/'probe.c').write_text(c)
                (probe/'CMakeLists.txt').write_text(
                    'cmake_minimum_required(VERSION 3.22)\nproject(probe C)\n'
                    'add_subdirectory("'+str(src)+'" capstone)\n'
                    'add_executable(link_probe probe.c)\n'
                    'target_link_libraries(link_probe PRIVATE capstone_static m)\n')
                pk=probe/'build'
                pre=['cmake','-S',probe,'-B',pk,'-G','Ninja',*cache,'-DCMAKE_BUILD_TYPE='+config,
                     '-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF']
                if shape.endswith('-lld'):pre+=['-DCMAKE_LINKER_TYPE=LLD']
                if shape.endswith('-gc'):pre+=['-DCMAKE_C_FLAGS=-ffunction-sections -fdata-sections','-DCMAKE_EXE_LINKER_FLAGS=-Wl,--gc-sections,--print-gc-sections']
                run(*pre,*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in archs])
                log=sp.run(['cmake','--build',pk,'--parallel','4','--verbose','--target','link_probe'],capture_output=True,text=True)
                if log.returncode:print(log.stdout[-3000:],log.stderr[-3000:],flush=True);log.check_returncode()
                removed=[line.strip()for line in (log.stdout+'\n'+log.stderr).splitlines()if 'removing unused section' in line]
                assert bool(removed)==shape.endswith('-gc')
                save('discarded-'+tag+'-'+shape,removed)
                direct=[s for s in ('X86_get_op_access','__wrap_X86_get_op_access','__wrap_X86_option','__wrap_X86_postprinter','X86_decodeATT32Record','RISCV_appendRegister','__wrap_X86_getInstructionAfterExtensions','__wrap_X86_get_insn_id')
                        if (' '+s+'\n') in get('nm','--defined-only',pk/'link_probe')+'\n']
                want=shape in ('mixed-static','mixed-static-gc')
                actual_flags=rd(pk/'compile_commands.json')
                actual_order=[Path(x['file']).name for x in actual_flags if '-DRISCV_MIXED_COMPRESSED_SCAN_ROWS' in x['command']]
                assert sorted(actual_order) == (['RISCVDisassembler.c'] if want else []), (shape,tag,actual_order)
                assert ('__wrap_X86_option' in direct)==want,(shape,tag,direct)
                # GNU gc now has a live path through the prepared i386 iterator.
                # Check the same route on both builds; LLD
                # never opts in, and that the installed archive stands alone.
                prepared = want
                binary=pk/'link_probe'
                defined={line.split()[-1] for line in get('nm','--defined-only',binary).splitlines() if line.split()}
                for sym in ('cs_select_public_iter','X86_disasmIterPrepared32'):
                    assert (sym in defined)==prepared,(sym,shape,tag)
                if prepared:
                    asm=get('objdump','-d',binary)
                    assert any('<X86_decodeATT32Record>' in line and not line.endswith(':') for line in asm.splitlines())
                    assert any('<X86_disasmIterPrepared32>' in line and not line.endswith(':') for line in asm.splitlines())
                live=shape=='mixed-static' or (shape=='mixed-static-gc' and prepared)
                assert ('X86_decodeATT32Record' in direct)==live,(shape,tag,direct)
                if want:
                    text_bytes=int(get('size',binary).splitlines()[1].split()[0])
                    if shape=='mixed-static':
                        full_text_bytes=text_bytes
                    else:
                        assert 0 < text_bytes < full_text_bytes,(tag,text_bytes,full_text_bytes)
                    print('probe-text',tag,shape,text_bytes,flush=True)
                    save('link-'+tag+'-'+shape,dict(
                        sha=sha(binary.read_bytes()),text=text_bytes,
                        size=get('size','-A',binary).splitlines()[1:],
                        definitions=[s for s in get('nm','-S','--defined-only',binary).splitlines() if
                          any(t in s for t in ('AArch64','PPC','cs_disasm_iter','X86_decodeATT32Record','X86_disasmIterPrepared32'))]))
                assert ('RISCV_appendRegister' in direct)==want,(shape,tag,direct)
                assert ('__wrap_X86_getInstructionAfterExtensions' in direct)==want,(shape,tag,direct)
                assert ('__wrap_X86_get_insn_id' in direct)==want,(shape,tag,direct)
                assert ('__wrap_X86_postprinter' in direct)==(shape in ('mixed-static','mixed-static-gc')),(shape,tag,direct)
                assert ('__wrap_X86_get_op_access' in direct)==(shape in ('mixed-static','mixed-static-gc')),(shape,tag,direct)
                result=get(pk/'link_probe')
                baseline=probe/'baseline.txt'
                if tag=='base':baseline.write_text(result)
                assert result==baseline.read_text() and len(result.splitlines())==2
                rows[shape]=dict(output=result,live=direct,sha=sha(binary.read_bytes()),text=text_bytes)
        if linux:
            adapter=w/'mixed-scan-adapter'
            run('cmake','-G','Ninja','-S',src,'-B',adapter,*cache,
                '-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF',
                '-DCAPSTONE_X86_SCAN_ADAPTER=ON',
                *['-DCAPSTONE_'+arch+'_SUPPORT=ON' for arch in ('X86','ARM','AARCH64','MIPS','PPC','RISCV')])
            run('cmake','--build',adapter,'--parallel','4','--target','capstone_static')
            adapterlib=adapter/'libcapstone.a'
            assert 'X86BatchScan.c.o' in get('ar','t',adapterlib).splitlines()
            obj=sp.check_output(['ar','p',adapterlib,'X86BatchScan.c.o'])
            assert b'__wrap_X86_scanNativeBatch' not in obj
            save('adapter-'+tag,dict(archive=sha(adapterlib.read_bytes()),scan=sha(obj)))
            kept=w/('kept-'+tag);kept.mkdir();shutil.copyfile(adapterlib,kept/'libcapstone.a')
            members=get('ar','t',adapterlib).splitlines()
            assert len(set(members))==len(members)
            objects={name:sha(sp.check_output(['ar','p',adapterlib,name]))for name in members}
            raw=ar_identity(adapterlib)
            report=dict(members=objects,index=raw,archive=sha(adapterlib.read_bytes()),tests={},scan=sha(obj))
            save('members-'+tag,report)
            if tag=='stable':
                shutil.copy2(adapterlib,w/'previous.a')
                left=objects
            if tag=='isolated':
                assert list(left)==members
                changed=sorted(name for name in members if left[name]!=objects[name])
                recompose=w/'previous.a'
                patch=[]
                for name in manifest['changes']:
                    path=w/name
                    path.write_bytes(sp.check_output(['ar','p',adapterlib,name]))
                    patch.append(path)
                run('ar','rDs',recompose,*patch)
                report.update(changed=changed,recomposed=sha(recompose.read_bytes()))
                save('members-'+tag,report)
            rows['adapter']=report
            results[tag]=rows
            save('partial',results)
        assert get('git','-C',src,'write-tree')==node['tree']
        assert not get('git','-C',src,'diff','--name-only')
    # Run directly against saved archives, independent of CMake's test selection.
    for tag,rows in results.items():
        adapter=w/('kept-'+tag)
        for unit in ('x86_scan_adapter','x86_scan_batch'):
            exe=w/unit
            trial=sp.run(['clang','-std=gnu11','-O2','-DCAPSTONE_HAS_X86','-I',src/'include',src/('tests/unit/'+unit+'.c'),adapter/'libcapstone.a','-lm','-o',exe],capture_output=True,text=True)
            recap=dict(link=trial.returncode,diagnostic=trial.stderr[-1000:])
            if not trial.returncode:
                result=sp.run([exe],capture_output=True,text=True)
                recap.update(code=result.returncode,message=result.stderr[-1000:])
            rows['adapter']['tests'][unit]=recap
            save('unit-'+tag,rows['adapter']['tests'])
        rows['adapter']['records']=measure(adapter,'static')
        save('last-'+tag,rows)
    save('complete',dict(complete=True,source=manifest,results=results,compiler=get('clang','--version'),linker=get('ld','--version')))
finally:
    count=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=count))
