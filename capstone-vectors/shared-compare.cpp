#include <capstone/capstone.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <fstream>
#include <iterator>
#include <vector>

struct Api {
	void *lib;
	decltype(&cs_open) open;
	decltype(&cs_option) opt;
	decltype(&cs_disasm_iter) next;
	decltype(&cs_regs_access) access;
	decltype(&cs_errno) error;
	decltype(&cs_close) close;
	template<class T> T sym(const char *name) {
		T p=reinterpret_cast<T>(dlsym(lib,name));
		if (!p) std::exit(2);
		return p;
	}
	explicit Api(const char *name):lib(dlopen(name,RTLD_LOCAL|RTLD_NOW)) {
		if (!lib) { std::fprintf(stderr,"%s\n",dlerror());std::exit(3); }
		open=sym<decltype(open)>("cs_open");opt=sym<decltype(opt)>("cs_option");next=sym<decltype(next)>("cs_disasm_iter");access=sym<decltype(access)>("cs_regs_access");error=sym<decltype(error)>("cs_errno");close=sym<decltype(close)>("cs_close");
	}
};
int main(int argc,char **argv) {
	if (argc!=5) return 2;
	const char *name=argv[4];
	cs_arch arch;
	std::vector<unsigned> modes;
	std::vector<unsigned> endians={0,CS_MODE_BIG_ENDIAN};
	std::vector<unsigned> details={CS_OPT_OFF,CS_OPT_ON};
	std::vector<unsigned> syntax={CS_OPT_SYNTAX_DEFAULT};
	if (!strcmp(name,"x86")) {
        arch=CS_ARCH_X86; endians={0}; modes={CS_MODE_16,CS_MODE_32,CS_MODE_64};
        syntax={CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_ATT,CS_OPT_SYNTAX_MASM};
        details.push_back(CS_OPT_ON|CS_OPT_DETAIL_REAL);
    } else if (!strcmp(name,"arm")) {
		arch=CS_ARCH_ARM; modes={CS_MODE_ARM,CS_MODE_THUMB,CS_MODE_THUMB|CS_MODE_MCLASS};
	} else if (!strcmp(name,"arm64")) {
		arch=CS_ARCH_AARCH64; modes={0};
	} else if (!strcmp(name,"riscv64")) {
		arch=CS_ARCH_RISCV; endians={0};
		unsigned base=CS_MODE_RISCV_C|CS_MODE_RISCV_FD|CS_MODE_RISCV_A;
		modes={CS_MODE_RISCV32|base,CS_MODE_RISCV64|base};
		details.push_back(CS_OPT_ON|CS_OPT_DETAIL_REAL);
		details.push_back(CS_OPT_ON|CS_OPT_DETAIL_UNCOMPRESSED_REAL);
	} else if (!strcmp(name,"mips64el")) {
		arch=CS_ARCH_MIPS; modes={CS_MODE_MIPS32,CS_MODE_MIPS64,CS_MODE_MIPS16,CS_MODE_MICRO32R3,CS_MODE_MIPS32R6,CS_MODE_NMS1,CS_MODE_I7200};
	} else if (!strcmp(name,"ppc64el")) {
		arch=CS_ARCH_PPC; modes={CS_MODE_32,CS_MODE_64};
	} else return 2;
	Api a(argv[1]),b(argv[2]);std::ifstream input(argv[3],std::ios::binary);
	std::vector<uint8_t> raw{std::istreambuf_iterator<char>(input),{}};
	if(raw.empty())return 3;
	unsigned long records=0,invalid=0,reads=0;
	for (unsigned spelling : syntax)
	for (unsigned width : modes)
	for (unsigned endian : endians)
	for (unsigned detail : details)
	for (unsigned output : {unsigned(CS_OPT_OFF),unsigned(CS_OPT_ON)}) {
		cs_mode mode=cs_mode(width|endian);csh handles[2]={};
		for (unsigned i=0;i<2;i++) {
			Api &api=i?b:a;
			if(api.open(arch,mode,&handles[i])!=CS_ERR_OK || api.opt(handles[i],CS_OPT_DETAIL,detail)!=CS_ERR_OK || api.opt(handles[i],CS_OPT_TEXT,output)!=CS_ERR_OK)return 4;
            if(arch==CS_ARCH_X86 && api.opt(handles[i],CS_OPT_SYNTAX,spelling)!=CS_ERR_OK)return 4;
		}
		auto check=[&](const uint8_t *start,size_t n,uint64_t addr,unsigned poison) {
			cs_insn insns[2];cs_detail details[2];size_t sizes[2]={n,n};const uint8_t *p[2]={start,start};uint64_t ip[2]={addr,addr};bool ok[2];cs_err errors[2];
			for(unsigned i=0;i<2;i++) {
				Api &api=i?b:a;
				std::memset(&insns[i],poison,sizeof(cs_insn));std::memset(&details[i],poison,sizeof(cs_detail));
				insns[i].detail=&details[i];ok[i]=api.next(handles[i],&p[i],&sizes[i],&ip[i],&insns[i]);errors[i]=api.error(handles[i]);
				if(insns[i].detail!=&details[i])std::exit(5);
				insns[i].detail=nullptr;
			}
			if(ok[0]!=ok[1]||errors[0]!=errors[1]||p[0]!=p[1]||sizes[0]!=sizes[1]||ip[0]!=ip[1]||std::memcmp(insns,insns+1,sizeof(cs_insn))||std::memcmp(details,details+1,sizeof(cs_detail))) {
				std::fprintf(stderr,"operand record difference at %llx length %zu mode %u detail %u text %u\n",(unsigned long long)addr,n,unsigned(mode),detail,output);std::exit(6);
			}
			if(ok[0] && detail) {
				cs_regs rs[2]{},ws[2]{};uint8_t nr[2]{},nw[2]{};
				for(unsigned i=0;i<2;i++) { insns[i].detail=&details[i]; errors[i]=(i?b:a).access(handles[i],&insns[i],rs[i],nr+i,ws[i],nw+i); }
				if(errors[0]!=errors[1]||nr[0]!=nr[1]||nw[0]!=nw[1]||std::memcmp(rs,rs+1,sizeof(cs_regs))||std::memcmp(ws,ws+1,sizeof(cs_regs)))std::exit(7);
				reads++;
			}
			records++;invalid+=!ok[0];return ok[0]?size_t(p[0]-start):size_t((arch==CS_ARCH_ARM && (width&CS_MODE_THUMB)) || arch==CS_ARCH_RISCV ? 2 : (arch==CS_ARCH_X86 ? 1 : 4));
		};
		for (size_t off=0;off<raw.size();) off+=check(raw.data()+off,raw.size()-off,0x100000+off,off&255);
		for (unsigned i=0;i<4096;i++) {
			uint32_t word=0x9e3779b9u*(i+1);uint8_t bytes[4]={uint8_t(word),uint8_t(word>>8),uint8_t(word>>16),uint8_t(word>>24)};
			for(unsigned n=0;n<=4;n++)check(bytes,n,0xffff0000+i,i&255);
		}
		a.close(handles);b.close(handles+1);
	}
	std::printf("%lu %lu %lu\n",records,invalid,reads);
}

