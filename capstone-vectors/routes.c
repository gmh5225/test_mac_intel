#include <assert.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <capstone/capstone.h>
#include "arch/X86/X86SimpleOutput.h"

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

#ifdef TRACK_WRITERS
static uint64_t calls[ROUTE_COUNT], successes[ROUTE_COUNT],
		per_family[7][ROUTE_COUNT], by_outcome[7][ROUTE_COUNT];
static unsigned seen, emitted;

static void enter(unsigned route)
{
	++calls[route];
	seen |= 1u << route;
}

static bool finish(unsigned route, bool ok)
{
	if (ok) {
		++successes[route];
		emitted |= 1u << route;
	}
	return ok;
}

#define WRAP(function, route, abi, params, forwarded) \
	abi bool __real_##function params; \
	abi bool __wrap_##function params \
	{ \
		enter(route); \
		return finish(route, __real_##function forwarded); \
	}

WRAP(X86_writeMemoryOutput, MEMORY, ,
     (const uint8_t *b, size_t n, cs_insn *i, uint16_t *l,
      const struct X86SimpleOutput *row, const struct X86SimpleRegister regs[4][16]),
     (b,n,i,l,row,regs))

WRAP(X86_writeVectorOutput, VECTOR, ,
     (const uint8_t *b, size_t n, cs_insn *i, uint16_t *l,
      const struct X86SimpleRegister *r, bool w), (b,n,i,l,r,w))

WRAP(X86_writeEvexMemoryDispatch, EVEX_MEMORY, ,
     (const uint8_t *b, size_t n, cs_insn *i, uint16_t *l,
      const struct X86SimpleRegister *r), (b,n,i,l,r))

WRAP(X86_writeEvexFmaMemory64, EVEX_FMA, ,
     (const uint8_t *b, size_t n, cs_insn *i, uint16_t *l,
      const struct X86SimpleRegister *r), (b,n,i,l,r))

WRAP(X86_writeVexOutputMiss, VEX_MISS, ,
     (cs_struct *h, const uint8_t *b, size_t n, cs_insn *i, uint16_t *l,
      const struct X86SimpleRegister r[4][16], bool w), (h,b,n,i,l,r,w))

WRAP(X86_decodeOutputMiss64, OUTPUT_MISS, CS_PRESERVE_MOST,
     (cs_struct *h, const uint8_t *b, size_t n, cs_insn *i, uint16_t *l, bool batch),
     (h,b,n,i,l,batch))

WRAP(X86_getInstruction, FULL_DECODE, ,
     (csh h, const uint8_t *b, size_t n, MCInst *i, uint16_t *l, uint64_t ip,
      void *info), (h,b,n,i,l,ip,info))

static unsigned category(const uint8_t *code) {
	switch (code[0]) {
	case 0x0f: return 1;
	case 0x66: case 0xf2: case 0xf3: return 2;
	case 0xc5: return 3;
	case 0xc4: return 4;
	case 0x62: return 5;
	default: return 0;
	}
}
enum { VECTOR_KEYS = 1 << 14 };
struct vector_count {
	uint32_t key, calls, accepted, leaf, canonical;
};
static struct vector_count vector_counts[VECTOR_KEYS];

static void count_vector(const cs_insn *inst, unsigned family)
{
	if (!(seen & (1u << VECTOR)) || family < 3 || family > 5)
		return;
	const uint8_t *b = inst->bytes;
	const unsigned vex2 = family == 3, evex = family == 5;
	const unsigned opcode_index = vex2 ? 2 : evex ? 4 : 3;
	if (inst->size <= opcode_index + 1)
		return;
	const unsigned opcode = b[opcode_index], modrm = b[opcode_index + 1];
	const unsigned map = vex2 ? 1 : b[1] & (evex ? 7 : 31);
	const unsigned encoding = b[vex2 ? 1 : 2], prefix = encoding & 3;
	const unsigned w = !vex2 && (encoding & 0x80);
	const unsigned len = evex ? (b[3] >> 5) & 3 : (encoding >> 2) & 1;
	const unsigned mod = modrm >> 6, rm = modrm & 7;
	const unsigned address = mod == 3 ? 0 : rm == 4 ? 1 : mod == 0 && rm == 5 ? 2 : 3;
	const uint32_t key = (family << 21) | (map << 16) | (opcode << 8) |
			     (prefix << 6) | (w << 5) | (len << 3) | (address << 1) | !!mod;
	unsigned slot = (uint32_t)(key * UINT32_C(2654435761)) >> (32 - 14);
	while (vector_counts[slot].key && vector_counts[slot].key != key)
		slot = (slot + 1) & (VECTOR_KEYS - 1);
	struct vector_count *current = &vector_counts[slot];
	current->key = key;
	++current->calls;
	current->accepted += !!(emitted & (1u << VECTOR));
	current->leaf += !!(emitted & (1u << VEX_MISS));
	current->canonical += !!(seen & (1u << FULL_DECODE));
}

static void print_vector_counts(void)
{
	for (unsigned n = 0; n < VECTOR_KEYS; ++n) {
		const struct vector_count *c = &vector_counts[n];
		if (c->key)
			printf("key %u %u %u %u %u\n", c->key, c->calls, c->accepted, c->leaf, c->canonical);
	}
}
#endif

static uint64_t hash(uint64_t h, const void *value, size_t n)
{
	const uint8_t *p = value;
	while (n--)
		h = (h ^ *p++) * UINT64_C(1099511628211);
	return h;
}
int main(int argc, char **argv)
{
	assert(argc == 3);
	FILE *input = fopen(argv[1], "rb"), *index = fopen(argv[2], "r");
	assert(input && index && fseek(input, 0, SEEK_END) == 0);
	const long length = ftell(input);
	assert(length > 0 && fseek(input, 0, SEEK_SET) == 0);
	uint8_t *bytes = malloc(length);
	assert(bytes && fread(bytes, 1, length, input) == (size_t)length);
	assert(fclose(input) == 0);
	csh cs;
	assert(cs_open(CS_ARCH_X86, CS_MODE_64, &cs) == CS_ERR_OK);
	assert(cs_option(cs, CS_OPT_SYNTAX, CS_OPT_SYNTAX_INTEL) == CS_ERR_OK);
	cs_insn *insn = cs_malloc(cs);
	assert(insn);
	size_t offset, size;
	uint64_t pc, decoded = 0, invalid = 0, checksum = UINT64_C(0xcbf29ce484222325);
	while (fscanf(index, "%zu %zu %" SCNu64, &offset, &size, &pc) == 3) {
		assert(offset <= (size_t)length && size <= (size_t)length - offset);
		const uint8_t *begin = bytes + offset;
		while (size) {
#ifdef TRACK_WRITERS
			const unsigned family = category(begin);
			seen = emitted = 0;
#endif
			const bool ok = X86_disasmIterText(cs, &begin, &size, &pc, insn);
			checksum = hash(checksum, &ok, sizeof(ok));
			if (ok) {
				++decoded;
#ifdef TRACK_WRITERS
				count_vector(insn, family);
#endif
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
#ifdef TRACK_WRITERS
			for (unsigned r = 0; r < ROUTE_COUNT; ++r) {
				if (seen & (1u << r))
					++per_family[ok ? family : 6][r];
				if (emitted & (1u << r))
					++by_outcome[ok ? family : 6][r];
			}
#endif
		}
	}
	assert(feof(index) && fclose(index) == 0);
	cs_free(insn, 1);
	cs_close(&cs);
	free(bytes);
	printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", decoded, invalid, checksum);
#ifdef TRACK_WRITERS
	for (unsigned r = 0; r < ROUTE_COUNT; ++r) {
		printf("%u %" PRIu64 " %" PRIu64, r, calls[r], successes[r]);
		for (unsigned family = 0; family < 7; ++family)
			printf(" %" PRIu64 " %" PRIu64, per_family[family][r], by_outcome[family][r]);
		putchar('\n');
	}
	print_vector_counts();
#endif
}
