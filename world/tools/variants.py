"""Single-object crossovers, same client and archive order. Not for distribution."""
from pathlib import Path
import shlex
import shutil
import subprocess as sp

build = Path("build")
src = Path("capstone-base")
asm = Path("evidence")
cmds = sp.check_output(["ninja", "-C", "build/base", "-t", "commands", "capstone_static"], text=True).splitlines()


def compile_one(name, path, data, header=None):
    folder = build / name
    folder.mkdir(exist_ok=True)
    cmd = next(shlex.split(line) for line in cmds if line.endswith("/" + path))
    trial = folder / Path(path).name
    trial.write_text(data)
    if header:
        (folder / "X86WordDecode.h").write_text(header)
    obj = folder / (trial.name + ".o")
    sp.run(cmd[:cmd.index("-MD")] + ["-I" + str((src / path).parent), "-I" + str(src),
           "-c", trial, "-o", obj], check=True)
    return obj


def archive(name):
    return build / name / "libcapstone.a"


def get(lib, obj):
    return sp.check_output(["ar", "p", archive(lib), obj])


def link(name, objects=(), parent="base"):
    lib = archive(name)
    if objects:
        lib.parent.mkdir(exist_ok=True)
        shutil.copyfile(archive(parent), lib)
        sp.run(["ar", "rsD", lib, *objects], check=True)
        for obj in objects:
            assert get(name, obj.name) == obj.read_bytes()
        lib_list = lambda k: sp.check_output(["ar", "t", archive(k)])
        assert lib_list(name) == lib_list(parent)
    out = build / ("world-" + name)
    sp.run(["clang++-18", build / "client.o", lib, "-o", out], check=True)
    with (asm / (name + ".txt")).open("w") as f:
        for line in sp.check_output(["nm", "-nS", out], text=True).splitlines():
            if any(k in line for k in ("cs_disasm_iter", "_next", "cs_decode_full", "_getInstruction", "_printer")):
                print(line, file=f)
    if objects:
        lib.unlink()


from pathlib import Path
import ast

def project(srcdir):
    # Encode row properties in unused bits of the existing checked choices.
    data=(srcdir/'X86GenWordScan.inc').read_text()
    for bits in (32,64):
        text=(srcdir/f'X86GenWordTemplates{bits}.inc').read_text()
        def items(key):
            return [ast.literal_eval(line.strip().rstrip(',').replace('{','[').replace('}',']')) for line in text.split('/* '+key+' */')[1].split('\n\t},')[0].strip().splitlines()[1:]]
        def table(key):
            a=data.split('static const struct x86_scan'+str(bits))[1].split('/* '+key+' */')[1]
            return ast.literal_eval('['+a.split('{')[1].split('}')[0]+']')
        plans,rows=table('output_plans'),table('output_rows')
        rr,dd=items('word_rows'),items('word_details')
        assert all(text.split('/* '+key+' */')[1].split('{',1)[1].strip().startswith('{"",0},') for key in ('word_texts','word_wides'))
        assert len(rr)<=8192
        def tag(i,memory):
            assert i<8192
            if not i:return 0
            r=rr[i]
            d=dd[r[6]]
            if memory or any(r[1][2]+r[1][3]) or (r[4]&(3<<19)):return 0
            assert not any(m<<shift>>32 for _,shift,m in r[1])
            assert all(v[1]==376 for v in d[0][2:]) and not d[13] and d[12]<=3
            if not any(any(q)for q in r[1]):
                assert all(v[1]==376 for v in d[0])
                return 24576
            return 16384
        def put(key,v):
            nonlocal data
            x=data.index('/* '+key+' */',data.index('static const struct x86_scan'+str(bits)))
            a=data.index('{',x)+1
            e=data.index('}',a)
            data=data[:a]+',\n'.join(','.join(map(str,v[k:k+18]))for k in range(0,len(v),18))+data[e:]
        tags={}
        for plan in set(plans):
            for k in range(256):
                pos=(plan>>16)+(k&(plan>>8))
                index=rows[pos]
                flag=0 if index&32768 else tag(index,bool(plan&1 and k&24!=24))
                assert tags.setdefault(pos,flag)==flag
        put('output_rows',[v|tags.get(k,0)for k,v in enumerate(rows)])
        if bits==64:
            v=table('vex_rows')
            put('vex_rows',[i|tag(i&32767,bool(k&16))for k,i in enumerate(v)])
    return data

