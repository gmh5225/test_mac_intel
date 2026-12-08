#include <assert.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <capstone/capstone.h>

extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);

enum {
	MEMORY,
	VECTOR,
	EVEX_MEMORY,
	EVEX_FMA,
	VEX_MISS,
	OUTPUT_MISS,
	FULL_DECODE,
	ROUTE_COUNT
};

enum { COUNT_BUCKETS = 9 };
static uint64_t queries[2][COUNT_BUCKETS], collisions[2][COUNT_BUCKETS];
static uint64_t forms[2][4][4], inspected, register_checks;

static void append_unique(uint16_t *regs, uint8_t *n, unsigned reg, unsigned lane)
{
	const unsigned count = *n;
	const unsigned bucket = count < COUNT_BUCKETS ? count : COUNT_BUCKETS - 1;
	++queries[lane][bucket];
	for (unsigned i = 0; i < count; ++i) {
		++register_checks;
		if (regs[i] == reg) {
			++collisions[lane][bucket];
			return;
		}
	}
	assert(count < sizeof(cs_regs) / sizeof(uint16_t));
	regs[count] = (uint16_t)reg;
	++*n;
}

static void inspect(csh handle, const cs_insn *insn)
{
	cs_regs before_read, before_write, real_read, real_write;
	uint8_t nr = insn->detail->regs_read_count, nw = insn->detail->regs_write_count;
	uint8_t actual_read, actual_write;
	const bool implicit = nr || nw;
	memcpy(before_read, insn->detail->regs_read, nr * sizeof(*before_read));
	memcpy(before_write, insn->detail->regs_write, nw * sizeof(*before_write));
	unsigned regs = 0, memory = 0;
	for (unsigned i = 0; i < insn->detail->x86.op_count; ++i) {
		const cs_x86_op *op = &insn->detail->x86.operands[i];
		if (op->type == X86_OP_REG) {
			++regs;
			if (op->access & CS_AC_READ)
				append_unique(before_read, &nr, op->reg, 0);
			if (op->access & CS_AC_WRITE)
				append_unique(before_write, &nw, op->reg, 1);
		} else if (op->type == X86_OP_MEM) {
			++memory;
			if (op->mem.segment)
				before_read[nr++] = (uint16_t)op->mem.segment;
			if (op->mem.base)
				append_unique(before_read, &nr, op->mem.base, 0);
			if (op->mem.index)
				append_unique(before_read, &nr, op->mem.index, 0);
		}
	}
	++forms[implicit][regs < 3 ? regs : 3][memory < 3 ? memory : 3];
	assert(cs_regs_access(handle, insn, real_read, &actual_read, real_write, &actual_write) == CS_ERR_OK);
	assert(actual_read == nr && actual_write == nw);
	assert(memcmp(before_read, real_read, nr * sizeof(*before_read)) == 0);
	assert(memcmp(before_write, real_write, nw * sizeof(*before_write)) == 0);
	++inspected;
}

static void print_counts(void)
{
	for (unsigned side = 0; side < 2; ++side)
		for (unsigned n = 0; n < COUNT_BUCKETS; ++n)
			printf("queries %u %u %" PRIu64 " %" PRIu64 "\n", side, n, queries[side][n], collisions[side][n]);
	for (unsigned implicit = 0; implicit < 2; ++implicit)
		for (unsigned reg = 0; reg < 4; ++reg)
			for (unsigned mem = 0; mem < 4; ++mem)
				printf("operands %u %u %u %" PRIu64 "\n", implicit, reg, mem, forms[implicit][reg][mem]);
	printf("summary %" PRIu64 " %" PRIu64 "\n", inspected, register_checks);
}

static uint64_t hash(uint64_t h, const void *value, size_t n)
{
	const uint8_t *p = value;
	while (n--)
		h = (h ^ *p++) * UINT64_C(1099511628211);
	return h;
}
int main(int argc, char **argv)
{
	assert(argc == 4);
	FILE *input = fopen(argv[1], "rb"), *index = fopen(argv[2], "r");
	assert(input && index && fseek(input, 0, SEEK_END) == 0);
	const long length = ftell(input);
	assert(length > 0 && fseek(input, 0, SEEK_SET) == 0);
	uint8_t *bytes = malloc(length);
	assert(bytes && fread(bytes, 1, length, input) == (size_t)length);
	assert(fclose(input) == 0);
	csh cs;
	assert(cs_open(CS_ARCH_X86, atoi(argv[3])==64 ? CS_MODE_64 : CS_MODE_32, &cs) == CS_ERR_OK);
	assert(cs_option(cs, CS_OPT_SYNTAX, CS_OPT_SYNTAX_INTEL) == CS_ERR_OK);
	assert(cs_option(cs, CS_OPT_DETAIL, CS_OPT_ON) == CS_ERR_OK);
	cs_insn *insn = cs_malloc(cs);
	assert(insn);
	size_t offset, size;
	uint64_t pc, decoded = 0, invalid = 0, checksum = UINT64_C(0xcbf29ce484222325);
	while (fscanf(index, "%zu %zu %" SCNu64, &offset, &size, &pc) == 3) {
		assert(offset <= (size_t)length && size <= (size_t)length - offset);
		const uint8_t *begin = bytes + offset;
		while (size) {

			const bool ok = X86_disasmIterText(cs, &begin, &size, &pc, insn);
			checksum = hash(checksum, &ok, sizeof(ok));
			if (ok) {
				++decoded;
				inspect(cs, insn);
				checksum = hash(checksum, &pc, sizeof(pc));
				checksum = hash(checksum, &insn->id, sizeof(insn->id));
				checksum = hash(checksum, insn->bytes, insn->size);
				checksum = hash(checksum, insn->mnemonic, strlen(insn->mnemonic));
				checksum = hash(checksum, insn->op_str, strlen(insn->op_str));
			} else {
				++invalid;
				++begin;
				--size;
				++pc;
			}

		}
	}
	assert(feof(index) && fclose(index) == 0);
	cs_free(insn, 1);
	cs_close(&cs);
	free(bytes);
	printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", decoded, invalid, checksum);
print_counts();
}
