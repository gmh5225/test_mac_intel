#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <capstone/capstone.h>

unsigned long long probe_counts[4];
extern bool X86_disasmIterText(csh, const uint8_t **, size_t *, uint64_t *, cs_insn *);


static uint64_t digest(uint64_t value, const void *buffer, size_t length)
{
	const uint8_t *s = buffer;
	while (length--)
		value = (value ^ *s++) * UINT64_C(1099511628211);
	return value;
}

int main(int argc, char **argv)
{
	if (argc < 2)
		return 2;
	csh handle;
	const cs_mode mode = argc == 5 && !strcmp(argv[3], "32") ?
					CS_MODE_32 : CS_MODE_64;
	if (cs_open(CS_ARCH_X86, mode, &handle) != CS_ERR_OK)
		return 3;
	if (argc != 5)
		return 4;
	const bool detail = !strcmp(argv[4], "2");
	if (cs_option(handle, CS_OPT_TEXT, !strcmp(argv[4], "0") ? CS_OPT_OFF : CS_OPT_ON) ||
	    cs_option(handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_INTEL) ||
	    cs_option(handle, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF))
		return 5;
	FILE *input = fopen(argv[1], "rb"), *index = fopen(argv[2], "r");
	if (!input || !index || fseek(input, 0, SEEK_END))
		return 6;
	const long length = ftell(input);
	if (length <= 0 || fseek(input, 0, SEEK_SET))
		return 7;
	uint8_t *data = malloc((size_t)length);
	if (!data || fread(data, 1, (size_t)length, input) != (size_t)length)
		return 8;
	cs_insn *insn = cs_malloc(handle);
	if (!insn)
		return 9;
	cs_detail *allocated = insn->detail;
	memset(insn, 0xa5, sizeof(*insn));
	insn->detail = allocated;
	if (allocated)
		memset(allocated, 0xa5, sizeof(*allocated));
	uint64_t off, len, ip, good = 0, bad = 0, checksum = 0;
	memset(probe_counts, 0, 4*sizeof(*probe_counts));
	while (fscanf(index, "%"SCNu64" %"SCNu64" %"SCNu64, &off, &len, &ip) == 3) {
		if (off > (uint64_t)length || len > (uint64_t)length - off)
			return 10;
		const uint8_t *cursor = data + off;
		size_t left = (size_t)len;
		while (left) {
			const uint64_t before = ip;
			if (!cs_disasm_iter(handle, &cursor, &left, &ip, insn)) {
				++bad;
				++cursor;
				--left;
				++ip;
				continue;
			}
			if (ip - before != insn->size || !insn->size)
				return 11;
			++good;
			checksum = digest(checksum, insn, offsetof(cs_insn, detail));
			if (detail) {
				checksum = digest(checksum, insn->detail, offsetof(cs_detail, x86) + sizeof(cs_x86));
				cs_regs read, write;
				uint8_t nr, nw;
				if (cs_regs_access(handle, insn, read, &nr, write, &nw))
					return 12;
				checksum = digest(checksum, read, nr * sizeof(*read));
				checksum = digest(checksum, write, nw * sizeof(*write));
			}
		}
	}
	printf("%"PRIu64" %"PRIu64" %"PRIu64" %llu %llu %llu %llu\n", good, bad, checksum,
	       probe_counts[0], probe_counts[1], probe_counts[2], probe_counts[3]);
    extern unsigned long long id_census[2][8][8];
    for(unsigned p=0;p<2;++p)for(unsigned n=0;n<8;++n)for(unsigned a=0;a<8;++a)
        if (id_census[p][n][a]) printf("%u %u %u %llu\n",p,n,a,id_census[p][n][a]);
    free(data);
	fclose(index);
	fclose(input);
	cs_free(insn, 1);
	cs_close(&handle);
	return 0;
}
