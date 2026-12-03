#include <capstone/capstone.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
	cs_insn record;
	cs_detail detail;
	uint64_t flags;
	uint8_t access[6], found, has_access;
} output;

#ifdef MAPPING_LIBRARY
#include "arch/X86/X86Mapping.h"

int domain_open(cs_mode mode, csh *handle)
{
	return cs_open(CS_ARCH_X86, mode, handle) == CS_ERR_OK &&
	       ((cs_struct *)*handle)->x86_insn_lut != NULL;
}

void domain_close(csh handle)
{
	cs_close(&handle);
}

void domain_one(csh handle, unsigned id, unsigned flags, output *result)
{
	cs_struct *h = (cs_struct *)handle;
	uint32_t *lut = h->x86_insn_lut;
	cs_insn *insn = &result->record;
	cs_detail *d = &result->detail;
	memset(result, 0x5a, sizeof(*result));
	result->flags = UINT64_C(0x123456789abcdef);
	memset(result->access, 0, sizeof(result->access));
	d->groups_count = d->regs_read_count = d->regs_write_count = 0;
	d->x86.op_count = 0;
	d->x86.addr_size = 2u << ((flags >> 2) % 3);
	d->x86.operands[0].imm = (flags & 4) ? -78 : 0;
	h->detail_opt = (flags & 1) ? CS_OPT_ON : CS_OPT_OFF;
	insn->detail = (flags & 1) ? d : NULL;
	unsigned unmapped = 0x13579bd;
	insn->id = unmapped;
	if (!(flags & 2))
		h->x86_insn_lut = NULL;
	X86_get_insn_id(h, insn, id);
	result->found = insn->id != unmapped;
	const uint8_t *access = X86_get_op_access(h, id, &result->flags);
	result->has_access = access != NULL;
	if (access)
		for (size_t i = 0; i < sizeof(result->access) && access[i]; ++i)
			result->access[i] = access[i];
	h->x86_insn_lut = lut;
	insn->detail = NULL;
}
#else
#include <dlfcn.h>
#include <stdlib.h>

typedef struct {
	void *library;
	int (*open)(cs_mode, csh *);
	void (*one)(csh, unsigned, unsigned, output *);
	void (*close)(csh);
} client;

static int load(const char *path, client *c)
{
	c->library = dlopen(path, RTLD_LOCAL | RTLD_NOW);
	if (!c->library) return 0;
	c->open = dlsym(c->library, "domain_open");
	c->one = dlsym(c->library, "domain_one");
	c->close = dlsym(c->library, "domain_close");
	return c->open && c->one && c->close;
}

int main(int argc, char **argv)
{
	client first, second;
	if (argc != 3 || !load(argv[1], &first) || !load(argv[2], &second))
		return 2;
	unsigned checks = 0, mapped = 0, gaps = 0;
	const cs_mode widths[] = { CS_MODE_16, CS_MODE_32, CS_MODE_64 };
	for (size_t mode = 0; mode < 3; ++mode) {
		csh a, b;
		if (!first.open(widths[mode], &a) || !second.open(widths[mode], &b))
			return 3;
		for (unsigned flags = 0; flags < 12; ++flags) {
			for (unsigned index = 0; index <= 0x10400; ++index) {
				unsigned id = index == 0x10400 ? UINT32_MAX : index;
				output x, y;
				first.one(a, id, flags, &x);
				second.one(b, id, flags, &y);
				if (memcmp(&x, &y, sizeof(x))) {
					fprintf(stderr, "mode=%u flags=%u opcode=%u ids=%u/%u\n",
						(unsigned)widths[mode], flags, id, x.record.id, y.record.id);
					return 1;
				}
				++checks;
				if (x.found) ++mapped;
				else ++gaps;
			}
		}
		first.close(a);
		second.close(b);
	}
	printf("%u %u %u\n", checks, mapped, gaps);
	return 0;
}
#endif
