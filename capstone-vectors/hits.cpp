#include <capstone/capstone.h>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

int main(int argc, char **argv)
{
	if (argc != 3)
		return 1;
	std::ifstream input(argv[1], std::ios::binary);
	std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(input)), {});
	if (bytes.empty())
		return 2;
	csh handle;
	if (cs_open(CS_ARCH_PPC, static_cast<cs_mode>(CS_MODE_64 | CS_MODE_LITTLE_ENDIAN), &handle))
		return 3;
	cs_insn *insn = cs_malloc(handle);
	if (!insn)
		return 4;
	std::map<std::string, unsigned> hits;
	const uint8_t *cursor = bytes.data();
	size_t remaining = bytes.size();
	uint64_t address = std::stoull(argv[2]);
	while (remaining) {
		if (!cs_disasm_iter(handle, &cursor, &remaining, &address, insn)) {
			const size_t step = remaining < 4 ? remaining : 4;
			cursor += step;
			address += step;
			remaining -= step;
			continue;
		}
		if (insn->is_alias && insn->alias_id) {
			const char *name = cs_insn_name(handle, static_cast<unsigned>(insn->alias_id));
			if (!name)
				return 5;
			++hits[name];
		}
	}
	for (const auto &hit : hits)
		std::cout << hit.first << '\t' << hit.second << '\n';
	cs_free(insn, 1);
	return cs_close(&handle) != CS_ERR_OK;
}

