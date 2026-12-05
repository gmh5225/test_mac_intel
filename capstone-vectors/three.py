from collections import defaultdict
from pathlib import Path
import hashlib
import json
import platform
import re
import shutil
import subprocess as sp

from pe_vectors import prepare


def execute(*args):
    return sp.check_output(args, text=True).strip()


def measured_source(r, w, name):
    code = (r/name).read_text()
    call = '    Result timed=run(reps);'
    assert code.count(call) == 1
    code = '#include <valgrind/callgrind.h>\n' + code.replace(call, '    CALLGRIND_ZERO_STATS;\n' + call + '\n    CALLGRIND_DUMP_STATS_AT("measured decode");')
    f = w/name
    f.write_text(code)
    return f


def cost(w, exe, name, mode, data, index):
    args = [exe,name,str(mode),'1',data,index,'32']
    native = list(map(int,execute(*args).split()))
    dump = w/'callgrind'
    row = list(map(int,execute('valgrind','--quiet','--tool=callgrind','--instr-atstart=yes',
                 '--callgrind-out-file='+str(dump),'--log-file='+str(w/'valgrind.log'),*args).split()))
    assert native[2:] == row[2:] and row[3] == 0 and row[2] > 0
    profile, = [f for f in w.glob('callgrind.*') if 'measured decode' in f.read_text()[:4000]]
    names = {}; counts = defaultdict(int); current = ''; positions = 1; arc = False; total = 0
    for line in profile.read_text().splitlines():
        if line.startswith('positions:'):
            positions = len(line.split())-1
        elif line.startswith('totals:'):
            total = int(line.split()[1])
        elif line.startswith(('fn=','cfn=')):
            key = line.split('=',1)[1]
            match = re.fullmatch(r'\((\d+)\)(?: (.+))?',key)
            if match:
                key = match[1]
                if match[2]: names[key] = match[2]
            if line.startswith('fn='): current = key
        elif line.startswith(('calls=','jump=','jcnd=')):
            arc = True
        elif re.match(r'^[0-9*+-]',line):
            fields = line.split()
            if not arc and len(fields)>positions: counts[current] += int(fields[positions])
            arc = False
    assert 0 < total == sum(counts.values())
    top = sorted(([v,names.get(k,k).replace(str(w),'<build>')] for k,v in counts.items() if v),reverse=True)
    profile.unlink(); dump.unlink()
    return dict(domain=row[2:5],output=row[5],total=total,per_record=round(total/row[2],3),functions=top)


def census(w, exe, data, index, syntax, detailed):
    lines = execute(exe,data,index,syntax,'detail' if detailed else 'text').splitlines()
    records, fallback, calls, digest = map(int,lines[0].split())
    shapes=[]; formats={}
    for line in lines[1:]:
        group, *fields = line.split('\t')
        if group == 'op':
            encoding,name,shape,full,number = fields
            shapes.append([encoding,name,shape,int(full),int(number)])
        else:
            assert group == 'format'
            key,n=fields
            formats[bytes.fromhex(key).decode('ascii')]=int(n)
    assert sum(v[-1] for v in shapes)==records and sum(v[-1]*v[-2] for v in shapes)==fallback and sum(formats.values())==calls
    return dict(records=records,full_printer=fallback,format_calls=calls,digest=digest,shapes=shapes,formats=formats)


