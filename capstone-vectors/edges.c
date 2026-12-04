#define main capstone_existing_tests
#include "x86_simple_output.c"
#undef main
#include <sys/mman.h>
#include <unistd.h>

static unsigned long long checked;
static bool equal(csh handles[2], uint8_t *end, const uint8_t *code, unsigned length)
{
	uint8_t *at = end - length;
	memcpy(at, code, length);
	if (!compare_at(handles, at, length, checked & 255, UINT64_MAX - checked))
		return false;
	++checked;
	return true;
}

int main(void)
{
	const unsigned page = (unsigned)sysconf(_SC_PAGESIZE);
	uint8_t *arena = mmap(NULL, 2 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (arena == MAP_FAILED || mprotect(arena + page, page, PROT_NONE))
		return 2;
	uint8_t *end = arena + page;
	csh h[2];
	if (cs_open(CS_ARCH_X86, CS_MODE_64, h) || cs_open(CS_ARCH_X86, CS_MODE_64, h + 1)) return 2;
	cs_opt_mnem ordinary = { X86_INS_UD2, "ud2" };
	if (cs_option(h[1], CS_OPT_MNEMONIC, (size_t)&ordinary)) return 2;
	private_iter = X86_disasmIterText;
	const uint8_t ops[] = {0x10,0x11,0x28,0x29,0x6f,0x7f};
	const uint32_t bounds[] = {0,1,8,9,10,15,16,127,128,255,256,4095,4096,0x12345678,0x7fffffff,0x80000000,0xfffffff6,0xffffffff};
	for (unsigned opt = 0; opt < 5; ++opt) {
		for (unsigned side = 0; side < 2; ++side) {
			if (cs_option(h[side], CS_OPT_DETAIL, !opt ? CS_OPT_OFF : opt == 2 ? CS_OPT_ON | CS_OPT_DETAIL_REAL : CS_OPT_ON) ||
			    cs_option(h[side], CS_OPT_SYNTAX, opt == 3 ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL) ||
			    cs_option(h[side], CS_OPT_UNSIGNED, opt == 4)) return 2;
		}
		for (unsigned o = 0; o < sizeof(ops); ++o)
		for (unsigned wpp = 0; wpp < 8; ++wpp)
		for (unsigned ll = 0; ll < 4; ++ll)
		for (unsigned xf = 0; xf < 4; ++xf)
		for (unsigned shape = 0; shape < 6; ++shape) {
			const bool sib = shape == 1 || shape == 2 || shape == 4;
			const unsigned mod = shape < 3 ? 1 : shape < 5 ? 2 : 0;
			uint8_t code[16] = {0x62, (uint8_t)(0xf1 ^ (xf << 5)),
				(uint8_t)(0x7c | ((wpp & 4) << 5) | (wpp & 3)),
				(uint8_t)(8 | (ll << 5)), ops[o],
				(uint8_t)((mod << 6) | ((o & 7) << 3) | (sib ? 4 : shape == 5 ? 5 : 2))};
			const unsigned off = 6 + sib;
			if (sib) code[6] = shape == 1 ? 0x24 : 0x9a;
			const unsigned count = mod == 1 ? 256 : (unsigned)(sizeof(bounds) / sizeof(*bounds));
			for (unsigned v = 0; v < count; ++v) {
				const uint32_t disp = mod == 1 ? v : bounds[v];
				for (unsigned k = 0; k < 4; ++k) code[off+k] = (uint8_t)(disp >> (k*8));
				const unsigned length = off + (mod == 1 ? 1 : 4);
				if (!equal(h, end, code, length)) return 3;
				if (v < 3 && (!equal(h, end, code, length-1) || !equal(h, end, code, 15))) return 3;
			}
		}
	}
	if (cs_close(h) || cs_close(h+1) || munmap(arena, 2*page)) return 2;
	printf("%llu\n", checked);
	return 0;
}
