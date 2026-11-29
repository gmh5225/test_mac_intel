#include "SStream.h"
#include "include/capstone/aarch64.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
	uint64_t cases = 0;
	for (unsigned cc = AArch64CC_EQ; cc <= AArch64CC_NV; ++cc) {
		const char *name = AArch64CC_getCondCodeName((AArch64CC_CondCode)cc);
		if (strlen(name) != 2)
			return 1;
		for (unsigned index = 0; index <= SSTREAM_BUF_LEN; ++index) {
			for (unsigned flags = 0; flags < 16; ++flags) {
				SStream reference = { 0 };
				memset(reference.buffer, 'q', sizeof(reference.buffer));
				reference.buffer[index < SSTREAM_BUF_LEN ? index : SSTREAM_BUF_LEN - 1] = 0;
				reference.index = index;
				reference.is_closed = (flags & 1) != 0;
				reference.markup_stream = (flags & 2) != 0;
				reference.prefixed_by_markup = (flags & 4) != 0;
				reference.unsigned_num = (flags & 8) != 0;
				SStream actual = reference;
				(SStream_concat0)(&reference, name);
				SStream_concat0_n(&actual, name, 2);
				if (memcmp(&reference, &actual, sizeof(actual))) {
					fprintf(stderr, "cc=%u index=%u flags=%u\n", cc,index,flags);
					return 2;
				}
				++cases;
			}
		}
	}
	printf("%llu\n", (unsigned long long)cases);
	return 0;
}

