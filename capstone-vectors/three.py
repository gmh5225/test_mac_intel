from pathlib import Path
from elftools.elf.elffile import ELFFile
from profile_corpus import deb_binary
import bisect,hashlib,io,json,platform,subprocess as sp

def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    rd=lambda p:json.loads(p.read_bytes())
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    src=rd(r/'source.json')['base']
    assert sp.check_output(['git','-C',base,'write-tree'],text=True).strip()==src['tree']
    sp.run(['clang','-O2','-std=c11','-I',base,'-I',base/'include','-c',r/'ties.c','-o',w/'wrap.o'],check=True)
    sp.run(['clang++','-O3','-std=c++17','-I',base/'include','-c',r/'split-timing.cpp','-o',w/'driver-foreign.o'],check=True)
    for name,extra in [('original',[]),('counted',[w/'wrap.o','-Wl,--wrap=MCInst_opIsTied,--wrap=MCInst_opIsTying'])]:
        sp.run(['clang++',w/'driver-foreign.o',*extra,lib,*flags,'-o',w/name],check=True)
    functions=[]
    with (w/'counted').open('rb') as stream:
        elf=ELFFile(stream)
        for sym in elf.get_section_by_name('.symtab').iter_symbols():
            if sym['st_info']['type']=='STT_FUNC' and sym['st_size'] and isinstance(sym['st_shndx'],int):
                functions.append((sym['st_value'],sym['st_size'],sym.name))
    functions.sort();starts=[x[0] for x in functions]
    observations={};fixtures={}
    for s in rd(r/'training.json'):
        arch=s['arch'];mode='aarch64' if arch=='arm64' else arch
        deb=w/(arch+'.deb')
        sp.run(['curl','-fsSL','--retry','3','--max-time','120',s['url'],'-o',deb],check=True)
        assert sha(deb)==s['package_sha256']
        data=deb_binary(deb,'ls');deb.unlink();sec=ELFFile(io.BytesIO(data)).get_section_by_name('.text')
        raw=w/(arch+'.text');raw.write_bytes(sec.data())
        fixtures[arch]=dict(package=s['package_sha256'],binary=hashlib.sha256(data).hexdigest(),text=sha(raw),address=sec['sh_addr'])
        for output in (0,1,2):
            runs=[]
            for reps in (1,2):
                args=[mode,raw,str(output),str(reps),str(sec['sh_addr'])]
                oracle=sp.check_output([w/'original',*args],text=True).split()[2:]
                measured=sp.run([w/'counted',*args],check=True,capture_output=True,text=True)
                assert measured.stdout.split()[2:]==oracle
                totals={}
                for line in measured.stderr.splitlines():
                    fields=line.split()
                    assert fields[0]=='TIE' and len(fields)==7,fields
                    pc=int(fields[1],16)-1
                    start,size,name=functions[bisect.bisect_right(starts,pc)-1]
                    assert start<=pc<start+size,(arch,hex(pc),name)
                    kind='tied' if fields[2]=='0' else 'tying'
                    vals=list(map(int,fields[3:]))
                    totals[name+'+'+hex(pc-start)+'/'+kind]=vals
                runs.append(dict(oracle=oracle,sites=totals))
            stats={}
            for site in runs[0]['sites'].keys()|runs[1]['sites'].keys():
                one=runs[0]['sites'].get(site,[0]*4);two=runs[1]['sites'].get(site,[0]*4)
                vals=[b-a for a,b in zip(one,two)]
                assert all(n>=0 for n in vals)
                if any(vals):stats[site]=vals
            observations[arch+'/'+str(output)]=dict(instructions=int(runs[1]['oracle'][0])-int(runs[0]['oracle'][0]),sites=stats,checks=[z['oracle'] for z in runs])
        raw.unlink()
    assert len(observations)==15 and len(fixtures)==5
    save('complete',dict(complete=True,source=src,program=sha(w/'original'),counted=sha(w/'counted'),archive=sha(lib),isa=platform.machine(),cases=observations,fixtures=fixtures))

