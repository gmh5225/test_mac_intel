from pathlib import Path
import difflib,hashlib,json,lzma,os,shutil,subprocess as sp,tempfile
root=Path.cwd();r=root/'capstone-vectors';o=root/'generator';c=root/'source';out=root/'evidence';out.mkdir()
w=Path(tempfile.mkdtemp(dir=os.environ['RUNNER_TEMP']));sha=lambda b:hashlib.sha256(b).hexdigest();src=json.loads((r/'gen-source.json').read_bytes());record=dict(complete=False,source=src)
def run(*a,cwd=None):sp.run(a,cwd=cwd,check=True)
def get(*a):return sp.check_output(a)
def save(n,x):(out/(n+'.json')).write_text(json.dumps(x,indent=2)+'\n')
try:
    assert get('git','-C',o,'rev-parse','HEAD').decode().strip()==src['base']
    assert get('git','-C',c,'rev-parse','HEAD').decode().strip()==src['capstone']
    b=w/'tblgen';run('cmake','-G','Ninja','-S',o/'llvm','-B',b,'-DCMAKE_BUILD_TYPE=Release','-DLLVM_TARGETS_TO_BUILD=RISCV','-DLLVM_INCLUDE_TESTS=OFF','-DLLVM_INCLUDE_EXAMPLES=OFF','-DLLVM_INCLUDE_BENCHMARKS=OFF','-DLLVM_INCLUDE_DOCS=OFF','-DLLVM_ENABLE_TERMINFO=OFF','-DLLVM_ENABLE_ZSTD=OFF','-DLLVM_ENABLE_ZLIB=OFF')
    run('cmake','--build',b,'--target','llvm-tblgen','--parallel','4')
    gen=b/'bin/llvm-tblgen';inc=o/'llvm/include';t=o/'llvm/lib/Target/RISCV';f='arch/RISCV/RISCVGenDisassemblerTables.inc'
    def emit(tag):
        path=w/(tag+'.inc');run(gen,'--printerLang=CCS','-gen-disassembler','-I',inc,'-I',t,t/'RISCV.td','-o',path)
        data=path.read_bytes();(out/(tag+'.inc.xz')).write_bytes(lzma.compress(data));return data
    a=emit('upstream');old=(c/f).read_bytes()
    patch=r/'generator.patch';assert sha(patch.read_bytes())==src['sha256'];run('git','-C',o,'apply','--index',patch);assert get('git','-C',o,'write-tree').decode().strip()==src['tree'];z=emit('corrected')
    diff=''.join(difflib.unified_diff(a.decode().splitlines(True),z.decode().splitlines(True),fromfile='a/'+f,tofile='b/'+f)).encode()
    assert diff;dfile=out/'generated.patch';dfile.write_bytes(diff)
    record.update(generated=dict(before=sha(a),after=sha(z),published=sha(old),patch=sha(diff),source_identity=a==old,generator=sha(gen.read_bytes()),lines=len(diff.splitlines())));save('generator',record)
    if a==old:(c/f).write_bytes(z)
    else:run('git','-C',c,'apply',dfile)
    import re
    fd='arch/RISCV/RISCVGenDirectDecoder.inc'
    gen_script=c/'suite/synctools/fixed_len_decoder.py'
    run('python3','-B',gen_script);run('python3','-B',gen_script,'--check')
    files=get('git','-C',c,'diff','--name-only').decode().splitlines()
    assert sorted(files)==sorted([f,fd]),files
    run('git','-C',c,'diff','--check')
    actual={'llvm':sha((c/f).read_bytes()),'direct':sha((c/fd).read_bytes())}
    assert actual=={'llvm': 'aa9625e89c10b753becd8ea5542fe41ebf5b89869b53658388602f4293fb4251', 'direct': 'a3b9abd93702fad820a97fa20696d4fa1a164f379f3ae89bf0859b3f0c5e82f6'},(actual,{'llvm': 'aa9625e89c10b753becd8ea5542fe41ebf5b89869b53658388602f4293fb4251', 'direct': 'a3b9abd93702fad820a97fa20696d4fa1a164f379f3ae89bf0859b3f0c5e82f6'})
    record['tables']=actual;record['capstone_file']=actual['llvm'];(out/'capstone.patch').write_bytes(get('git','-C',c,'diff','--binary','--full-index','--',f,fd))
    shutil.rmtree(b)
    checked=(c/fd).read_text()
    for impl in ('direct','table'):
        text=checked
        if impl=='table':
            for table in ('DecoderTableXCVbitmanip32','DecoderTableXCVsimd32'):
                start=text.index('static DecodeStatus direct_'+table+'(')
                begin=text.index('{',start)+1;end=text.index('\n}',begin)
                text=text[:begin]+'\n\treturn decodeInstruction_4('+table+', MI, insn, Address, Decoder);'+text[end:]
        (c/fd).write_text(text)
        for mode in ('Debug','Release'):
            cb=w/'capstone-build';run('cmake','-G','Ninja','-S',c,'-B',cb,'-DCMAKE_BUILD_TYPE='+mode,'-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_RISCV_SUPPORT=ON','-DCAPSTONE_BUILD_STATIC_LIBS=ON','-DCAPSTONE_BUILD_SHARED_LIBS=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_LEGACY_TESTS=OFF')
            run('cmake','--build',cb,'--target','capstone_static','--parallel','4');lib,=cb.rglob('libcapstone.a')
            for name,unit in [('corev',r/'corev-unit.c'),('scan',c/'tests/unit/riscv_scan_options.c')]:
                run('clang','-std=c11','-O2','-I',c/'include',unit,lib,'-o',w/name);run(w/name)
            record[impl+'-'+mode]=dict(encodings=416,scan_options=True)
    (c/fd).write_text(checked)
    record['complete']=True
finally:
    n=sum(f.stat().st_size for f in w.rglob('*') if f.is_file() and not f.is_symlink());shutil.rmtree(w);record['cleanup']=dict(removed=not w.exists(),bytes=n);save('generator',record)

