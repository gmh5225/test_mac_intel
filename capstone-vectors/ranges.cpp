#include <capstone/capstone.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

extern "C" size_t iced_trace(unsigned, const uint8_t *, size_t, uint64_t, uint8_t *);

int main(int argc, char **argv)
{
	if (argc != 4) return 2;
	std::ifstream file(argv[1], std::ios::binary);
	std::vector<uint8_t> data((std::istreambuf_iterator<char>(file)), {});
	if (data.empty() || file.bad()) return 2;
	const uint64_t address = std::stoull(argv[2]);
	std::vector<int8_t> capstone(data.size(), -1), iced(data.size(), -1);
	std::vector<uint8_t> trace(data.size());
	size_t count = iced_trace(32, data.data(), data.size(), address, trace.data());
	if (count > trace.size()) return 3;
	size_t end = 0;
	for (size_t i = 0; i < count; ++i) {
		if (end >= data.size() || trace[i] > 15) return 3;
		iced[end] = static_cast<int8_t>(trace[i]);
		end += trace[i] ? trace[i] : 1;
	}
	if (end != data.size()) return 3;
	csh h;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &h) || cs_option(h, CS_OPT_TEXT, CS_OPT_OFF)) return 4;
	cs_insn *inst = cs_malloc(h);
	if (!inst) return 4;
	const uint8_t *ptr=data.data();
	size_t left=data.size(), cap_n=0;
	uint64_t ip=address;
	while (left) {
		size_t start=static_cast<size_t>(ptr-data.data());
		if (cs_disasm_iter(h,&ptr,&left,&ip,inst)) {
			if (!inst->size || inst->size>15 || static_cast<size_t>(ptr-data.data())!=start+inst->size) return 4;
			capstone[start]=static_cast<int8_t>(inst->size);
		} else {
			capstone[start]=0;
			++ptr;
			--left;
			++ip;
		}
		++cap_n;
	}
	cs_free(inst,1);
	if (cs_close(&h)) return 4;
	std::ofstream out(argv[3]);
	size_t equal=0, accepted=0, rejected=0, spans=0;
	for (size_t i=0; i<data.size();) {
		if (capstone[i]<0 || iced[i]!=capstone[i]) {
			++i;
			continue;
		}
		size_t first=i;
		do {
			const int width=capstone[i];
			if (width) ++accepted;
			else ++rejected;
			i+=width ? static_cast<size_t>(width) : 1;
		} while (i<data.size() && capstone[i]>=0 && capstone[i]==iced[i]);
		out<<first<<' '<<i-first<<' '<<address+first<<'\n';
		equal+=i-first;
		++spans;
	}
	out.close();
	if (!out || !spans) return 5;
	std::printf("%zu %zu %zu %zu %zu %zu %zu\n",data.size(),equal,accepted,rejected,spans,cap_n,count);
}

