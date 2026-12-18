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
        if tag=='isolated':run('python3','-B',src/'suite/synctools/x86_operand_specializations.py','--check')
        if tag=='isolated':run('python3','-B',src/'suite/synctools/fixed_len_decoder.py','--check')
        if tag=='isolated':run('python3','-B',src/'suite/synctools/x86_mapping_counts.py','--check')
        if tag=='isolated':run('python3','-B',src/'suite/synctools/x86_printer_dispatch.py','--check')
        if tag=='isolated':run('python3','-B',src/'suite/synctools/x86_att_register_forms.py','--check')
        if tag=='isolated':run('python3','-B',src/'suite/synctools/x86_register_name_sizes.py','--check')
        rows={}
        shapes=(('solo-static','solo-shared','mixed-static','mixed-shared') if linux else ('solo-static','solo-shared','mixed-static'))
        if linux and profile=='clang':shapes+=('mixed-static-debug','mixed-static-relwithdebinfo')
        if linux and profile=='clang' and host=='x86_64':
            shapes+=('mixed-static-lld','mixed-static-gc')
            assert shutil.which('ld.lld')

        subset=os.environ.get('PORTABLE_SHAPE','')
        if subset:
            assert subset in shapes and os.name=='nt'
            shapes=(subset,)
        for shape in shapes:
            config={'debug':'Debug','relwithdebinfo':'RelWithDebInfo'}.get(shape.split('-')[-1],'Release')
            b=w/shape;kind=shape.split('-')[1];archs=['X86'] if shape.startswith('solo') else ['ARM','AARCH64','MIPS','PPC','X86','RISCV']
            run('cmake','-S',src,'-B',b,'-G','Ninja',*cache,'-DCMAKE_BUILD_TYPE='+config,'-DCAPSTONE_BUILD_STATIC_LIBS='+('ON' if kind=='static' else 'OFF'),'-DCAPSTONE_BUILD_SHARED_LIBS='+('ON' if kind=='shared' else 'OFF'),*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in archs])
            cmds=rd(b/'compile_commands.json')
            def carries(key):return sorted({Path(z['file']).name for z in cmds if key in z['command']})
            flags=carries('CAPSTONE_MIXED_CONSTRUCTED_OPERANDS')
            storage=any(Path(z['file']).name=='MCInstStorage.c' for z in cmds)
            active=any(Path(z['file']).name=='X86MemoryFallback32.c' for z in cmds) and profile not in ('diet','reduced')
            selected=any(Path(v['file']).name=='X86Vex32Output.c' for v in cmds)
            run('cmake','--build',b,'--parallel','4','--target','capstone_'+kind)
            assert bool(carries('-DX86_ATT_PREORDERED_ACCESS')) == (shape in ('mixed-static','mixed-static-lld','mixed-static-gc')), (shape, tag)
            if carries('X86PrinterAccess.c') or carries('X86PublicScan.c'):
                run('cmake','--build',b,'--parallel','4','--target','capstone_x86_printer_access')
            # Run the access regression through each consumer's public entry.
            if tag=='isolated':
                exe=compile_client(b,kind,src/'tests/unit/x86_reg_access.c','mask-access',False)
                run(exe)
            z=measure(b,kind)
            original=frozen.get(shape,frozen.get('mixed-static'))
            assert z==original['records'],(shape,z,original['records'])
            import shlex
            signatures={}
            for filename in ('cs.c', 'X86PublicPackedIterator.c', 'X86Intel32VectorOutput.c', 'X86PrinterAccess.c', 'X86IntelInstPrinterPrechecked.c', 'SStream.c', 'RISCVMapping.c', 'PPCMapping.c', 'AArch64Mapping.c', 'AArch64InstPrinter.c', 'PPCDisassembler.c', 'MipsInstPrinter.c', 'MipsMapping.c', 'ARMMapping.c', 'ARMDetailInit.c', 'X86Disassembler.c', 'X86PE32VectorScan.c', 'X86BatchScan.c', 'X86BatchScan32.c', 'X86DisassemblerDecoder.c', 'X86PublicScan.c', 'X86Mapping.c', 'X86ATTInstPrinter.c', 'X86ATTRegisterOutput.c', 'X86PlainEvexOutput.c', 'X86ATTPlainEvexOutput.c', 'X86Intel64ScalarMiss.c', 'X86GatherOutput64.c', 'X86Intel32Prefetch.c', 'X86MemoryOutput.c', 'X86Vex32Output.c', 'X86Sse64Output.c', 'X86Intel32VectorOutput.c', 'X86RegisterFallback32.c', 'X86Vex3MemoryOutput.c', 'X86VexRegisterImmediate.c', 'X86VectorOutput.c', 'X86EvexMemoryOutput.c', 'X86IntelInstPrinter.c','X86Mapping.c','X86I386PackedMemory.c','X86MemoryFallback32.c','X86VectorFallback64.c','X86EscapedGpr64.c','X86Sse64Output.c','X86Vex32Output.c','X86ATTInstPrinter.c','X86ATTRegisterOutput.c','X86BatchScan.c'):
                found=[c for c in cmds if Path(c['file']).name==filename]
                if not found or os.name=='nt':continue
                assert len(found)==1
                command=shlex.split(found[0]['command'])
                obj=Path(found[0]['directory'])/command[command.index('-o')+1]
                if linux:
                    dest=w/'sections.o'
                    run('objcopy','--strip-debug','--remove-section=.comment',obj,dest)
                    signatures[filename]=sha(dest.read_bytes())
                elif config=='Release':signatures[filename]=sha(obj.read_bytes())
            if linux:
                imm=[x for x in cmds if Path(x['file']).name=='X86ImmediateOutput.c']
                if imm:
                    entry,=imm
                    cmd=shlex.split(entry['command'])
                    obj=Path(entry['directory'])/cmd[cmd.index('-o')+1]
                    dest=w/'immediate.o'
                    run('objcopy','--strip-debug','--remove-section=.comment',obj,dest)
                    save('immediate-'+tag+'-'+shape,dict(sha=sha(dest.read_bytes()),
                       nm=[v for v in get('nm','-S',obj).splitlines() if v.endswith(' X86_writeImmediateOutput')],
                       route=any(z.startswith('-DX86_MIXED_PUBLIC_ITER_ROUTE') for z in cmd),
                       reloc=[v for v in get('objdump','-r',obj).splitlines() if 'memcpy' in v]))
                else:
                    save('immediate-'+tag+'-'+shape,dict(absent=True))
            if config=='Debug': assert not carries('-DX86_AMD64_EARLY_BARE_SCAN') and not carries('-DRISCV_MIXED_GROUP_PREFIX') and not carries('-DPPC_MIXED_SHORT_METADATA')
            if config=='Debug': assert not carries('-DARM_MIXED_A32_SCAN') and not carries('-DAARCH64_MIXED_CLOSED_DETAIL')
            assert bool(carries('-DRISCV_MIXED_COMPRESSED_SCAN_ROWS')) == (shape in ('mixed-static','mixed-static-lld','mixed-static-gc')), (shape, tag)
            applied=carries('-DX86_PUBLIC_MIXED_OUTPUT')
            assert not applied and not carries('-DX86_PUBLIC_FIXED_OUTPUT'),(tag,shape,applied)
            numeric=carries('-DX86_ATT_REGISTER_OUTPUT')
            assert numeric==(['X86ATTInstPrinter.c','X86ATTRegisterOutput.c'] if shape in ('mixed-static','mixed-static-lld','mixed-static-gc') and profile=='clang' and linux else []),(shape,tag,numeric)
            scope=linux and profile=='clang' and shape=='mixed-static'
            assert not carries('X86_PRINTER_OPCODE_ACCESS'),(tag,shape)
            enabled=scope and host=='x86_64' and tag!='base'
            direct=[]
            if linux and profile=='clang' and host=='x86_64' and kind=='static':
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
                if shape.endswith('-gc'):pre+=['-DCMAKE_C_FLAGS=-ffunction-sections -fdata-sections','-DCMAKE_EXE_LINKER_FLAGS=-Wl,--gc-sections']
                run(*pre,*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in archs])
                run('cmake','--build',pk,'--parallel','4','--target','link_probe')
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
                    for sym in ('X86_writeAdmittedVector32',):
                        assert (sym in defined)==(tag=='isolated'),(sym,tag,shape)
                    assert sha((r/'vex-public.c').read_bytes())==manifest['vex']['driver']
                    assert sha((r/'undo-vex.patch').read_bytes())==manifest['vex']['reverse']
                    if tag=='isolated':
                        def hash_client(exe):
                            with sp.Popen([exe],stdout=sp.PIPE,stderr=sp.PIPE)as process:
                                digest=hashlib.file_digest(process.stdout,'sha256').hexdigest()
                                stats=list(map(int,process.stderr.read().split()))
                                assert process.wait()==0 and len(stats)==5 and stats[0]==502912 and stats[1]==sum(stats[2:4])and stats[1]+stats[4]==stats[0]and min(stats)>0,stats
                            return dict(sha=digest,counts=stats)
                        def client(proj,tree):
                            if not proj.exists():
                                proj.mkdir();shutil.copyfile(probe/'probe.c',proj/'probe.c');(proj/'CMakeLists.txt').write_text((probe/'CMakeLists.txt').read_text().replace(str(src),str(tree)))
                            with (proj/'CMakeLists.txt').open('a')as handle:
                                handle.write('add_executable(vex_public "'+str(r/'vex-public.c')+'")\ntarget_link_libraries(vex_public PRIVATE capstone_static m)\n')
                            cfg=list(pre);cfg[cfg.index('-S')+1]=proj;cfg[cfg.index('-B')+1]=proj/'build'
                            run(*cfg,*['-DCAPSTONE_'+a+'_SUPPORT=ON' for a in archs])
                            run('cmake','--build',proj/'build','--parallel','4','--target','vex_public')
                            return hash_client(proj/'build/vex_public')
                        oracle=w/'vex-parent'
                        if not oracle.exists():
                            oracle.mkdir()
                            env=dict(os.environ,GIT_INDEX_FILE=str(w/'parent.index'))
                            def index(*args):
                                return sp.check_output(['git','-C',src,*args],env=env,text=True).strip()
                            index('read-tree',node['tree'])
                            index('apply','--cached',r/'undo-vex.patch')
                            assert index('write-tree')==manifest['vex']['oracle']['tree']
                            index('checkout-index','--all','--prefix='+str(oracle)+'/')
                        prev=client(w/('parent-'+shape),oracle)
                        changed=client(probe,src)
                        save('public-'+shape,dict(previous=prev,entry=changed))
                        assert prev==changed
                    body=get('objdump','-d','--disassemble=X86_writeImmediateOutput',binary)
                    nm=[v for v in get('nm','-S','--defined-only',binary).splitlines() if v.endswith(' X86_writeImmediateOutput')]
                    save('imm-link-'+tag+'-'+shape,dict(nm=nm,body=sha(body[body.find('<X86_writeImmediateOutput>:'):].encode()),
                          memcpy=[v for v in body.splitlines() if 'memcpy' in v]))
                    if tag=='isolated':
                        name='X86_writeATT32Legacy'
                        funcs=[s for s in get('nm','-S','--defined-only',binary).splitlines()if s.endswith(' '+name)]
                        assert len(funcs)==1 and int(funcs[0].split()[1],16)==2658
                        dis=get('objdump','-d','--disassemble='+name,binary)
                        assert '<'+name+'>:' in dis
                        save('legacy-'+shape,dict(nm=funcs,body=sha(dis[dis.index('<'+name+'>:'):].encode()),
                             memcpy=[v for v in dis.splitlines() if 'memcpy' in v]))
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
                if shape=='mixed-static':
                    prefix=w/'install'
                    run('cmake','--install',b,'--prefix',prefix)
                    installed=probe/'installed'
                    installed.mkdir(exist_ok=True)
                    (installed/'CMakeLists.txt').write_text(
                        'cmake_minimum_required(VERSION 3.22)\nproject(installed C)\n'
                        'find_package(capstone REQUIRED CONFIG)\n'
                        'add_executable(installed ../probe.c)\n'
                        'target_link_libraries(installed PRIVATE capstone::capstone_static m)\n')
                    ib=probe/'installed-build'
                    run('cmake','-S',installed,'-B',ib,'-G','Ninja','-DCMAKE_PREFIX_PATH='+str(prefix),
                        '-DCMAKE_C_COMPILER=clang','-DCMAKE_BUILD_TYPE=Release')
                    run('cmake','--build',ib,'--parallel','4')
                    assert '__wrap_X86_get_op_access' not in get('nm','--defined-only',ib/'installed')
                    assert '__wrap_X86_option' not in get('nm','--defined-only',ib/'installed')
                    assert 'X86_decodeATT32Record' not in get('nm','--defined-only',ib/'installed')
                    assert '__wrap_X86_getInstructionAfterExtensions' not in get('nm','--defined-only',ib/'installed')
                    assert '__wrap_X86_get_insn_id' not in get('nm','--defined-only',ib/'installed')
                    assert get(ib/'installed')==result
            table_hash={}
            if tag!='base' and kind=='static' and profile not in ('reduced','diet'):
                driver=src/'suite/synctools/x86_access_rows.c';exe=w/('rows.exe' if os.name=='nt' else 'rows')
                if os.name=='nt':
                    runtime='/MT' if 'CAPSTONE_BUILD_STATIC_MSVC_RUNTIME:BOOL=ON' in (b/'CMakeCache.txt').read_text() else '/MD'
                    run('cl','/nologo','/std:c11','/O2',runtime,'/DCAPSTONE_HAS_X86','/DX86_VERIFY_ACCESS_ROWS','/I'+str(src/'include'),driver,b/'capstone.lib','/Fo:'+str(w/'rows.obj'),'/Fe:'+str(exe))
                else:
                    run('gcc' if profile=='gcc' else 'clang','-std=c11','-O2','-DCAPSTONE_HAS_X86','-DX86_VERIFY_ACCESS_ROWS','-I',src/'include',driver,b/'libcapstone.a','-lm','-o',exe)
                assert list(map(int,get(exe).split()))==[15297,166]
                table_hash['canonical']=sha((src/'arch/X86/X86GenOpcodeAccess.inc').read_bytes())
            scan=carries('-DX86_I386_PUBLIC_VEX2_SCAN');assert not scan
            mixed=bool(carries('-DCAPSTONE_X86_MIXED_ITERATOR'))
            assert not mixed or (linux and profile=='clang' and shape in ('mixed-static','mixed-static-lld','mixed-static-gc')),(tag,shape,mixed,numeric)
            image=sha((b/'libcapstone.a').read_bytes()) if kind=='static' and os.name!='nt' and config=='Release' else None
            native_byte=scope and host=='x86_64'
            states=0
            darwin=ar_identity(b/'libcapstone.a')['sha_without_member_times'] if image and sys.platform=='darwin' else None
            vex={}
            for priv in ([False,True] if kind=='static' else [False]):
                exe=compile_client(b,kind,r/'packed.c','packed-'+str(priv),priv)
                diag=list(map(int,get(exe).split()))
                assert len(diag)==4 and diag[2] in (1,2) and diag[0]==316*diag[2],(shape,diag)
                vex['fixed' if priv else 'public']=diag
            rows[shape]=dict(access_check=tag=='isolated',vex=vex,byte=native_byte,states=states,darwin=darwin,archive=image,table_hash=table_hash,scan=scan,direct=direct,mixed=mixed,numeric=numeric,public_record=applied,signatures=signatures,selected=selected,records=z,flags=flags,storage=storage,active=active,printer_modes=True);save("partial-"+tag,rows)
        if linux and host=='x86_64' and profile=='clang':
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
        if tag=='isolated':
            test=w/'mixed-static'
            run('cmake','-S',src,'-B',test,'-DCAPSTONE_BUILD_CSTEST=ON')
            run('cmake','--build',test,'--parallel','4')
            xml=w/'ctest.xml'
            run('ctest','--test-dir',test,'--parallel','4','--output-on-failure','--output-junit',xml)
            import xml.etree.ElementTree as ET
            cases=ET.parse(xml).findall('.//testcase'); names={x.attrib['name'] for x in cases}
            assert len(cases)>80 and {'unit_x86_reg_access','unit_x86_opcode_access_rows','unit_x86_att_register_forms_generator','unit_x86_att_register_records'}<=names
            verifier=test/'tests/unit/x86_access_rows_check'
            assert verifier.is_file() and '__wrap_X86_get_op_access' not in get('nm','--defined-only',verifier)
            assert get(verifier)=='15297 166'
            # Inject a stale row in the test fixture and verify that it cannot certify itself.
            data=src/'arch/X86/X86GenOpcodeAccess.inc'
            text=data.read_text()
            generator=w/'generate-access'
            run('clang','-std=c11','-O2','-DCAPSTONE_HAS_X86','-I',src/'include',
                src/'suite/synctools/x86_access_rows.c',test/'libcapstone.a','-lm','-o',generator)
            assert sp.check_output([generator]).decode()==text
            row='X86_ACCESS_ENTRY(UINT64_C(0x0), 2, 1, 1, 0, 0, 0)'
            assert text.count(row)==1
            data.write_text(text.replace(row,row.replace(', 2, 1, 1',', 1, 1, 1')))
            run('cmake','--build',test,'--parallel','4','--target','x86_access_rows_check')
            bad=sp.run([verifier],capture_output=True,text=True)
            assert bad.returncode==4
            data.write_text(text)
            form=src/'arch/X86/X86GenATTAccessRows.inc'
            original=form.read_text()
            form.write_text(original.replace('UINT64_C(0x0)', 'UINT64_C(0x1)', 1))
            broken=sp.run([sys.executable,src/'suite/synctools/x86_att_register_forms.py','--check'],
                          capture_output=True,text=True)
            assert broken.returncode and str(form.relative_to(src)) in broken.stderr
            form.write_text(original)
            import re
            table=src/'arch/X86/X86GenATT32VexRegister.inc'
            planned=table.read_text()
            unit=test/'tests/unit/x86_att_register_records_check'
            assert 'X86_decodeATT32Record' not in get('nm','--defined-only',unit)
            run(unit)
            table.write_text(re.sub(r'UINT32_C\(0x[0-9a-f]{8}\)', 'UINT32_C(0x00000000)',planned,count=1))
            run('cmake','--build',test,'--parallel','4','--target','x86_att_register_records_check')
            broken_record=sp.run([unit],capture_output=True,text=True)
            assert broken_record.returncode==3 and 'Stale PE32 AT&T SIMD register plan' in broken_record.stderr
            table.write_text(planned)
            run('cmake','--build',test,'--parallel','4','--target','x86_att_register_records_check')
            run(unit)
            save('suite',dict(tests=len(cases),verified='unit_x86_opcode_access_rows',
                skipped=[x.attrib['name'] for x in cases if x.find('skipped') is not None],
                stale_row=bad.returncode,stale_record=broken_record.returncode,diagnostic=bad.stderr.strip()))
        results[tag]=rows;save('verified-'+tag,rows)
    save('complete',dict(complete=True,host=host,profile=profile,source=manifest,results=results))
finally:
    count=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);save('cleanup',dict(removed=not w.exists(),bytes=count))
