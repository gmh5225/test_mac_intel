#include <capstone/capstone.h>
#include <sys/mman.h>
#include <unistd.h>
#include <dlfcn.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

struct Api {
	void *lib;
	size_t (*size)();
	void (*read)(void *, const uint8_t *, size_t, unsigned, unsigned);
	explicit Api(char *name) {
		lib = dlopen(name, RTLD_LOCAL | RTLD_NOW);
		if (!lib) { std::fprintf(stderr, "%s\n", dlerror()); std::exit(3); }
		size = reinterpret_cast<decltype(size)>(dlsym(lib,"raw_size"));
		read = reinterpret_cast<decltype(read)>(dlsym(lib,"raw_result"));
		if (!size || !read) std::exit(3);
	}
};
int main(int argc, char **argv) {
	if (argc != 3) return 1;
	Api base(argv[1]), trial(argv[2]);
	const size_t size = base.size(), page = sysconf(_SC_PAGESIZE);
	if (size!=trial.size() || size<64) return 2;
	std::vector<uint8_t> x(size), y(size);
	auto *mem=static_cast<uint8_t *>(mmap(nullptr,page*2,PROT_READ|PROT_WRITE,MAP_ANON|MAP_PRIVATE,-1,0));
	if (mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE)) return 3;
	uint64_t count=0;
	for(unsigned bits : {unsigned(CS_MODE_16),unsigned(CS_MODE_32),unsigned(CS_MODE_64)}) {
		for(unsigned family=0;family<4;++family) for(unsigned policy=0;policy<16;++policy)
		for(unsigned opcode=0;opcode<256;++opcode) for(unsigned shape=0;shape<16;++shape) {
			uint8_t b[16];unsigned n=0;
			uint8_t flags=uint8_t((policy&1?0x80:0) | (((opcode+shape)&15)<<3) | (policy&2?4:0) | (policy>>2));
			uint8_t map=uint8_t(1+(shape+policy)%3), rxb=uint8_t(((shape+opcode)&7)<<5);
			switch(family) {
			case 0: b[n++]=0xc5;b[n++]=uint8_t((rxb&0x80)|(flags&0x7f));break;
			case 1: b[n++]=0xc4;b[n++]=uint8_t(rxb|map);b[n++]=flags;break;
			case 2: b[n++]=0x62;b[n++]=uint8_t((rxb|0x10)|map);b[n++]=uint8_t(flags|4);
				b[n++]=uint8_t(((policy&3)<<5)|8|(shape&7));break;
			default: b[n++]=0x8f;b[n++]=uint8_t(rxb|(map+7));b[n++]=flags;break;
			}
			b[n++]=uint8_t(opcode);b[n++]=uint8_t(shape*16+(opcode+policy)%16);b[n++]=0x25;
			b[n++]=0x80;b[n++]=0xff;b[n++]=0x7f;b[n++]=0xf8;
			const unsigned mode=bits|((shape%3)==1?CS_MODE_X86_INTEL:(shape%3)==2?CS_MODE_X86_AMD:0);
			auto probe=[&](const uint8_t *src,unsigned length,unsigned seed) {
				uint8_t *p=mem+page-length;std::memcpy(p,src,length);
				base.read(x.data(),p,length,mode,seed);trial.read(y.data(),p,length,mode,seed);
				if (std::memcmp(x.data(),y.data(),size)) {
					size_t i=0;while (x[i]==y[i])++i;
					std::fprintf(stderr,"raw difference bits=%u mode=%u seed=%u offset=%zu input",bits,mode,seed,i);
					for(unsigned j=0;j<length;++j)std::fprintf(stderr," %02x",p[j]);
					std::fputc('\n',stderr);std::exit(6);
				}
				++count;
			};
			probe(b,n,0);probe(b,(opcode+shape+policy)%(n+1),(opcode>>2)&3);
			uint8_t prefix[17];prefix[0]=uint8_t((shape&1)?0x67:((shape&2)?0xf0:0x66));std::memcpy(prefix+1,b,n);
			probe(prefix,n+1,(opcode+policy)&3);
		}
	}
	std::printf("%llu %zu\n",(unsigned long long)count,size);
	return munmap(mem,2*page)!=0;
}

