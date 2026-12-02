#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#define CS_MNEMONIC_SIZE 32
#include "prefix.inc"

static size_t reference(char *dest, const unsigned char *text)
{
	size_t off = 0;
	while (off < CS_MNEMONIC_SIZE - 1 && text[off] &&
	       text[off] != ' ' && text[off] != '\t') {
		dest[off] = text[off] == '|' ? ' ' : (char)text[off];
		++off;
	}
	while (text[off] && text[off] != ' ' && text[off] != '\t')
		++off;
	while (text[off] == ' ' || text[off] == '\t')
		++off;
	return off;
}

static int compare(const unsigned char *text)
{
	unsigned char a[48], b[48];
	memset(a, 0xa5, sizeof(a));
	memset(a + 8, 0, CS_MNEMONIC_SIZE);
	memcpy(b, a, sizeof(b));
	size_t ref = reference((char *)a + 8, text);
	size_t got = splitOperandBoundary((char *)b + 8, (const char *)text);
	if (got == ref && !memcmp(a, b, sizeof(a)))
		return 1;
	fprintf(stderr, "boundary or public bytes differ at %zu/%zu\n", got, ref);
	return 0;
}

int main(void)
{
	size_t page = (size_t)sysconf(_SC_PAGESIZE);
	unsigned char *buf = mmap(NULL, page * 2, PROT_READ|PROT_WRITE,
				  MAP_PRIVATE|MAP_ANON, -1, 0);
	if (buf == MAP_FAILED || mprotect(buf + page, page, PROT_NONE)) return 2;
	uint64_t checks = 0;
	/* Ending each test at the guard page covers every alignment, including
	 * empty strings and truncation past the public mnemonic capacity. */
	for (size_t length = 0; length <= 79; ++length) {
		unsigned char *p = buf + page - length - 1;
		for (size_t slot = 0; slot <= length; ++slot) {
			for (unsigned x = 0; x < 256; ++x) {
				for (unsigned y = 0; y < 8; ++y) {
					memset(p, 'm', length);
					if (slot < length) p[slot] = (unsigned char)x;
					static const unsigned char tail[8] = {0,'|',' ',9,31,123,128,255};
					if (slot + 1 < length) p[slot + 1] = tail[y];
					if (slot + 2 < length) p[slot + 2] = ' ';
					if (slot + 3 < length) p[slot + 3] = '\t';
					p[length] = 0;
					if (!compare(p)) return 3;
					++checks;
				}
			}
		}
	}
	munmap(buf, page * 2);
	printf("%" PRIu64 "\n", checks);
	return 0;
}

