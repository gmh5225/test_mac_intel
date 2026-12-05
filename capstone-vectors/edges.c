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
	const size_t page = (size_t)sysconf(_SC_PAGESIZE);
	uint8_t *arena = mmap(NULL, 2 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (arena == MAP_FAILED || mprotect(arena + page, page, PROT_NONE)) return 2;
	uint8_t *end = arena + page;
	csh h[2];
	if (cs_open(CS_ARCH_X86, CS_MODE_64, h) || cs_open(CS_ARCH_X86, CS_MODE_64, h + 1)) return 2;
	cs_opt_mnem ordinary = { X86_INS_UD2, "ud2" };
	if (cs_option(h[1], CS_OPT_MNEMONIC, (size_t)&ordinary)) return 2;
	private_iter = X86_disasmIterText;
	const uint8_t fixture[] = {0x62,0xf2,0x7d,0x48,0xa8,0x58,0x01};
	for (unsigned opt = 0; opt < 5; ++opt) {
		for (unsigned side = 0; side < 2; ++side) {
			if (cs_option(h[side], CS_OPT_DETAIL, opt == 0 ? CS_OPT_OFF : opt == 2 ? CS_OPT_ON | CS_OPT_DETAIL_REAL : CS_OPT_ON) ||
			    cs_option(h[side], CS_OPT_SYNTAX, opt == 3 ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL) ||
			    cs_option(h[side], CS_OPT_UNSIGNED, opt == 4)) return 2;
		}
		if (!equal(h, end, fixture, sizeof(fixture))) return 3;
		for (unsigned map = 1; map <= 3; ++map)
		for (unsigned op = 0; op < 256; ++op)
		for (unsigned key = 0; key < 24; ++key)
		for (unsigned x = 0; x < 4; ++x)
		for (unsigned mod = 0; mod < 3; ++mod) {
			const unsigned rm = (op + key + x) & 7;
			const unsigned src = (op + 3*key + x) & 31, reg = (3*op + key + 7*x) & 31;
			uint8_t code[15] = {0x62, (uint8_t)(map | (~reg & 16) | (x << 5) | ((~reg & 8) << 4)),
				(uint8_t)(((key / 12) << 7) | ((~src & 15) << 3) | 4 | (key / 3 % 4)),
				(uint8_t)(((key % 3) << 5) | ((~src & 16) >> 1)), (uint8_t)op,
				(uint8_t)((mod << 6) | ((reg & 7) << 3) | rm), 0x95,0,0,0x80,0x7f};
			const unsigned offset = 6 + (rm == 4);
			const unsigned disp = mod == 2 || (!mod && (rm == 5 || rm == 4)) ? 4 : mod;
			const unsigned len = offset + disp;
			if (!equal(h,end,code,len) || !equal(h,end,code,len-1) || !equal(h,end,code,15)) return 3;
		}
		for (unsigned w = 0; w < 2; ++w)
		for (unsigned ll = 0; ll < 4; ++ll)
		for (unsigned mod = 0; mod < 4; ++mod)
		for (unsigned rm = 0; rm < 8; ++rm)
		for (unsigned field = 0; field < 8; ++field) {
			uint8_t code[15] = {0x62, (uint8_t)(0xf2 ^ (field << 5)), (uint8_t)(0x7d | (w << 7)),
				(uint8_t)(8 | (ll << 5)), 0xa8, (uint8_t)((mod << 6) | (field << 3) | rm),0,0,0,0,0};
			const unsigned off = 6 + (rm == 4 && mod != 3);
			for (unsigned v = 0; v <= 255; ++v) {
				code[off] = (uint8_t)v;
				code[off+1] = (uint8_t)(v*3);
				code[off+2] = (uint8_t)(v*5);
				code[off+3] = (uint8_t)(v*7);
				const unsigned len = off + (mod == 3 ? 0 : mod == 2 || (!mod && rm == 5) ? 4 : mod);
				if (!equal(h,end,code,len)) return 3;
			}
			for (unsigned bit = 0; bit < 8; ++bit) {
				code[3] ^= (uint8_t)(1u << bit);
				if (!equal(h,end,code,15)) return 3;
				code[3] ^= (uint8_t)(1u << bit);
			}
		}
	}
	if (cs_close(h) || cs_close(h+1) || munmap(arena,2*page)) return 2;
	printf("%llu\n",checked);
	return 0;
}
