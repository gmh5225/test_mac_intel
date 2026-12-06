#include <capstone/capstone.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint64_t hash = UINT64_C(14695981039346656037);
static unsigned valid;

static void mix(const void *p, size_t count)
{
	const uint8_t *bytes = p;
	for (size_t i = 0; i < count; ++i)
		hash = (hash ^ bytes[i]) * UINT64_C(1099511628211);
}

static uint32_t rand_word(uint32_t *state)
{
	*state ^= *state << 13;
	*state ^= *state >> 17;
	*state ^= *state << 5;
	return *state;
}

static bool decode(csh h, cs_insn *insn, uint32_t word, unsigned length)
{
	const uint8_t code[4] = { word, word >> 8, word >> 16, word >> 24 };
	const uint8_t *cursor = code;
	size_t remaining = length;
	uint64_t pc = 0x10240;
	cs_detail *storage = insn->detail;
	if (storage)
		memset(storage, 0, sizeof(*storage));
	memset(insn, 0, sizeof(*insn));
	insn->detail = storage;
	bool result = cs_disasm_iter(h, &cursor, &remaining, &pc, insn);
	if (insn->detail != storage || (result ? remaining : remaining != length) ||
	    (result ? cursor != code + length : cursor != code) ||
	    pc != (result ? 0x10240 + length : 0x10240))
		return false;
	cs_err error = cs_errno(h);
	mix(&result, sizeof(result));
	mix(&error, sizeof(error));
	if (result) {
		++valid;
		mix(insn, offsetof(cs_insn, detail));
		if (storage)
			mix(storage, offsetof(cs_detail, riscv) + sizeof(cs_riscv));
	}
	return true;
}

int main(void)
{
	const cs_mode archs[] = { CS_MODE_RISCV32, CS_MODE_RISCV64 };
	const cs_opt_value views[] = { CS_OPT_OFF, CS_OPT_ON, CS_OPT_DETAIL_REAL,
				       CS_OPT_DETAIL_UNCOMPRESSED_REAL };
	const unsigned features[] = { 0, CS_MODE_RISCV_COREV, CS_MODE_RISCV_THEAD,
				      CS_MODE_RISCV_SIFIVE | CS_MODE_RISCV_COREV };
	for (unsigned i = 0; i < sizeof(archs) / sizeof(*archs); ++i) {
		for (unsigned view = 0; view < sizeof(views) / sizeof(*views); ++view) {
			for (unsigned text = 0; text != 2; ++text) {
				csh h;
				if (cs_open(CS_ARCH_RISCV, archs[i], &h) ||
				    cs_option(h, CS_OPT_TEXT, text ? CS_OPT_ON : CS_OPT_OFF) ||
				    cs_option(h, CS_OPT_DETAIL, views[view]))
					return 2;
				cs_insn *insn = cs_malloc(h);
				if (!insn) return 2;
				for (unsigned f = 0; f < sizeof(features) / sizeof(*features); ++f) {
					const cs_mode mode = (cs_mode)(archs[i] | CS_MODE_RISCV_C |
								      CS_MODE_RISCV_FD | features[f]);
					if (cs_option(h, CS_OPT_MODE, mode)) return 3;
					hash = UINT64_C(14695981039346656037);
					valid = 0;
					uint32_t seed = UINT32_C(927845272);
					for (uint32_t word = 0; word <= UINT16_MAX; ++word)
						if ((word & 3) != 3 && !decode(h, insn, word, 2))
							return 4;
					for (unsigned pattern = 0; pattern < 256; ++pattern)
						for (unsigned major = 0; major < 32; ++major)
							for (unsigned sub = 0; sub < 8; ++sub) {
								uint32_t word = (rand_word(&seed) & UINT32_C(0xffff8f80)) |
										(sub << 12) | (major << 2) | 3;
								if (!decode(h, insn, word, 4)) return 4;
							}
					printf("%u %u %u %u %u %016" PRIx64 "\n", i, view, text, f, valid, hash);
				}
				cs_free(insn, 1);
				cs_close(&h);
			}
		}
	}
}

