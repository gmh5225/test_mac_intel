#include "arch/X86/X86ATTInstPrinter.c"

static unsigned policy, calls;
static uint64_t trace;
static int observe_number(char *out, size_t n, const char *fmt, va_list ap)
{
	va_list copy;
	va_copy(copy,ap);
	uint64_t value=va_arg(copy,uint64_t);
	va_end(copy);
	trace = (trace * 127 + n) ^ value;
	for (const char *p=fmt; *p; ++p) trace=trace*131+(unsigned char)*p;
	++calls;
	if (policy==2) return -1;
	if (policy==3) {if (n) {memset(out,'q',n-1);out[n-1]=0;}return (int)n+2;}
	return vsnprintf(out,n,fmt,ap);
}
int main(void)
{
	cs_vsnprintf_t normal=cs_vsnprintf;
	uint64_t states=0, observed=0;
	uint64_t values[]={0,1,8,9,10,11,15,16,127,128,255,256,4095,4096,0x7fffffff,0x80000000,0xffffffff,0x100000000ULL,0x7fffffffffffffffULL,0x8000000000000000ULL,UINT64_MAX};
	for(unsigned k=0;k<sizeof(values)/sizeof(*values);++k) for(unsigned dollar=0;dollar<=DOLLAR;++dollar) for(unsigned style=0;style<4;++style) for(policy=0;policy<4;++policy) {
		cs_vsnprintf=policy?observe_number:normal;
		for(unsigned flags=0;flags<16;++flags) for(unsigned i=0;i<SSTREAM_BUF_LEN+3;++i) {
			SStream a; memset(&a,0xa5,sizeof(a));
			a.is_closed=!!(flags&1);a.markup_stream=!!(flags&2);a.prefixed_by_markup=!!(flags&4);a.unsigned_num=!!(flags&8);
			a.index=i==SSTREAM_BUF_LEN+2?SIZE_MAX:i;
			if(a.index<SSTREAM_BUF_LEN)a.buffer[a.index]=0;
			SStream b=a; calls=0;trace=0;
			const char *fmt = style==0 ? (dollar?"$%" PRIu64:"%" PRIu64) :
                style==1 ? (dollar?"$0x%" PRIx64:"0x%" PRIx64) :
                style==2 ? (dollar?"$-%" PRIu64:"-%" PRIu64) :
                           (dollar?"$-0x%" PRIx64:"-0x%" PRIx64);
            SStream_concat(&a,fmt,values[k]);
            unsigned expected=calls;uint64_t args=trace;calls=0;trace=0;
            X86_ATT_format(&b,fmt,values[k]);
			if(memcmp(&a,&b,sizeof(a))||expected!=calls||args!=trace) {
				fprintf(stderr,"value=%" PRIx64 " flags=%u i=%u dollar=%u policy=%u\n",values[k],flags,i,dollar,policy);return 3;
			}
			++states;observed+=calls;
		}
	}
	cs_vsnprintf=normal;
	printf("{\"states\":%" PRIu64 ",\"callbacks\":%" PRIu64 "}\n",states,observed);
	return 0;
}
