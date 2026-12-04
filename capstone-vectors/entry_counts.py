import hashlib, subprocess as sp

def instrument(r, w, base, build, lib):
    unit = base / 'arch/X86/X86MemoryFallback32.c'
    core = base / 'cs.c'
    original = {f: f.read_text() for f in (unit, core)}
    initial = hashlib.sha256(lib.read_bytes()).digest()
    def replace_once(text, old, new):
        assert text.count(old) == 1
        return text.replace(old, new)
    def rebuild():
        sp.run(['cmake', '--build', build, '--target', 'capstone_static', '--parallel', '4'], check=True)
    def declaration(symbol):
        return ('static uint64_t times_' + symbol + ';\nCAPSTONE_EXPORT uint64_t count_' +
                symbol + '(void) { return times_' + symbol + '; }\n')
    try:
        key = '/* The fixed-width iterator delegates uncommon encodings here. */'
        text = replace_once(original[unit], key, declaration('entry32') + key)
        key = '\t/* All register and memory miss handlers below produce Intel syntax. */'
        unit.write_text(replace_once(text, key, '\t++times_entry32;\n' + key))
        key = '/* Keep the full decoder'
        text = replace_once(original[core], key, declaration('generic_x86') + key)
        key = '\t\tMCInst_InitX86(&mci);'
        core.write_text(replace_once(text, key, '\t\t++times_generic_x86;\n' + key))
        rebuild()
        assert hashlib.sha256(lib.read_bytes()).digest() != initial
        sp.run(['clang', '-O2', '-shared', '-fPIC', '-I', base/'include', r/'export.c',
                '-Wl,--whole-archive', lib, '-Wl,--no-whole-archive', '-lm', '-o', w/'diagnostic.so'], check=True)
    finally:
        for f, data in original.items():
            f.write_text(data)
        rebuild()
        assert initial == hashlib.sha256(lib.read_bytes()).digest()

def measure(r, w, base, cases, save):
    exe = w/'count-entry'
    sp.run(['clang++','-O2','-std=c++17','-I',base/'include',r/'count-entry.cpp','-ldl','-o',exe], check=True)
    totals = {}
    for name in ('jpeg-avx2-i386', 'cpython-pe32'):
        _, data, index, bits = cases[name+'/0']
        for syntax in ('intel', 'att'):
            for details in (0, 1):
                key = '/'.join([name, syntax, str(details)])
                for label in ('entry32', 'generic_x86'):
                    args = [exe, w/'base.so', w/'diagnostic.so', data, index, bits, str(details),
                            'private', syntax, 'count_'+label]
                    lines = sp.check_output(args, text=True).splitlines()
                    head = lines[0].split('\t')
                    assert head[0] == 'TOTAL' and len(head) == 5
                    ok, bad, hits, bad_hits = map(int,head[1:])
                    assert ok > 0 and 0 <= hits <= ok and 0 <= bad_hits <= bad
                    row = totals.setdefault(key, {})
                    row[label] = [ok, bad, hits, bad_hits]
                assert row['entry32'][:2] == row['generic_x86'][:2]
                if syntax == 'att':
                    assert row['entry32'][2] <= row['generic_x86'][2]
                    assert row['entry32'][3] <= row['generic_x86'][3]
    save('fallback-counts', totals)
    (w/'diagnostic.so').unlink()