def group(r,w,base,build,lib,ice_lib,flags,save,m,cases):
    read=lambda f:json.loads(f.read_bytes())
    digest=lambda f:hashlib.sha256(f.read_bytes()).hexdigest()
    run=lambda *a,**kw:sp.run(a,check=True,**kw)
    meta=prepare(w,read(r/'pe-inputs.json')); spec=read(r/'source.json')
    ice=r.parent/'iced-source'
    assert execute('git','-C',ice,'rev-parse','HEAD')==m['iced_revision']
    gas=w/'gas';gas.mkdir()
    manifest=(r/'Cargo.toml').read_text().replace('ICED_ROOT',str(ice))
    (gas/'Cargo.toml').write_text(manifest.replace('"intel"','"gas"'))
    rust=(r/'iced.rs').read_text();assert rust.count('IntelFormatter')==3
    (gas/'iced.rs').write_text(rust.replace('IntelFormatter','GasFormatter')+(r/'gas-smoke.rs').read_text())
    shutil.copy(r/'Cargo.lock',gas/'Cargo.lock')
    assert '1 passed' in sp.check_output(['cargo','test','--release','--locked','--lib'],cwd=gas,text=True)
    run('cargo','build','--release','--locked',cwd=gas)
    syntax_lib={'intel':ice_lib,'att':gas/'target/release/libiced_compare.a'}
    corpus={key:w/(key+'.tsv') for key in meta['sets']};data=w/'libjpeg-pe32.text'
    profiles={};bound={};fingerprints={};counts={};clean_domains={};sources={};iced_bins={}
    def profile(f,name,mode,syntax,sample,key):
        v=cost(w,f,name,mode,data,corpus[sample]);assert bound.setdefault(sample,v['domain'])==v['domain']
        profiles[sample+'/'+syntax+'/'+str(mode)+'/'+key]=v
        save('profiles',profiles)
    for syntax,archive in syntax_lib.items():
        exe=w/('standalone-'+syntax);driver='intel-only.cpp' if syntax=='intel' else 'gas-only.cpp'
        run('clang++','-O3','-DNDEBUG','-std=c++17',measured_source(r,w,driver),archive,*flags,'-o',exe)
        exe.chmod(0o555);iced_bins[syntax]=exe;fingerprints[syntax]=digest(exe)
        assert ' cs_disasm_iter' not in execute('nm','--defined-only',exe)
        run('clang++','-O3','-DNDEBUG','-std=c++17','-I',base,'-I',base/'include','-c',measured_source(r,w,syntax+'-driver.cpp'),'-o',w/(syntax+'.o'))
        for sample in corpus:
            for mode in (1,2):
                profile(exe,'iced',mode,syntax,sample,'iced')
                if syntax=='intel':profile(exe,'fast',mode,syntax,sample,'fast')
    def build_library():
        run('cmake','--build',build,'--target','capstone_static','--parallel','4')
    def build_counter():
        run('clang++','-O2','-std=c++17','-I',base/'include',r/'census.cpp',lib,'-lm','-o',w/'census')
    for tag,node in spec.items():
        patch=r/(tag+'.patch');assert digest(patch)==node['sha256']
        assert execute('git','-C',base,'write-tree')==node['from_tree']
        run('git','-C',base,'apply','--index',patch)
        assert execute('git','-C',base,'write-tree')==node['tree']
        if tag=='scan':continue
        build_library();build_counter()
        dialects={'base':('intel','att'),'cursor':('intel',),'att':('att',)}[tag]
        for dialect in dialects:
            exe=w/('clean-'+dialect)
            run('clang++',w/(dialect+'.o'),lib,syntax_lib[dialect],*flags,'-o',exe)
            for sample in corpus:
                for mode in (1,2):
                    profile(exe,'capstone',mode,dialect,sample,tag)
                    q=census(w,w/'census',data,corpus[sample],dialect,mode==2)
                    assert q['full_printer']==q['format_calls']==0
                    key=sample+'/'+dialect+'/'+str(mode)
                    assert clean_domains.setdefault(key,[q['records'],q['digest']])==[q['records'],q['digest']]
        files={'arch/X86/X86IntelInstPrinter.c':('void X86_Intel_printInst(MCInst *MI, SStream *O, void *Info)\n{','extern void count_canonical_print(void); count_canonical_print();'),
               'arch/X86/X86ATTInstPrinter.c':('void X86_ATT_printInst(MCInst *MI, SStream *OS, void *info)\n{','extern void count_canonical_print(void); count_canonical_print();'),
               'SStream.c':('va_start(ap, fmt);','extern void count_stream_format(const char *); count_stream_format(fmt);')}
        for rel,(mark,addition) in files.items():
            f=base/rel;t=f.read_text();assert t.count(mark)==1
            f.write_text(t.replace(mark,mark+'\n\t'+addition))
        build_library();build_counter()
        for dialect in dialects:
            for sample in corpus:
                for mode in (1,2):
                    key=sample+'/'+dialect+'/'+str(mode)
                    q=census(w,w/'census',data,corpus[sample],dialect,mode==2)
                    assert clean_domains[key]==[q['records'],q['digest']] and q['full_printer']>0
                    counts[key+'/'+tag]=q
        save('census',counts)
        run('git','-C',base,'restore','--worktree','--',*files)
        assert not execute('git','-C',base,'diff','--name-only')
        sources[tag]=node
    assert all(digest(iced_bins[k])==v for k,v in fingerprints.items())
    assert len(counts)==16 and len(profiles)==28
    save('complete',dict(complete=True,isa=platform.machine(),source=spec,iced=m['iced_revision'],frozen=fingerprints,domains=bound,profile_count=len(profiles),census_count=len(counts),inputs=meta['dll']))

