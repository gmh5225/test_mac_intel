from pathlib import Path
import hashlib,json,os,platform,shlex,shutil,subprocess as sp,tempfile
r=Path(__file__).resolve().parent;root=r.parent;s=root/'source';e=root/'evidence';e.mkdir(exist_ok=True);rd=lambda f:json.loads(f.read_bytes())
q=rd(r/'scoped.json');broad=rd(r/'broad.json');base=q['parent'];assert broad['parent']==base
def sha(data):return hashlib.sha256(data).hexdigest()
def run(*args,**kwargs):return sp.check_output([str(a)for a in args],text=True,**kwargs)
def put(n,z):(e/(n+'.json')).write_text(json.dumps(z,indent=2)+'\n')
def select(stage):
    run('git','-C',s,'restore','--source='+base,'--worktree','--staged','--','.')
    if stage!='base':
        row=rd(r/(stage+'.json'));patch=r/(stage+'.patch');assert sha(patch.read_bytes())==row['sha256']
        run('git','-C',s,'apply','--index',patch)
        assert run('git','-C',s,'write-tree').strip()==row['tree']
def main():
    w=Path(tempfile.mkdtemp());out={}
    try:
        assert run('git','-C',s,'rev-parse','HEAD').strip()==base
        for name,profile,others,diet in [('single','Release',[],False),('single-diet','Release',[],True),('mixed','Release',['X86','ARM','MIPS','PPC','RISCV'],False),('mixed-diet','Release',['X86','ARM','MIPS','PPC','RISCV'],True),('single-debug','Debug',[],False)]:
            select('base');b=w/'build'
            run('cmake','-S',s,'-B',b,'-G','Ninja','-DCMAKE_BUILD_TYPE='+profile,'-DCAPSTONE_BUILD_MACOS_THIN=ON','-DCAPSTONE_ARCHITECTURE_DEFAULT=OFF','-DCAPSTONE_AARCH64_SUPPORT=ON','-DCAPSTONE_BUILD_DIET='+('ON' if diet else 'OFF'),'-DCAPSTONE_BUILD_CSTEST=OFF','-DCAPSTONE_BUILD_CSTOOL=OFF','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON',*['-DCAPSTONE_'+arch+'_SUPPORT=ON'for arch in others])
            cmd=next(z for z in rd(b/'compile_commands.json')if Path(z['file']).name=='AArch64Mapping.c');args=shlex.split(cmd['command'])
            active=any('CAPSTONE_AARCH64_DEDICATED_SCAN' in v for v in args) and platform.system()=='Darwin' and platform.machine()=='arm64'
            obj=b/args[args.index('-o')+1];results={};sections={}
            for stage in ('base','scoped','broad','previous'):
                select(stage);run('cmake','--build',b,'--target',obj.relative_to(b),'--parallel','3')
                raw=obj.read_bytes();results[stage]=sha(raw)
                if raw[:4]==b'\x7fELF':
                    import struct
                    off=struct.unpack_from('<Q',raw,40)[0];ents,num,strings=struct.unpack_from('<HHH',raw,58)
                    assert raw[4:6]==bytes([2,1]) and ents==64
                    headers=[struct.unpack_from('<IIQQQQIIQQ',raw,off+i*ents) for i in range(num)]
                    names=raw[headers[strings][4]:headers[strings][4]+headers[strings][5]]
                    sizes={}
                    for ix,typ,flags,addr,offset,length,*_ in headers:
                        key=names[ix:names.index(0,ix)].decode()
                        if key and typ!=8:sizes[key]=[length,sha(raw[offset:offset+length])]
                    sections[stage]=sizes
            out[name]=dict(active=active,hashes=results,sections=sections,compiler=args[0],defines=[v for v in args if v.startswith('-D')])
            put('compiled-profiles',out);shutil.rmtree(b)
        put('profile-result',dict(complete=True,source=q,broad=broad,host=platform.platform(),cc=run(os.getenv('CC','cc'),'--version'),profiles=out))
    finally:
        select('base')
        n=sum(f.stat().st_size for f in w.rglob('*')if f.is_file()and not f.is_symlink());shutil.rmtree(w);put('profile-cleanup',dict(removed=not w.exists(),bytes=n))
if __name__=='__main__':main()

