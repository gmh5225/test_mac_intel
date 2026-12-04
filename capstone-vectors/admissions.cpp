#include <capstone/capstone.h>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

extern "C" bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);
extern "C" { unsigned long long full_calls; unsigned long long displacement_bins[2][3][9]; }

int main(int argc, char **argv)
{
	if (argc != 4) return 2;
	std::ifstream input(argv[1], std::ios::binary), ranges(argv[2]);
	std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(input)), {});
	if (bytes.empty() || !ranges) return 2;
	csh handle;
	if (cs_open(CS_ARCH_X86, CS_MODE_64, &handle) ||
	    cs_option(handle, CS_OPT_DETAIL, std::atoi(argv[3]) == 2 ? CS_OPT_ON : CS_OPT_OFF)) return 2;
	cs_insn *record = cs_malloc(handle);
	if (!record) return 2;
	std::map<std::string, unsigned> misses;
	size_t n = 0, off, len; uint64_t pc;
	while (ranges >> off >> len >> pc) {
		if (off > bytes.size() || len > bytes.size() - off) return 3;
		const uint8_t *ptr = bytes.data() + off;
		unsigned instructions = 0;
		while (len) {
			const uint8_t *start = ptr;
			const auto before = full_calls;
			if (!X86_disasmIterText(handle, &ptr, &len, &pc, record)) return 3;
			size_t leading = 0;
			while (leading + 1 < record->size) {
				const unsigned b = start[leading];
				if (b != 0xf0 && b != 0xf2 && b != 0xf3 && b != 0x66 && b != 0x67 &&
				    b != 0x26 && b != 0x2e && b != 0x36 && b != 0x3e && b != 0x64 &&
				    b != 0x65 && (b & 0xf0) != 0x40) break;
				++leading;
			}
			start += leading;
			if (full_calls != before && record->size >= leading + 6 && start[0] == 0x62) {
				char key[176];
				std::snprintf(key, sizeof(key), "%s/map%u/op%02x/w%u/pp%u/ll%u/mem%u/mask%u/z%u/b%u",
					      record->mnemonic, start[1] & 7u, unsigned(start[4]), start[2] >> 7u, start[2] & 3u,
					      (start[3] >> 5u) & 3u, unsigned(start[5] < 0xc0), unsigned((start[3] & 7u) != 0),
					      start[3] >> 7u, (start[3] >> 4u) & 1u);
				++misses[key];
			}
			++instructions;
		}
		if (instructions != 64) return 3;
		n += instructions;
	}
	if (!ranges.eof() || n != 4096) return 3;
	cs_free(record, 1);
	if (cs_close(&handle)) return 2;
	std::printf("%zu", n);
	for (auto &indexed : displacement_bins)
		for (auto &field : indexed)
			for (auto count : field) std::printf(" %llu", count);
	std::printf(" %llu\n", full_calls);
	for (auto &[key, occurrences] : misses)
		std::printf("%u %s\n", occurrences, key.c_str());
	return 0;
}
