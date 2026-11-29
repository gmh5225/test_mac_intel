#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

extern "C" unsigned long long measured_scan_steps[3];
extern "C" uint32_t measured_first_plan(unsigned bits, const uint8_t *code, size_t size);
struct Counts {
	uint64_t attempts{}, accepted{}, after_initial{}, generic{}, plan{}, generic_plan{}, wrong_plan{}, wrong_batch{};
};
int main(int argc, char **argv)
{
	if (argc != 4)
		return 2;
	const unsigned bits = std::stoul(argv[3]);
	if (bits != 32 && bits != 64)
		return 2;
	std::ifstream image(argv[1], std::ios::binary), extents(argv[2]);
	std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(image), {}};
	csh handle;
	if (!image || !extents || cs_open(CS_ARCH_X86, bits == 32 ? CS_MODE_32 : CS_MODE_64, &handle) != CS_ERR_OK ||
	    cs_option(handle, CS_OPT_TEXT, CS_OPT_OFF) != CS_ERR_OK)
		return 3;
	cs_insn *insn = cs_malloc(handle);
	if (!insn)
		return 4;
	std::array<Counts, 6> groups{};
	uint64_t start, size, address;
	while (extents >> start >> size >> address) {
		if (start > bytes.size() || size > bytes.size() - start)
			return 5;
		for (uint64_t pos = 0; pos < size;) {
			const uint8_t *code = bytes.data() + start + pos, *p = code;
			size_t available = size - pos, left = available;
			uint64_t ip = address + pos;
			auto &row = groups[code[0] == 0xc5 ? 0 : code[0] == 0xc4 ? 1 : code[0] == 0x62 ? 2 : code[0] == 0x66 ? 3 : code[0] == 0x0f ? 4 : 5];
			std::fill_n(measured_scan_steps, 3, 0ULL);
			const bool decoded = cs_disasm_iter(handle, &p, &left, &ip, insn);
			const auto after = measured_scan_steps[1], generic = measured_scan_steps[2];
			if (measured_scan_steps[0] != 1 || generic > after || after > 1)
				return 6;
			++row.attempts;
			row.accepted += decoded;
			row.after_initial += after;
			row.generic += generic;
			const uint32_t word = measured_first_plan(bits, code, available);
			row.plan += word != 0;
			row.generic_plan += generic && word;
			row.wrong_plan += word && (!decoded || (word >> 8) != insn->id || (word & 255) != insn->size);
			uint32_t packed = 0;
			const auto batch = X86_scanNativeBatch(handle, code, available, address + pos, &packed, 1);
			row.wrong_batch += batch.count != unsigned(decoded) || (decoded && (batch.bytes != insn->size || (packed >> 8) != insn->id || (packed & 255) != insn->size));
			if (decoded && (!insn->size || insn->size > available || p != code + insn->size || left != available - insn->size || ip != address + pos + insn->size))
				return 7;
			pos += decoded ? insn->size : 1;
		}
	}
	if (!extents.eof())
		return 8;
	for (const auto &r : groups)
		std::printf("%llu %llu %llu %llu %llu %llu %llu %llu\n",
			(unsigned long long)r.attempts, (unsigned long long)r.accepted,
			(unsigned long long)r.after_initial, (unsigned long long)r.generic,
			(unsigned long long)r.plan, (unsigned long long)r.generic_plan,
			(unsigned long long)r.wrong_plan, (unsigned long long)r.wrong_batch);
	cs_free(insn, 1);
	cs_close(&handle);
}
