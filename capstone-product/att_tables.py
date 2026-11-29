"""Hold the executable fixed while changing the layout of its AT&T printer data."""
from pathlib import Path
from elftools.elf.elffile import ELFFile
import hashlib
import json
import os
import random
import re
import runpy
import statistics
import struct
import subprocess as sp

def tables(source):
    src = (source/'arch/X86/X86GenAsmWriter.inc').read_text()
    generator = runpy.run_path(str(source/'suite/synctools/x86_mnemonic_sizes.py'))
    raw = {'mnemonics': generator['string_bytes'](src)}
    for i,fmt in enumerate('IHB'):
        name = 'OpInfo' + str(i)
        contents = re.search(r'\b'+name+r'\[\] = \{(.*?)\};',src,re.S)[1]
        vals = [int(v) for v in re.findall(r'^\s*(\d+)U,',contents,re.M)]
        assert 15000 < len(vals) < 15500
        raw[name] = struct.pack('<' + str(len(vals)) + fmt,*vals)
    return raw

def locate(exe, source):
    with exe.open('rb') as f:
        elf = ELFFile(f)
        sec = elf.get_section_by_name('.rodata')
        data = sec.data()
        addr = sec['sh_addr']
        res = {}
        for name, value in tables(source).items():
            at = data.find(value)
            assert at >= 0 and data.find(value,at+1)<0, (name,at,'unique ELF array required')
            res[name] = dict(address=addr+at,size=len(value),sha256=hashlib.sha256(value).hexdigest())
        return res

def modify(source):
    path=source/'arch/X86/X86GenAsmWriter.inc'
    s=path.read_text()
    a=s.index('  uint64_t Bits = 0;');b=s.index('  /* Mnemonic lengths:',a)
    assert s[a:b].count('OpInfo')==3
    header = '''
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static const uint32_t *study_low;
static const uint16_t *study_mid;
static const uint8_t *study_high;
static const uint64_t *study_words;
static const char *study_mnemonics;
static unsigned study_count;
static int study_word;

static void init_att_data(const uint32_t *lo, const uint16_t *mid,
                          const uint8_t *hi, const char *names, size_t n_names,
                          unsigned n_codes)
{
    unsigned no, l, m, h, wo, count, bytes, kind;
    const char *set = getenv("CAPSTONE_ATT_DATA_VIEW");
    if (!set || sscanf(set, "%u,%u,%u,%u,%u,%u,%u,%u",
                       &no,&l,&m,&h,&wo,&count,&bytes,&kind)!=8) abort();
    if ((count!=n_codes && count+8!=n_codes) || kind>1) abort();
    char *space = NULL;
    if (posix_memalign((void **)&space,2097152,bytes)) abort();
    if ((l%4)|(m%2)|(wo%8)) abort();
    if (no+n_names>bytes || l+4*count>bytes || m+2*count>bytes ||
        h+count>bytes || wo+8*n_codes>bytes) abort();
    memset(space,0,bytes);
    memcpy(space+no,names,n_names);
    memcpy(space+l,lo,4*count);
    memcpy(space+m,mid,2*count);
    memcpy(space+h,hi,count);
    uint64_t *words=(uint64_t *)(space+wo);
    for (unsigned i=0;i<n_codes;++i)
        words[i]=lo[i] | ((uint64_t)mid[i]<<32) | ((uint64_t)hi[i]<<48);
    study_low=(const uint32_t *)(space+l);
    study_mid=(const uint16_t *)(space+m);
    study_high=(const uint8_t *)(space+h);
    study_words=words;
    study_mnemonics=space+no;
    study_count=count;
    study_word=kind;
    if (getenv("CAPSTONE_ATT_CHECK_ADDR"))
        fprintf(stderr,"base=%p view=%s\\n",(void *)space,set);
}
'''
    lookup='''  if (!study_low) init_att_data(OpInfo0,OpInfo1,OpInfo2,AsmStrs,
                                   sizeof(AsmStrs),sizeof(OpInfo0)/sizeof(OpInfo0[0]));
  uint64_t Bits;
  if (opcode>=study_count)
    Bits = OpInfo0[opcode] | ((uint64_t)OpInfo1[opcode]<<32) | ((uint64_t)OpInfo2[opcode]<<48);
  else if (study_word)
    Bits = study_words[opcode];
  else
    Bits = study_low[opcode] | ((uint64_t)study_mid[opcode]<<32) | ((uint64_t)study_high[opcode]<<48);
'''
    s=header+s[:a]+lookup+s[b:]
    needle='SStream_concat0_n(O, AsmStrs+'
    assert s.count(needle)==1
    path.write_text(s.replace(needle, 'SStream_concat0_n(O, study_mnemonics+'))