def transform(s,c,n):
    if n=='control':return s,c
    if 'tag' in n:
        c=c.replace('#include "X86GenWordScan.inc"',projection)
        s=s.replace('enum x86_output output)\n{\n	const uint32_t *plans', 'enum x86_output output, unsigned *flags)\n{\n	const uint32_t *plans')
        s=s.replace('return tables->word_rows + (choice & ~X86_ROW_TEXT_ONLY);','*flags=choice; return tables->word_rows + (choice & 8191);')
        s=s.replace('const x86_word_row **direct)','const x86_word_row **direct, unsigned *flags)')
        s=s.replace('*direct = tables->word_rows + (choice & ~X86_VEX_ZERO_SECOND);','*flags=choice; *direct = tables->word_rows + (choice & 8191);')
        s=s.replace('&encoding,\n					      NULL)', '&encoding,\n					      NULL,NULL)')
        s=s.replace('			const x86_word_row *row = X86_FUNCTION( ', '			unsigned flags=0; '+chr(92)+'\n			const x86_word_row *row = X86_FUNCTION( ')
        s=s.replace('parse)(tables, at, &parts, &encoding, output);','parse)(tables, at, &parts, &encoding, output,&flags);')
        s=s.replace('&encoding, &row);','&encoding, &row,&flags);')
        s=s.replace('x86_short_row(row, parts.word)','(flags & 16384)')
    if 'defer' in n:
        i=s.index('				parts.word |= ')
        j=s.index('				if (output == X86_DETAIL',i)
        z=s[i:j]
        s=s[:i]+s[j:]
        a=s.index('				} else {',i)
        b=s.index('					X86_FUNCTION(emit)',a)
        s=s[:b]+z+s[b:]
    if 'empty' in n:
        c=c.replace('X86_DIRECT, X86_SHORT','X86_DIRECT, X86_SHORT, X86_EMPTY')
        s=s.replace('writer == X86_SHORT;', 'writer == X86_SHORT || writer == X86_EMPTY;')
        s=s.replace('	X86_PATCH(0, x86_put_pair);','	if (writer!=X86_EMPTY){ X86_PATCH(0, x86_put_pair);')
        s=s.replace('	X86_PATCH(1, x86_put_pair);','	X86_PATCH(1, x86_put_pair); }')
        a=s.index('	if (writer == X86_GENERAL && control')
        s=s[:a]+'''	if (writer==X86_EMPTY) {
		char *to=insn->op_str;
		memset(to+32,0,sizeof(insn->op_str)-32);
		to=X86_FUNCTION(put_number)(to,number,(uint32_t)(control>>X86_CONTROL_STYLE),0);
		memset(to,0,32);
		return;
	}
'''+s[a:]
        a=s.index('					X86_FUNCTION(emit)',s.index('if (output == X86_DETAIL && ',s.index('#define X86_DEFINE_NEXT')))
        pred='flags & 8192' if 'tag' in n else 'x86_blank(row)'
        if 'tag' not in n:
            c=c.replace('#include "X86GenWordScan.inc"','WORD_INLINE bool x86_blank(const x86_word_row *row) { uint64_t head; memcpy(&head,row->slot,8); return head==0; }\n#include "X86GenWordScan.inc"')
        b='''					if ('''+pred+''') {
						X86_FUNCTION(emit)(insn,tables,at,&parts,&encoding,where,row,output,X86_EMPTY);
						return true;
					}
'''
        s=s[:a]+b.replace('\n',' '+chr(92)+'\n')+s[a:]
    if 'index' in n:
        s=s.replace('const uint64_t word = parts->word;\n	char *const start','const uint64_t word = compact ? (uint32_t)parts->word : parts->word;\n	char *const start')
        s=s.replace('(insn, tables, row, parts->word, number,','(insn, tables, row, compact ? (uint32_t)parts->word : parts->word, number,')
    return s,c
projection=project(Path('capstone-base/arch/X86') if Path('capstone-base/arch/X86').exists() else Path('capstone/arch/X86'))

link('base')
x86=src/'arch/X86'
s=(x86/'X86WordDecode.h').read_text()
c=(x86/'X86WordDecoder.c').read_text()
for name in ['control', 'tag', 'tagdefer', 'tagempty', 'tagdeferempty', 'empty', 'defer', 'index', 'tagindex', 'tagemptyindex']:
    h,source=transform(s,c,name)
    assert (s==h and source==c)==(name=='control')
    link(name,[compile_one(name,'arch/X86/X86WordDecoder.c',source,h)])
assert (build/'world-control').read_bytes()==(build/'world-base').read_bytes()
