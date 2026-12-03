#include "arch/X86/X86ATTInstPrinter.c"

static unsigned policy, calls;
static uint64_t trace;
static int observe_reg(char *out, size_t n, const char *fmt, va_list ap)
{
	if (strcmp(fmt,"%%%s") != 0) abort();
	va_list copy;
	va_copy(copy,ap);
	const char *name=va_arg(copy,const char *);
	va_end(copy);
	trace=trace*131+n;
	for (const char *p=name;*p;++p) trace=trace*131+(unsigned char)*p;
	++calls;
	if (policy==2) return -1;
	if (policy==3) {
		if(n) {memset(out,'q',n-1);out[n-1]=0;}
		return (int)n+2;
	}
	return vsnprintf(out,n,fmt,ap);
}
int main(void)
{
	const unsigned count=LEGACY_REGS+X86_FEATURE_MC_GPR_BANK_SIZE*X86_FEATURE_MC_GPR_BANK_COUNT;
	cs_vsnprintf_t normal=cs_vsnprintf;
	uint64_t states=0, observed=0;
	for (unsigned slot=0;slot<count;++slot) {
		unsigned reg=slot<LEGACY_REGS?1+slot:X86_FEATURE_MC_GPR_BASE+slot-LEGACY_REGS;
		const char *name=reg>=X86_FEATURE_MC_GPR_BASE?X86_featureExtensionMCRegisterName(reg):getRegisterName(reg);
		if (!name) return 2;
		for (policy=0;policy<4;++policy) {
			cs_vsnprintf=policy?observe_reg:normal;
			for(unsigned flags=0;flags<16;++flags) for(unsigned i=0;i<SSTREAM_BUF_LEN+3;++i) {
				SStream a;
				memset(&a,0xa5,sizeof(a));
				a.is_closed=!!(flags&1);a.markup_stream=!!(flags&2);
				a.prefixed_by_markup=!!(flags&4);a.unsigned_num=!!(flags&8);
				a.index=i==SSTREAM_BUF_LEN+2 ? SIZE_MAX : i;
				if(a.index<SSTREAM_BUF_LEN)a.buffer[a.index]=0;
				SStream b=a;
				calls=0;trace=0;SStream_concat(&a,"%%%s",name);
				unsigned expected=calls;uint64_t args=trace;
				calls=0;trace=0;printRegName(&b,reg);
				if (memcmp(&a,&b,sizeof(a)) || expected!=calls || args!=trace) {
					fprintf(stderr,"reg=%u state=%u index=%u policy=%u\n",reg,flags,i,policy);return 3;
				}
				++states;observed+=calls;
			}
		}
	}
	cs_vsnprintf=normal;
	for(unsigned length=0; length<=65; ++length) {
		char name[66];
		memset(name,'q',length);name[length]=0;
		for(unsigned at=0; at<SSTREAM_BUF_LEN+1; ++at) {
			SStream expected, actual;
			memset(&expected,0xa5,sizeof(expected));expected.index=at;
			expected.is_closed=false;expected.markup_stream=false;
			expected.prefixed_by_markup=false;expected.unsigned_num=false;
			if(at<SSTREAM_BUF_LEN)expected.buffer[at]=0;
			actual=expected;
			SStream_concat(&expected,"%%%s",name);
			X86_ATT_appendRegister(&actual,"%%%s",name);
			if(memcmp(&expected,&actual,sizeof(actual))) return 9;
		}
	}
	printf("{\"names\":%u,\"states\":%llu,\"callbacks\":%llu}\n",count,(unsigned long long)states,(unsigned long long)observed);
	return 0;
}
