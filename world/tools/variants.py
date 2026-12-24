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
def transform(s,c,n):
    if n=='control':return s,c
    # Diagnostic specializations. Conditions proved over every reachable
    # direct selector of the pinned revision; never extend to general rows.
    if 'plain' in n or 'select' in n:
        c=c.replace('X86_DIRECT, X86_SHORT, X86_NO_SLOTS','X86_DIRECT, X86_SHORT, X86_NO_SLOTS, X86_PLAIN')
        s=s.replace('writer == X86_SHORT || writer == X86_NO_SLOTS;', 'writer == X86_SHORT || writer == X86_NO_SLOTS || writer == X86_PLAIN;')
        s=s.replace('	memcpy(start + record->number, &number, 8);', '	if (writer != X86_PLAIN) memcpy(start + record->number, &number, 8);')
        s=s.replace('	to = X86_FUNCTION(put_number)(\n		to, number,','	if (writer != X86_PLAIN) to = X86_FUNCTION(put_number)(\n		to, number,')
        if 'select' in n:
            # Use the immediate length already decoded, not the detail row.
            condition='!parts.immediate_size'
        else:condition='!(row->control & X86_CONTROL_IMMEDIATE)'
        k=s.index('					X86_FUNCTION(emit)',s.index('						return true;',s.index('if (choice & X86_ROW_NO_SLOTS)')))
        body='''					if ('''+condition+''') {
						X86_FUNCTION(emit)(insn,tables,at,&parts,&encoding,where,row,output,X86_PLAIN);
						return true;
					}
'''
        s=s[:k]+body.replace('\n',' '+chr(92)+'\n')+s[k:]
    a=s.index('	const uint64_t number =',s.index('X86_FUNCTION(emit)'))
    b=s.index('	if (output == X86_DETAIL',a)
    expr='	uint64_t number;\n'
    if 'plain' in n or 'select' in n:
        expr+='	if (writer==X86_PLAIN) number=0; else '
    if 'addr' in n:
        expr+='''	if (writer==X86_DIRECT && output==X86_DETAIL) {
		const uint64_t value=WORD_CHOICE(control & X86_CONTROL_IMMEDIATE) ? (parts->word >> X86_WORD_IMMEDIATE & 255) : 0;
		number=WORD_CHOICE(control & X86_CONTROL_DISP) ? (uint64_t)disp : value;
	} else '''
    if 'short' in n or 'branch' in n:
        expr+='''	if (compact) {
		uint64_t raw;
		memcpy(&raw,code + parts->immediate_at,8);
		const uint32_t left=X86_CONTROL_LEFT(control), narrow=X86_CONTROL_NARROW(control);
		uint64_t extended=(uint64_t)((int64_t)(raw << left)>>left);
		if (writer==X86_NO_SLOTS) extended += WORD_CHOICE(control & X86_CONTROL_TARGET) ? next : 0;
		extended=extended << narrow >> narrow;
		number=WORD_CHOICE(control & X86_CONTROL_IMMEDIATE) ? extended : 0;
	} else '''
    expr+='number = X86_FUNCTION(number)(control, code, parts, disp, next);\n'
    s=s[:a]+expr+s[b:]
    if 'branch' in n:
        # The short nonempty number style is precisely comma or signed comma.
        s=s.replace('	to = X86_FUNCTION(put_number)(\n		to, number,', '''	if (writer != X86_SHORT || (row->control & X86_CONTROL_IMMEDIATE))
		to = X86_FUNCTION(put_number)(
		to, number,''')
    if 'fill' in n:
        # Only the ordinary writer and direct memory writer can be SIB.
        s=s.replace('const uint32_t prefix = (encoding->prefix', 'const uint32_t prefix = !special ? 0 : (encoding->prefix')
        s=s.replace('const uint32_t wide = X86_WIDE && !(word >> X86_WORD_ADSIZE & 1)', 'const uint32_t wide = X86_WIDE && (!special || !(word >> X86_WORD_ADSIZE & 1))')
        s=s.replace('parts->sib << 24 };','(compact ? 0 : parts->sib << 24) };')
    return s,c

from pathlib import Path
from collections import Counter
import ast
def props(srcdir):
    text=(srcdir/'X86GenWordScan.inc').read_text()
    for bits in (32,64):
        section=text.split('static const struct x86_scan'+str(bits))[1]
        def table(key):
            return ast.literal_eval('['+section.split('/* '+key+' */')[1].split('{')[1].split('}')[0]+']')
        t=(srcdir/('X86GenWordTemplates%d.inc'%bits)).read_text()
        def items(key):
            return [ast.literal_eval(line.strip().rstrip(',').replace('{','[').replace('}',']')) for line in t.split('/* '+key+' */')[1].split('\n\t},')[0].strip().splitlines()[1:]]
        rows,detail=items('word_rows'),items('word_details')
        primary=table('output_rows')
        seen=set(i for i in primary if i and i<32768)
        if bits==64:seen|=set(i&32767 for i in table('vex_rows') if i)
        counter=Counter()
        for i in seen:
            row=rows[i&8191]
            rec=detail[row[6]]
            ctl=row[4]
            st=ctl>>56
            number=ctl>>16&7
            left,narrow=ctl&63,ctl>>8&63
            counter[i>>13,number,left,narrow,st,rec[5]!=376]+=1
        assert len(seen)=={32:1025,64:2031}[bits]
        for writer,kind,left,narrow,style,live in counter:
            assert bool(kind)==live
            if not writer:
                assert kind in (0,1) or (kind,left,narrow)==(2,56,56)
            else:
                assert writer in {2,3}
                assert kind in ({0,2} if writer==2 else {0,2,6})
                if not kind: assert style==0
                if kind==6: assert writer==3

props(src/"arch/X86")
link('base')
x86=src/'arch/X86'
s=(x86/'X86WordDecode.h').read_text()
c=(x86/'X86WordDecoder.c').read_text()
for name in ['control', 'plain', 'fill', 'short', 'addr', 'addrshort', 'addrshortfill', 'plainaddrshortfill']:
    h,source=transform(s,c,name)
    assert (s==h and source==c)==(name=='control')
    link(name,[compile_one(name,'arch/X86/X86WordDecoder.c',source,h)])
assert (build/'world-control').read_bytes()==(build/'world-base').read_bytes()
