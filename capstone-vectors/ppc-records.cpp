#include <capstone/capstone.h>
#include <dlfcn.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <vector>

struct Library {
	void *image;
	csh h{};
	decltype(&cs_open) open;
	decltype(&cs_option) option;
	decltype(&cs_disasm_iter) next;
	decltype(&cs_errno) error;
	decltype(&cs_close) close;

	template <typename F> F symbol(const char *name) {
		auto result = reinterpret_cast<F>(dlsym(image,name));
		if (!result) throw std::runtime_error(name);
		return result;
	}
	explicit Library(const char *file) : image(dlopen(file,RTLD_NOW | RTLD_LOCAL)) {
		if (!image) throw std::runtime_error(dlerror());
		open=symbol<decltype(open)>("cs_open");
		option=symbol<decltype(option)>("cs_option");
		next=symbol<decltype(next)>("cs_disasm_iter");
		error=symbol<decltype(error)>("cs_errno");
		close=symbol<decltype(close)>("cs_close");
	}
	void begin(cs_opt_value detail) {
		const auto mode = static_cast<cs_mode>(CS_MODE_64 | CS_MODE_LITTLE_ENDIAN);
		if (open(CS_ARCH_PPC,mode,&h) || option(h,CS_OPT_DETAIL,detail)) throw std::runtime_error("PPC open");
	}
};

int main(int argc,char **argv) {
	if (argc!=5) return 1;
	std::ifstream file(argv[3],std::ios::binary);
	std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(file)),{});
	if (bytes.size()<4) return 2;
	const uint64_t address=std::stoull(argv[4]);
	Library base(argv[1]),trial(argv[2]);
	unsigned ordinary=0,aliases=0,tests=0;
	for (unsigned state=0;state<6;state++) {
		const bool backed=state==1 || state==3 || state==4;
		const auto detail=(state==0 || state==4) ? CS_OPT_OFF :
			(state==3 || state==5) ? CS_OPT_DETAIL_REAL : CS_OPT_ON;
		base.begin(detail);trial.begin(detail);
		for (size_t off=0;off<bytes.size();) {
			const uint8_t *start=bytes.data()+off;
			std::array<cs_insn,2> record;
			std::array<cs_detail,2> storage;
			std::array<const uint8_t *,2> cursor{start,start};
			size_t n[]={bytes.size()-off,bytes.size()-off};
			uint64_t ip[]={address+off,address+off};
			bool ok[2]={};
			for (unsigned i=0;i<2;i++) {
				auto &lib=i ? trial : base;
				auto &insn=record[i];
				std::memset(&insn,0xa5,sizeof(insn));
				std::memset(&storage[i],0xa5,sizeof(storage[i]));
				insn.illegal=insn.is_alias=insn.usesAliasDetails=false;
				insn.detail=backed ? &storage[i] : nullptr;
				ok[i]=lib.next(lib.h,&cursor[i],&n[i],&ip[i],&insn);
				if (insn.detail!=(backed ? &storage[i] : nullptr)) return 3;
				insn.detail=nullptr;
			}
			if (ok[0]!=ok[1] || n[0]!=n[1] || ip[0]!=ip[1] || cursor[0]!=cursor[1] ||
			    base.error(base.h)!=trial.error(trial.h) ||
			    std::memcmp(&record[0],&record[1],sizeof(cs_insn)) ||
			    std::memcmp(&storage[0],&storage[1],sizeof(cs_detail))) return 4;
			++tests;
			if (ok[0]) {
				if (!record[0].size || size_t(cursor[0]-start)!=record[0].size) return 5;
				if (state==0) {
					if (record[0].is_alias) ++aliases;
					else ++ordinary;
				}
				off+=record[0].size;
			} else {
				off+=std::min<size_t>(4,bytes.size()-off);
			}
		}
		if (base.close(&base.h) || trial.close(&trial.h)) return 6;
	}
	if (!ordinary || !aliases || tests<6*(ordinary+aliases)) return 7;
	std::printf("%u %u %u\n",tests,ordinary,aliases);
	return 0;
}
