#define main other_address_tests
#include "memory-records.cpp"
#undef main

struct Call {
	std::string format, bytes;
	size_t capacity;
	int result;
	bool operator==(const Call& rhs) const {
		return format==rhs.format && bytes==rhs.bytes && capacity==rhs.capacity && result==rhs.result;
	}
};
static std::vector<Call> traces[2];
static unsigned style;
template<unsigned side> static int callback(char *out,size_t n,const char *fmt,va_list args) {
	int value=vsnprintf(out,n,fmt,args);
	if(style==1 && n>1) { out[0]='@'; out[1]=0; value=1; }
	if(style==2 && n) { out[0]=0; value=-1; }
	traces[side].push_back({fmt,n ? std::string(out,strnlen(out,n)) : std::string(),n,value});
	return value;
}
int main(int argc,char**argv) {
	if(argc!=3) return 2;
	Api base(argv[1]),candidate(argv[2]);
	cs_opt_mem old_hooks={malloc,calloc,realloc,free,callback<0>}, new_hooks={malloc,calloc,realloc,free,callback<1>};
	check(base.option(0,CS_OPT_MEM,reinterpret_cast<size_t>(&old_hooks))==CS_ERR_OK,"baseline allocator");
	check(candidate.option(0,CS_OPT_MEM,reinterpret_cast<size_t>(&new_hooks))==CS_ERR_OK,"candidate allocator");
	Checks counts;uint64_t calls=0;
	for (auto width:{CS_MODE_16,CS_MODE_32,CS_MODE_64}) for (bool detail:{false,true}) {
		Session a(base,CS_ARCH_X86,width),b(candidate,CS_ARCH_X86,width);
		a.set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF); b.set(CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF);
		for(auto syntax:{CS_OPT_SYNTAX_INTEL,CS_OPT_SYNTAX_MASM,CS_OPT_SYNTAX_ATT}) {
			a.set(CS_OPT_SYNTAX,syntax); b.set(CS_OPT_SYNTAX,syntax);
			for(style=0;style<3;++style) for(unsigned prefix:{0u,0x64u,0x66u,0x67u,0x48u,0x49u})
			for(unsigned form:{0x40u,0x80u,0x84u,0x85u,0x04u,0x05u})
			for(unsigned disp:{0u,1u,9u,10u,127u,128u,0x7fffffffu,0x80000000u,0xffffffffu}) {
				uint8_t bytes[10]; unsigned n=0;
				if(prefix) bytes[n++]=uint8_t(prefix);
				bytes[n++]=0x8b;bytes[n++]=uint8_t(form);
				if((form&7)==4)bytes[n++]=0x24;
				for(unsigned i=0;i<4;++i)bytes[n++]=uint8_t(disp>>(8*i));
				traces[0].clear();traces[1].clear();observe(a,b,bytes,n,detail,counts);
				if(traces[0]!=traces[1])return 5;
				calls+=traces[0].size();
			}
		}
	}
	if(calls<2000)return 6;
	std::printf("%" PRIu64 " %" PRIu64 "\n",counts.attempts,calls);
}

