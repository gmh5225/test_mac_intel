#include <capstone/capstone.h>
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>
extern "C" { unsigned long long full_records; int measured_route(csh,int); bool X86_disasmIterText(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *); }
int main(int argc,char **argv)
{
	if(argc!=5) return 2;
	std::ifstream raw(argv[1],std::ios::binary), spans(argv[2]);std::vector<uint8_t> code((std::istreambuf_iterator<char>(raw)),{});
	csh h,ref;bool details=argv[3][0]=='2';
	if(cs_open(CS_ARCH_X86,CS_MODE_32,&h)||cs_open(CS_ARCH_X86,CS_MODE_32,&ref)) return 2;
	cs_opt_mnem normal={X86_INS_UD2,"ud2"};
	if(cs_option(ref,CS_OPT_MNEMONIC,reinterpret_cast<size_t>(&normal))) return 2;
	for(csh u:{h,ref}) if(cs_option(u,CS_OPT_DETAIL,details?CS_OPT_ON:CS_OPT_OFF)) return 2;
	int route=measured_route(h,!strcmp(argv[4],"generic"));measured_route(ref,1);
	auto api=!strcmp(argv[4],"private")?X86_disasmIterText:cs_disasm_iter;
	cs_insn *x=cs_malloc(h),*y=cs_malloc(ref);if(!x||!y)return 2;
	uint64_t valid=0,bad=0,bytes=0,calls=0,hash=0,attempts=0,ip;size_t off,left;
	while(spans>>off>>left>>ip) {
		if(off>code.size()||left>code.size()-off) return 2;
		bytes+=left;const uint8_t *at=code.data()+off;
		while(left) {
			const uint8_t *b=at;size_t n=left;uint64_t a=ip;uint64_t initial=full_records;
			const bool ok=api(h,&at,&left,&ip,x);uint64_t step=full_records-initial;calls+=step;++attempts;
			if(step>1||cs_disasm_iter(ref,&b,&n,&a,y)!=ok||b!=at||left!=n||a!=ip||cs_errno(h)!=cs_errno(ref)) return 3;
			if(!ok){++at;--left;++ip;++bad;continue;}
			if(x->id!=y->id||x->size!=y->size||strcmp(x->mnemonic,y->mnemonic)||strcmp(x->op_str,y->op_str))return 3;
			if(details && memcmp(x->detail,y->detail,offsetof(cs_detail,x86)+sizeof(cs_x86))){
                auto *a=(const unsigned char*)x->detail,*b=(const unsigned char*)y->detail;size_t at=0;while(at<offsetof(cs_detail,x86)+sizeof(cs_x86)&&a[at]==b[at])++at;
                std::fprintf(stderr,"detail offset %zu %s %s pc=%llx bytes=",at,x->mnemonic,x->op_str,(unsigned long long)(ip-x->size));for(unsigned i=0;i<x->size;++i)std::fprintf(stderr,"%02x",x->bytes[i]);std::fputc(10,stderr);return 4;
            }
			++valid;hash=hash*31+x->size+x->id;
		}
	}
	if(!spans.eof()||!valid) return 2;
	std::printf("%llu %llu %llu %llu %llu %llu %d\n",(unsigned long long)bytes,(unsigned long long)valid,(unsigned long long)bad,(unsigned long long)hash,(unsigned long long)calls,(unsigned long long)attempts,route);
	cs_free(x,1);cs_free(y,1);return cs_close(&h)||cs_close(&ref);
}
