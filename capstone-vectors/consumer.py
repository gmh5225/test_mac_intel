"""Compare validated length consumption, a precomputed pair and omitting only client text use in one ELF."""
import hashlib, json, os, platform, random, statistics, subprocess as sp
def one(source, old, new):
    assert source.count(old) == 1, old
    return source.replace(old, new)

def instrument(source):
    a = source.index('static void text_value(')
    b = source.index('template<auto Next>', a)
    source = source[:a] + '''static char reader;
static const uint8_t *image_base;
static std::vector<uint16_t> lengths;
static uint64_t text_sum;
static_assert(sizeof(((cs_insn *)0)->mnemonic) <= 256 && sizeof(((cs_insn *)0)->op_str) <= 256);

static uint64_t text_value(const char *s, size_t n) {
  return n + (n ? static_cast<unsigned char>(s[n - 1]) : 0);
}
static void consume_text(Result &r, const uint8_t *code, const cs_insn *insn) {
  if (reader == 'z') return;
  size_t m, o;
  if (reader == 'h') {
    const uint16_t saved = lengths[code - image_base];
    m = saved >> 8;
    o = saved & 255;
  } else {
    m = std::strlen(insn->mnemonic);
    o = std::strlen(insn->op_str);
    if (reader == 'w') {
      lengths[code - image_base] = uint16_t((m << 8) | o);
      text_sum += text_value(insn->mnemonic, m) + text_value(insn->op_str, o);
    }
  }
  r.values += text_value(insn->mnemonic, m) + text_value(insn->op_str, o);
}

''' + source[b:]
    source = one(source, 'text_value(result, insn->mnemonic);\n        text_value(result, insn->op_str);',
                 'consume_text(result, bytes + offset, insn);')
    source = one(source, '    Result warm=run(1);', '''    image_base = bytes.data();
    lengths.resize(bytes.size());
    reader = 'w';
    Result reference = run(1);
    const char *choice = std::getenv("CS_READ_KIND");
    if (!choice || !choice[0] || choice[1] || !std::strchr("abhz", choice[0])) return 10;
    reader = choice[0] == 'b' ? 'a' : choice[0];
    Result warm=run(1);
    if (reference.boundaries != warm.boundaries || reference.instructions != warm.instructions ||
        reference.rejected != warm.rejected ||
        reference.values != warm.values + (reader == 'z' ? text_sum : 0)) return 11;''')
    source = one(source, 'if(warm.instructions*reps!=timed.instructions', 'if(warm.values*reps!=timed.values || warm.instructions*reps!=timed.instructions')
    return source

def collect(r,w,src,build,lib,iced,flags,save,manifest,cases):
    sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
    normal=w/'runner';host=platform.machine();image=json.loads((r/'base-images.json').read_bytes())[host]
    assert sha(lib)==image['archive'] and sha(normal)==image['score_program']
    cpp=w/'consumer.cpp';cpp.write_text(instrument((w/'driver.cpp').read_text()));probe=w/'consumer'
    sp.run(['clang++','-O3','-DNDEBUG','-std=c++17','-I',src,'-I',src/'include',cpp,lib,iced,*flags,'-o',probe],check=True)
    rng=random.Random(6134);data={};full_mask=(1<<64)-1
    def invoke(exe,engine,mode,n,f,idx,bits,kind):
        return list(map(int,sp.check_output([exe,engine,str(mode),str(n),f,idx,bits],env=dict(os.environ,CS_READ_KIND=kind),text=True).split()))
    for sample in ('openssl-ifma','jpeg-avx2-i386','putty-32-0.85','libmvec-amd64'):
        for mode in (1,2):
            _,f,idx,bits=cases[sample+'/'+str(mode)]
            for engine in ('capstone','private'):
                warm={}
                for kind in ('a','b','h','z','f'):
                    e='fast' if kind=='f' else engine
                    warm[kind]=invoke(probe,e,mode,1,f,idx,bits,'a' if kind=='f' else kind)
                    if kind in ('a','f'):assert warm[kind][2:]==invoke(normal,e,mode,1,f,idx,bits,'a')[2:]
                assert warm['a'][2:]==warm['b'][2:]==warm['h'][2:]
                assert all(x[2:5]==warm['a'][2:5] for x in warm.values()) and warm['a'][5]!=warm['z'][5]
                reps=max(3,min(1500,1+int(9e6/min(v[0] for v in warm.values()))))
                rounds=[]
                for block in range(17):
                    kinds=list(warm);rng.shuffle(kinds);times={}
                    for k in kinds+kinds[::-1]:
                        e='fast' if k=='f' else engine
                        v=invoke(probe,e,mode,reps,f,idx,bits,'a' if k=='f' else k)
                        assert v[2]==warm[k][2]*reps and v[3]==warm[k][3]*reps and v[5]==(warm[k][5]*reps)&full_mask
                        if 'boundary' not in times:times['boundary']=v[4]
                        assert times['boundary']==v[4]
                        z=times.setdefault(k,[0,0]);z[0]+=v[0];z[1]+=v[1]
                    del times['boundary'];rounds.append(times)
                key='/'.join((sample,str(mode),engine))
                data[key]=dict(records=warm['a'][2],repeats=reps,warm=warm,blocks=rounds)
                save('client-times',data)
    assert len(data)==16
    save('complete',dict(complete=True,source=manifest,host=host,archive=sha(lib),iced_archive=sha(iced),runner=sha(normal),probe=sha(probe),consumer_source=sha(cpp),rows=len(data)))

