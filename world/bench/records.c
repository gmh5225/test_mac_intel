/* Hash complete public iterator records. Keep seeded padding and unused
 * slots, omit just the pointer and verify separately whether it is retained. */
#include <capstone/capstone.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __APPLE__
#include <CommonCrypto/CommonDigest.h>
#define SHA256_CTX CC_SHA256_CTX
#define SHA256_Init CC_SHA256_Init
#define SHA256_Update CC_SHA256_Update
#define SHA256_Final CC_SHA256_Final
#else
#define OPENSSL_SUPPRESS_DEPRECATED
#include <openssl/sha.h>
#endif
typedef struct {
	const char *name;
	cs_arch arch;
	cs_mode mode;
	unsigned step;
} target;
static const target targets[] = {
    { "x16", CS_ARCH_X86, CS_MODE_16, 1 },
    { "mips64el", CS_ARCH_MIPS, CS_MODE_MIPS64, 4 },
    { "sparc64", CS_ARCH_SPARC, CS_MODE_BIG_ENDIAN | CS_MODE_V9 | CS_MODE_64, 4 },
    { "esp32", CS_ARCH_XTENSA, CS_MODE_XTENSA_ESP32, 1 },
    { "x32", CS_ARCH_X86, CS_MODE_32, 1 },
    { "x64", CS_ARCH_X86, CS_MODE_64, 1 },
	{ "arm64", CS_ARCH_AARCH64, CS_MODE_ARM, 4 },
	{ "armel", CS_ARCH_ARM, CS_MODE_ARM, 4 },
	{ "armhf", CS_ARCH_ARM, CS_MODE_THUMB, 2 },
	{ "ppc64el", CS_ARCH_PPC, CS_MODE_64, 4 },
	{ "riscv64", CS_ARCH_RISCV, CS_MODE_RISCV64 | CS_MODE_RISCV_C, 2 },
	{ "mips", CS_ARCH_MIPS, CS_MODE_MIPS32, 4 },
	{ "sparc", CS_ARCH_SPARC, CS_MODE_BIG_ENDIAN | CS_MODE_32, 4 },
	{ "xtensa", CS_ARCH_XTENSA, CS_MODE_XTENSA_ESP32, 1 }
};
static void require(int ok)
{
	if (!ok) {
		fputs("invalid replay\n", stderr);
		exit(1);
	}
}
static void run(const target *t, const char *path, const uint8_t *data,
		size_t n, unsigned options)
{
	csh h;
	require(cs_open(t->arch, t->mode, &h) == CS_ERR_OK);
	bool detail = options & 2, text = options & 1, skip = options & 4;
	require(!cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF));
	require(!cs_option(h, CS_OPT_TEXT, text ? CS_OPT_ON : CS_OPT_OFF));
	if (skip)
		require(!cs_option(h, CS_OPT_SKIPDATA, CS_OPT_ON));
	SHA256_CTX hash;
	SHA256_Init(&hash);
	cs_insn ins;
	cs_detail d;
	memset(&d, 0xa5, sizeof d);
	memset(&ins, 0x5a, sizeof ins);
	ins.is_alias = ins.usesAliasDetails = ins.illegal = false;
	ins.detail = detail ? &d : NULL;
	uint64_t address = 0x100000;
	size_t left = n, success = 0, failed = 0;
	const uint8_t *at = data;
	while (left) {
		size_t before = left;
#ifdef REPLAY_FRESH
		/* The old library needs a fresh flag; never modify the timed harness. */
		ins.illegal = false;
#endif
		bool ok = cs_disasm_iter(h, &at, &left, &address, &ins);
		cs_err e = cs_errno(h);
		require(at == data + n - left &&
			address == 0x100000 + n - left);
		SHA256_Update(&hash, &e, sizeof e);
		SHA256_Update(&hash, &ok, sizeof ok);
		require(ins.detail == (detail ? &d : NULL));
		SHA256_Update(&hash, &ins, offsetof(cs_insn, detail));
		if (detail)
			SHA256_Update(&hash, &d, sizeof d);
		if (ok) {
			require(left < before);
			size_t delta = before - left;
			if (delta != ins.size) {
				require(skip && ins.id == 0 &&
					delta > sizeof(ins.bytes) &&
					ins.size == sizeof(ins.bytes));
				SHA256_Update(&hash, &delta, sizeof delta);
			}
			success++;
		} else {
			require(left == before);
			size_t delta = left < t->step ? left : t->step;
			left -= delta;
			at += delta;
			address += delta;
			failed++;
		}
	}
	unsigned char digest[32];
	SHA256_Final(digest, &hash);
	printf("%s %s %u %zu %zu ", t->name, path, options, success, failed);
	for (int i = 0; i < 32; i++)
		printf("%02x", digest[i]);
	putchar('\n');
	fflush(stdout);
	require(!cs_close(&h));
}
int main(int argc, char **argv)
{
	require(argc == 3);
	FILE *f = fopen(argv[2], "rb");
	require(f != NULL);
	require(!fseek(f, 0, SEEK_END));
	long len = ftell(f);
	require(len > 0);
	rewind(f);
	uint8_t *buf = malloc(len);
	require(buf && fread(buf, 1, len, f) == (size_t)len);
	fclose(f);
	for (size_t i = 0; i < sizeof(targets) / sizeof(*targets); i++)
		if (!strcmp(targets[i].name, argv[1])) {
			for (unsigned options = 0; options < 8; options++)
				run(&targets[i], argv[2], buf, len, options);
			free(buf);
			return 0;
		}
	return 1;
}
