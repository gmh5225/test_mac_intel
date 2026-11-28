from pathlib import Path
import json, os, shlex, subprocess as sp

def probe(tool_dir, source, build, temp, stage, texts, save):
    rows=json.loads((build/'compile_commands.json').read_bytes())
    row=next(c for c in rows if Path(c['file']).name=='MipsMapping.c')
    compiler=shlex.split(row['command'])
    original=Path(row['file'])
    code=original.read_text()
    signature='static unsigned Mips_map_op_index(const MCInst *MI, unsigned OpNum)\n{\n'
    assert code.count(signature)==1
    src=temp/'proj-mapping.c'
    src.write_text(code.replace(signature,'''static unsigned long long projections, zero_slot, short_record;
static int count_projections = 1;
'''+signature+'''	if (count_projections) {
		++projections;
		if (OpNum == 0)
			++zero_slot;
		else if (MCInst_getNumOperands(MI) - 2U <= 1U)
			++short_record;
	}
''')+'''
#include <limits.h>
#include <stdlib.h>

__attribute__((destructor)) static void finish_projection_counts(void)
{
	if (count_projections)
		fprintf(stderr, "%llu %llu %llu\\n", projections, zero_slot, short_record);
}

static __attribute__((noinline)) unsigned project(const MCInst *mi, unsigned n)
{
	return Mips_map_op_index(mi, n);
}

int mips_projection_domain(void)
{
	MCInst mi = {0};
	unsigned long long checked = 0, adjusted = 0, digest = 1469598103934665603ULL;
	count_projections = 0;
	for (unsigned opcode = 0; opcode < INSTRUCTION_LIST_END; ++opcode) {
		mi.Opcode = opcode;
		for (unsigned size = 0; size <= UCHAR_MAX; ++size) {
			mi.size = size;
			unsigned count = Mips_getRegisterListCount(&mi);
			for (unsigned j = 0; j < MAX_MC_OPS + 3; ++j) {
				unsigned n = j <= MAX_MC_OPS ? j : UINT_MAX - (j - MAX_MC_OPS - 1);
				unsigned expected = count == 0 ? n : (n < count ? 0 : n - count + 1);
				unsigned actual = project(&mi, n);
				if (expected != actual)
					return 1;
				++checked;
				adjusted += actual != n;
				digest = (digest ^ actual) * 1099511628211ULL;
			}
		}
	}
	printf("%llu %llu %llu\\n", checked, adjusted, digest);
	return 0;
}
''')
    obj=temp/'projection.o'
    compiler[compiler.index('-c')+1]=str(src)
    compiler[compiler.index('-o')+1]=str(obj)
    sp.run([*compiler, '-I'+str(original.parent), '-I'+str(source)],cwd=row['directory'],check=True)
    lib,=build.rglob('libcapstone.a')
    unit=temp/'proj-main.c';unit.write_text('extern int mips_projection_domain(void);\nint main(void){return mips_projection_domain();}\n')
    exe=temp/'proj-domain'
    sp.run([os.environ.get('CC','cc'),unit,obj,lib,'-o',exe],check=True)
    domain=list(map(int,sp.check_output([exe],text=True).split()))
    assert len(domain)==3 and domain[0]>40000000 and domain[1]>50000
    exe=temp/'proj-real'
    sp.run([os.environ.get('CXX','c++'),'-O2','-std=c++17','-I'+str(source/'include'),tool_dir/'riscv_options.cpp',obj,lib,'-o',exe],check=True)
    calls={}
    for name,f in texts.items():
        for mode in range(6):
            args=['mips64el',f,str(mode),'1']
            traced=sp.run([exe,*args],capture_output=True,text=True,check=True)
            expected=sp.check_output([build/'rv_time',*args],text=True)
            assert traced.stdout.split()[2:]==expected.split()[2:]
            counts=list(map(int,traced.stderr.split()))
            assert len(counts)==3 and counts[0]>=counts[1]+counts[2]
            if mode==2:assert counts[1] and counts[2]
            calls[name+'/'+str(mode)]=counts
    save('projection-'+stage,dict(domain=domain,calls=calls))

