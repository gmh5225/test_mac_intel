#include <capstone/capstone.h>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>

extern "C" uint32_t X86_readPackedScanRecord(cs_mode, const uint8_t *, size_t);

int main(int argc, char **argv)
{
	if (argc != 3)
		return 1;
	std::ifstream image(argv[1], std::ios::binary);
	std::ifstream spans(argv[2]);
	if (!image || !spans)
		return 2;
	const std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(image)),
	                               std::istreambuf_iterator<char>());
	csh handle;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &handle) ||
	    cs_option(handle, CS_OPT_TEXT, CS_OPT_OFF))
		return 3;
	cs_insn *insn = cs_malloc(handle);
	if (!insn)
		return 4;

	size_t offset, extent;
	uint64_t address;
	unsigned total = 0, packed = 0, sse = 0, sse_packed = 0;
	while (spans >> offset >> extent >> address) {
		if (offset > bytes.size() || extent > bytes.size() - offset)
			return 5;
		const uint8_t *input = bytes.data() + offset;
		while (extent) {
			const bool vector = extent >= 2 && input[0] == 0x66 && input[1] == 0x0f;
			const uint32_t record = X86_readPackedScanRecord(CS_MODE_32, input, extent);
			if (!cs_disasm_iter(handle, &input, &extent, &address, insn))
				break;
			const uint32_t canonical = (insn->id << 8) | insn->size;
			if (record && record != canonical)
				return 6;
			++total;
			packed += record != 0;
			sse += vector;
			sse_packed += vector && record != 0;
		}
	}
	cs_free(insn, 1);
	std::cout << total << ' ' << packed << ' ' << sse << ' ' << sse_packed << '\n';
	return cs_close(&handle);
}

