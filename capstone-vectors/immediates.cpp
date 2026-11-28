#define main compare_program_main
#include "compare.cpp"
#undef main
int main(int argc, char **argv) {
	if (argc != 3) return 2;
	Api left(argv[1]),right(argv[2]);
	const long page=sysconf(_SC_PAGESIZE);
	auto mem=static_cast<uint8_t*>(mmap(nullptr,page*2,PROT_READ|PROT_WRITE,MAP_ANON|MAP_PRIVATE,-1,0));
	if(mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE))return 3;
	uint64_t total=0;
	for (auto bits : {CS_MODE_16,CS_MODE_32,CS_MODE_64}) {
		Session a(left,CS_ARCH_X86,bits),b(right,CS_ARCH_X86,bits);
		cs_opt_mnem hook{X86_INS_UD2,"ud2"};
		a.set(CS_OPT_MNEMONIC,reinterpret_cast<uintptr_t>(&hook));
		for (unsigned mode=0;mode!=8;++mode) {
			for(auto *s:{&a,&b}) {
				s->set(CS_OPT_DETAIL,(mode&1)?CS_OPT_ON:CS_OPT_OFF);
				s->set(CS_OPT_UNSIGNED,(mode&2)?CS_OPT_ON:CS_OPT_OFF);
				s->set(CS_OPT_TEXT,(mode&4)?CS_OPT_OFF:CS_OPT_ON);
			}
			for(unsigned k=0;k<16384;++k) {
				const unsigned reg=k&7, opcode=(k>>3)&7;
				const uint32_t numbers[]={k, k*2654435761u,~(1u<<(k&31)),(1u<<(k&31))-1};
				uint32_t value=numbers[(k>>6)&3];uint8_t code[16]={};
				unsigned n=0;
				if((k&0x100) && bits==CS_MODE_64)code[n++]=0x40|((k>>10)&15);
				switch(opcode) {
				case 0:code[n++]=0xb8+reg;break;
				case 1:code[n++]=0x81;code[n++]=0xc0|((k>>6)&63);break;
				case 2:code[n++]=0x68;break;
				case 3:code[n++]=0xf7;code[n++]=0xc0|reg;break;
				case 4:code[n++]=0xc7;code[n++]=0x40|reg;code[n++]=uint8_t(k);break;
				case 5:code[n++]=0x83;code[n++]=0xc0|((k>>6)&63);break;
				case 6:code[n++]=0xc1;code[n++]=0xc0|((k>>6)&63);break;
				default:code[n++]=0x6a;break;
				}
				for(unsigned i=0;i<8;++i)code[n++]=uint8_t((i&4?~value:value)>>(8*(i&3)));
				for (unsigned size : {n, k%n}) {
					cs_insn rec[2];cs_detail dt[2];bool ok[2];size_t len[2]={size,size};
					auto start=mem+page-size; std::memcpy(start,code,size);
					const uint8_t *ptr[2]={start,start};uint64_t ip[2]={UINT64_MAX-3,UINT64_MAX-3};
					for(unsigned side=0;side<2;++side) {
						auto &s=side?b:a;
						std::memset(rec+side,0x5a,sizeof(*rec));std::memset(dt+side,0x5a,sizeof(*dt));
						rec[side].is_alias=rec[side].usesAliasDetails=rec[side].illegal=false;
						rec[side].detail=(mode&1)?dt+side:nullptr;
						ok[side]=s.api.next(s.h,ptr+side,len+side,ip+side,rec+side);
						check(rec[side].detail==((mode&1)?dt+side:nullptr),"detail slot");
						rec[side].detail=nullptr;
					}
					if(ok[0]!=ok[1]||len[0]!=len[1]||ip[0]!=ip[1]||ptr[0]!=ptr[1]||a.api.error(a.h)!=b.api.error(b.h)||std::memcmp(dt,dt+1,sizeof(*dt))||std::memcmp(rec,rec+1,sizeof(*rec))) {
						std::fprintf(stderr,"immediate mismatch bits=%d options=%u k=%u size=%u\n",int(bits),mode,k,size);return 1;
					}
					++total;
				}
			}
		}
	}
	std::printf("%" PRIu64 "\n",total);
}