def compare(work,cases,layouts,records,save):
    assert len(layouts)==2 and all(set(v)=={'mnemonics','OpInfo0','OpInfo1','OpInfo2'} for v in layouts.values())
    before=layouts['shipping'];after=layouts['base']
    sizes=[before['OpInfo0']['size']//4,after['OpInfo0']['size']//4]
    assert sizes==[15289,15297]
    origin=min(x['address'] for rows in layouts.values() for x in rows.values())&~(2097152-1)
    words=(max(x['address']+x['size']-origin for rows in layouts.values() for x in rows.values())+63)&~63
    size=(words+8*sizes[1]+4095)&~4095
    tags={'shipping':('shipping',{}),'corrected':('base',{})}
    meta={}
    for k,l in layouts.items():
        endpoints=sorted((z['address'],z['address']+z['size'])for z in l.values())
        assert all(x[1]<=y[0]for x,y in zip(endpoints,endpoints[1:]))
        for kind in (0,1):
            tag=('old'if k=='shipping'else 'new')+('-words' if kind else '-columns')
            pos=[l[x]['address']-origin for x in ('mnemonics','OpInfo0','OpInfo1','OpInfo2')]
            args=[*pos,words,l['OpInfo0']['size']//4,size,kind]
            tags[tag]=('study',{'CAPSTONE_ATT_DATA_VIEW':','.join(map(str,args))})
            meta[tag]=args
    save('data-views',dict(layouts=layouts,origin=origin,views=meta))
    os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})
    selected=[c for c in cases if c['selector']in (32,64)];assert len(selected)==6
    results={};all_addrs={}
    for c in selected:
        for mode in (4,5):
            key=c['name']+'/'+str(mode)
            def invoke(tag,n,trace=False):
                img,env=tags[tag]
                args=['setarch',os.uname().machine,'-R',work/(img+'.exe'),c['path'],str(c['selector']),str(mode),str(n),*([c['intervals']]if 'intervals'in c else [])]
                result=sp.run(args,env=dict(os.environ,NEVERD_PROBE_BOTH_CLOCKS='1',**env,**({'CAPSTONE_ATT_CHECK_ADDR':'1'} if trace else {})),capture_output=True,text=True,check=True)
                vals=list(map(int,result.stdout.split()))
                if trace and img=='study':
                    ptr=re.search(r'base=(0x[0-9a-f]+)',result.stderr)
                    assert ptr,(tag,c['name'],result.stderr)
                    addr=int(ptr[1],16);assert addr%2097152==0
                    all_addrs.setdefault(key,{})[tag]=addr
                assert len(vals)==6 and min(vals[0],vals[-1])>0
                return vals
            once={tag:invoke(tag,1,True)for tag in tags}
            assert len(set(all_addrs[key].values()))==1,(key,all_addrs[key])
            assert all(v[1:-1]==once['shipping'][1:-1]for v in once.values())
            reps=max(1,round(26000/min(v[0]for v in once.values())))
            expect=invoke('corrected',reps)[1:-1]
            gen=random.Random('att-addresses/'+key);order=list(tags);blocks=[]
            for i in range(35):
                gen.shuffle(order);trial={}
                for tag in order+order[::-1]:
                    z=invoke(tag,reps);assert z[1:-1]==expect,(key,tag)
                    pair=trial.setdefault(tag,[0,0]);pair[0]+=z[0];pair[1]+=z[-1]
                blocks.append(trial)
            results[key]=dict(reps=reps,cycles=blocks,fields=expect)
            save('timings',results);save('addresses',all_addrs)
    return len(results)

