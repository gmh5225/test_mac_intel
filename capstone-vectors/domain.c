#include <capstone/capstone.h>
#include <dlfcn.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef RTLD_FIRST
#define RTLD_FIRST 0
#endif

struct probe {
	void *library;
	cs_err (CAPSTONE_API *open)(cs_arch, cs_mode, csh *);
	cs_err (CAPSTONE_API *close)(csh *);
	cs_err (CAPSTONE_API *option)(csh, cs_opt_type, size_t);
	void (*map)(csh, cs_insn *, unsigned, unsigned);
	csh handle;
	cs_insn insn;
	cs_detail detail;
};
static int attach(struct probe *p, const char *path)
{
	p->library = dlopen(path, RTLD_NOW | RTLD_LOCAL | RTLD_FIRST);
	if (!p->library)
		return 1;
	p->open = dlsym(p->library, "cs_open");
	p->close = dlsym(p->library, "cs_close");
	p->option = dlsym(p->library, "cs_option");
	p->map = dlsym(p->library, "probe_detail_mapping");
	return !(p->open && p->close && p->option && p->map);
}
int main(int argc, char **argv)
{
	struct probe p[2] = {0};
	const cs_mode modes[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64,
		CS_MODE_32 | CS_MODE_X86_AMD, CS_MODE_64 | CS_MODE_X86_INTEL };
	uint64_t total = 0, accepted = 0;
	if (argc != 3 || attach(&p[0], argv[1]) || attach(&p[1], argv[2]))
		return 1;
	for (unsigned m = 0; m < sizeof(modes)/sizeof(*modes); ++m) {
		for (unsigned j = 0; j < 2; ++j)
			if (p[j].open(CS_ARCH_X86, modes[m], &p[j].handle))
				return 2;
		for (unsigned cached = 0; cached < 3; ++cached)
			for (unsigned detail = 0; detail < 2; ++detail) {
				for (unsigned j = 0; j < 2; ++j)
					if (p[j].option(p[j].handle, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF)) return 3;
				for (unsigned poison = 0; poison < 2; ++poison)
					for (unsigned id = 0; id < 65536; ++id) {
						for (unsigned j=0; j<2; ++j) {
							struct probe *v=&p[j];
							memset(&v->insn, poison ? 0xa5 : 0, sizeof(v->insn));
							memset(&v->detail, poison ? 0x5a : 0, sizeof(v->detail));
							v->insn.id = 0x12345678;
							v->insn.size = 1;
							v->insn.bytes[0] = 0x90;
							v->insn.detail = detail ? &v->detail : NULL;
							v->map(v->handle, &v->insn, id, cached);
							v->insn.detail = NULL;
						}
						if (memcmp(&p[0].insn,&p[1].insn,sizeof(cs_insn)) ||
						    memcmp(&p[0].detail,&p[1].detail,sizeof(cs_detail))) {
							fprintf(stderr,"mode=%u cache=%u detail=%u poison=%u opcode=%u id=%u/%u\n",
							    (unsigned)modes[m],cached,detail,poison,id,p[0].insn.id,p[1].insn.id);
							return 7;
						}
						++total;
						accepted += p[0].insn.id != 0x12345678;
					}
			}
		for (unsigned j = 0; j<2; ++j) if (p[j].close(&p[j].handle)) return 4;
	}
	printf("%"PRIu64" %"PRIu64"\n", total, accepted);
	for (unsigned j=0; j<2; ++j) dlclose(p[j].library);
	return 0;
}

