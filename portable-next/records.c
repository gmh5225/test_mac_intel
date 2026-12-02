#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint64_t feed(uint64_t h, const void *data, size_t n)
{
	const uint8_t *p = (const uint8_t *)data;
	for (size_t i = 0; i < n; ++i)
		h = (h ^ p[i]) * UINT64_C(1099511628211);
	return h;
}

int main(int argc, char **argv)
{
	if (argc != 2) return 1;
	FILE *f = fopen(argv[1], "rb");
	if (!f || fseek(f, 0, SEEK_END)) return 2;
	long size = ftell(f);
	if (size <= 0 || fseek(f, 0, SEEK_SET)) return 2;
	uint8_t *raw = (uint8_t *)malloc((size_t)size);
	if (!raw || fread(raw, 1, (size_t)size, f) != (size_t)size) return 2;
	fclose(f);
	const unsigned modes[] = {CS_MODE_32, CS_MODE_64, CS_MODE_32 | CS_MODE_BOOKE};
	uint64_t hash = UINT64_C(14695981039346656037), cases = 0, accepted = 0;
	for (unsigned m = 0; m < 3; ++m)
	for (unsigned be = 0; be < 2; ++be)
	for (unsigned text = 0; text < 2; ++text)
	for (unsigned detail = 0; detail < 2; ++detail) {
		csh handle;
		cs_mode mode = (cs_mode)(modes[m] | (be ? CS_MODE_BIG_ENDIAN : 0));
		if (cs_open(CS_ARCH_PPC, mode, &handle) != CS_ERR_OK ||
		    cs_option(handle, CS_OPT_TEXT, text ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK ||
		    cs_option(handle, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF) != CS_ERR_OK) return 3;
		for (size_t off = 0; off < (size_t)size;) {
			const uint8_t *p = raw + off;
			size_t left = (size_t)size - off;
			uint64_t ip = UINT64_C(0x100000) + off;
			cs_insn insn;
			cs_detail d;
			memset(&insn, (int)(off & 255), sizeof(insn));
			memset(&d, (int)(off & 255), sizeof(d));
			insn.detail = &d;
			bool ok = cs_disasm_iter(handle, &p, &left, &ip, &insn);
			cs_err err = cs_errno(handle);
			if (insn.detail != &d || p < raw + off || (ok && p == raw + off)) return 4;
			insn.detail = NULL;
			hash = feed(hash, &err, sizeof(err));
			hash = feed(hash, &left, sizeof(left));
			hash = feed(hash, &ip, sizeof(ip));
			hash = feed(hash, &insn, sizeof(insn));
			hash = feed(hash, &d, sizeof(d));
			accepted += ok;
			++cases;
			off = ok ? (size_t)(p - raw) : off + 4;
		}
		cs_close(&handle);
	}
	free(raw);
	printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n", cases, accepted, hash);
	return 0;
}

