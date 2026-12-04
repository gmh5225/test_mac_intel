#include "cs_priv.h"
#include "SStream.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
extern void ARM_printImm12OffsetNumber(SStream *, int32_t);
static unsigned calls;
static int observe(char *s, size_t n, const char *fmt, va_list a)
{
	++calls;
	return vsnprintf(s,n,fmt,a);
}
int main(void)
{
	const unsigned indices[]={0,65,501,505,506,510,511,512};
	const int edges[]={INT32_MIN,-4096,-1,0,1,9,10,15,16,255,256,4095,4096,INT32_MAX};
	unsigned long n=0, callbacks=0;
	for (unsigned cb=0; cb<2; ++cb) {
		cs_vsnprintf=cb ? observe : cs_default_vsnprintf;
		for (unsigned flags=0; flags<16; ++flags) {
			for (unsigned i=0;i<sizeof(indices)/sizeof(indices[0]);++i) {
				for (unsigned j=0;j<4096+sizeof(edges)/sizeof(edges[0]);++j) {
					int value=j<4096 ? (int)j : edges[j-4096];
					SStream a,b;
					memset(&a,0xa5,sizeof(a));a.index=indices[i];
					if (a.index<sizeof(a.buffer)) a.buffer[a.index]=0;
					a.unsigned_num=(flags&8)!=0;a.is_closed=(flags&1)!=0;
					a.markup_stream=(flags&2)!=0;a.prefixed_by_markup=(flags&4)!=0;
					memcpy(&b,&a,sizeof(b));calls=0;printInt32Bang(&a,value);
					unsigned expected=calls;calls=0;ARM_printImm12OffsetNumber(&b,value);
					if (expected!=calls || memcmp(&a,&b,sizeof(a))) return 2;
					callbacks+=expected;++n;
				}
			}
		}
	}
	cs_vsnprintf=cs_default_vsnprintf;printf("%lu %u\n",n,callbacks);
	return callbacks==0;
}

