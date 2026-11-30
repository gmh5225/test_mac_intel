#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

static uint64_t hash = 14695981039346656037ull;
static void mix(const void *ptr, size_t count)
{
	const unsigned char *bytes = static_cast<const unsigned char *>(ptr);
	for (size_t i = 0; i < count; ++i)
		hash = (hash ^ bytes[i]) * 1099511628211ull;
}

int main()
{
	unsigned total = 0, accepted = 0;
	for (cs_mode mode : { CS_MODE_32, CS_MODE_64 }) {
		csh handle = 0;
		if (cs_open(CS_ARCH_X86, mode, &handle) != CS_ERR_OK ||
		    cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON) != CS_ERR_OK)
			return 1;
		cs_insn *insn = cs_malloc(handle);
		if (!insn || !insn->detail)
			return 2;
		for (cs_opt_value syntax : { CS_OPT_SYNTAX_INTEL, CS_OPT_SYNTAX_ATT, CS_OPT_SYNTAX_MASM }) {
			if (cs_option(handle, CS_OPT_SYNTAX, syntax) != CS_ERR_OK)
				return 3;
			for (unsigned detail = 0; detail <= 1; ++detail) {
				cs_option(handle, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF);
				for (unsigned rex = 0; rex <= 16; ++rex) {
					for (unsigned opcode : { 0x6du, 0x6eu, 0x6fu, 0x7du, 0x7eu, 0x7fu }) {
						for (unsigned mr = 0; mr <= 255; ++mr) {
							std::array<uint8_t, 12> bytes{0x66};
							unsigned n = 1;
							if (rex) bytes[n++] = uint8_t(0x3f + rex);
							bytes[n++] = 0x0f;
							bytes[n++] = uint8_t(opcode);
							bytes[n++] = uint8_t(mr);
							const unsigned extent = mr < 0xc0 ? n + 5 : n;
							for (unsigned length : { n - 1, extent }) {
								const uint8_t *cursor = bytes.data();
								size_t left = length;
								uint64_t ip = 0x12345678;
								const bool ok = X86_disasmIterText(handle, &cursor, &left, &ip, insn);
								++total;
								mix(&ok, sizeof(ok)); mix(&left, sizeof(left)); mix(&ip, sizeof(ip));
								if (!ok) continue;
								++accepted;
								mix(&insn->id, sizeof(insn->id)); mix(&insn->size, sizeof(insn->size));
								mix(insn->bytes, sizeof(insn->bytes)); mix(insn->mnemonic, sizeof(insn->mnemonic)); mix(insn->op_str, sizeof(insn->op_str));
								if (detail) {
									mix(insn->detail, offsetof(cs_detail, x86) + sizeof(cs_x86));
									cs_regs reads{}, writes{}; uint8_t nr = 0, nw = 0;
									if (cs_regs_access(handle, insn, reads, &nr, writes, &nw) != CS_ERR_OK) return 4;
									mix(&nr, 1); mix(reads, nr * sizeof(*reads)); mix(&nw, 1); mix(writes, nw * sizeof(*writes));
								}
							}
						}
					}
				}
				std::printf("%d %d %u %u %u %016llx\n", int(mode), int(syntax), detail, total, accepted, (unsigned long long)hash);
			}
		}
		cs_free(insn, 1); cs_close(&handle);
	}
}
