#include "cs_priv.h"
#include "arch/X86/X86SimpleOutput.h"
#define GET_REGINFO_ENUM
#include "arch/X86/X86GenRegisterInfo.inc"
#include "arch/X86/X86GenRegisterName1.inc"
#define X86_INTEL_BASE_DISPLACEMENT
#include "writer.inc"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int custom(char *s, size_t n, const char *fmt, va_list args)
{
	return vsnprintf(s, n, fmt, args);
}

int main(void)
{
	const size_t offsets[] = {0, 1, 3, 14, 63, 301, 488, 489, 490, 500, 510, 511, 512, SIZE_MAX};
	const int64_t disps[] = {INT64_MIN, (int64_t)INT32_MIN - 1, INT32_MIN, -4097, -256, -129, -128,
		-127, -16, -15, -10, -9, -1, 0, 1, 9, 10, 15, 16, 127, 128, 255, 256, 4096, INT32_MAX,
		(int64_t)INT32_MAX + 1, INT64_MAX};
	uint64_t count = 0, admitted = 0;
	for (unsigned base = 0; base <= X86_NUM_TARGET_REGS + 2; ++base) {
		const bool table_reg = base && base < X86_NUM_TARGET_REGS;
		const char *name = table_reg ? getRegisterName(base) : "";
		if (table_reg && (!strlen(name) || strlen(name) > 7 || strlen(name) != getRegisterNameLength(base))) return 2;
		for (unsigned i = 0; i < sizeof(disps)/sizeof(*disps); ++i) {
			int64_t disp = disps[i];
			for (unsigned j = 0; j < sizeof(offsets)/sizeof(*offsets); ++j) {
				for (unsigned flags = 0; flags < 32; ++flags) {
					SStream a,b;
					memset(&a, 0xa5, sizeof(a));
					a.index = offsets[j];
					if (a.index < sizeof(a.buffer)) a.buffer[a.index] = '\0';
					a.is_closed = flags & 1;
					a.markup_stream = flags & 2;
					a.prefixed_by_markup = flags & 4;
					a.unsigned_num = flags & 8;
					cs_vsnprintf = flags & 16 ? custom : cs_default_vsnprintf;
					memcpy(&b, &a, sizeof b);
					bool want = table_reg && disp >= INT32_MIN && disp <= INT32_MAX && !(flags & 17) &&
						!(a.markup_stream && a.prefixed_by_markup) && offsets[j] <= sizeof(a.buffer) - 23;
					bool hit = printBaseDisplacement(&a, base, disp);
					if (want) {
						char suffix[24]="";
						uint64_t magnitude = disp < 0 ? (uint64_t)(-disp) : (uint64_t)disp;
						if (disp) snprintf(suffix,sizeof suffix,magnitude <= 9 ? " %c %" PRIu64 : " %c 0x%" PRIx64,
								 disp < 0 ? '-' : '+',magnitude);
						int n=snprintf(b.buffer+b.index, sizeof(b.buffer)-b.index, "[%s%s]",name,suffix);
						if (n < 3 || (size_t)n >= sizeof(b.buffer)-b.index) return 3;
						b.index+=(size_t)n;
					}
					if (want != hit || memcmp(&a,&b,sizeof a)) {
						fprintf(stderr, "base %u disp %" PRId64 " offset %zu flags %u\n",base,disp,offsets[j],flags);
						return 4;
					}
					++count;
					admitted+=hit;
				}
			}
		}
	}
	printf("%" PRIu64 " %" PRIu64 "\n",count,admitted);
	return 0;
}

