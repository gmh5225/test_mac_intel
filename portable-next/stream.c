/* Exercise the ordinary public iterator, not a copied writer. Reuse both
 * caches across changes in detail, syntax and immediate display. */
#include <capstone/capstone.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

static csh h[2];
static cs_insn *cache[2][2];
static cs_detail *store[2];
static uint8_t *stop;
static unsigned phase, mode, number;
static size_t cases, good, bad, old_slot, retained, full, fresh, by_op[256];
static void one(const uint8_t *buf, size_t n, int record)
{
	uint8_t *src = stop - n;
	memcpy(src, buf, n);
	const uint8_t *ip[2] = { src, src };
	size_t left[2] = { n, n };
	uint64_t pc[2] = { UINT64_C(0xfffffffc), UINT64_C(0xfffffffc) };
	cs_insn out[2];
	cs_detail d[2];
	int ok[2];
	cs_err err[2];
	memset(d, 0x5a, sizeof(d));
	uint8_t fill = (cases & 1) ? 0xb6 : 0x37;
	for (unsigned side = 0; side < 2; side++) {
		cs_insn *item = cache[side][record];
		assert(item->detail == (record ? store[side] : NULL));
		memset(item, fill, sizeof(*item));
		item->illegal = item->is_alias = item->usesAliasDetails = false;
		item->detail = record ? store[side] : NULL;
		if (record)
			memset(item->detail, 0x5a, sizeof(cs_detail));
		ok[side] = cs_disasm_iter(h[side], ip + side, left + side,
					  pc + side, item);
		err[side] = cs_errno(h[side]);
		assert(item->detail == (record ? store[side] : NULL));
		if (record)
			memcpy(d + side, item->detail, sizeof(cs_detail));
		memcpy(out + side, item, sizeof(cs_insn));
		out[side].detail = NULL;
		if (record && !mode) {
			cs_detail prev;
			memset(&prev, 0x5a, sizeof(prev));
			assert(!memcmp(&prev, d + side, sizeof(prev)));
		}
	}
	assert(!memcmp(buf, src, n));
	if (ok[0] != ok[1] || ip[0] != ip[1] || left[0] != left[1] ||
	    pc[0] != pc[1] || err[0] != err[1] ||
	    memcmp(out, out + 1, sizeof(cs_insn)) ||
	    memcmp(d, d + 1, sizeof(cs_detail))) {
		fprintf(stderr,
			"mismatch phase=%u mode=%u unsigned=%u storage=%d n=%zu idx=%zu data=",
			phase, mode, number, record, n, cases);
		for (size_t i = 0; i < n; i++)
			fprintf(stderr, "%02x", buf[i]);
		fprintf(stderr, " ok=%d/%d err=%d/%d rem=%zu/%zu\n", ok[0],
			ok[1], err[0], err[1], left[0], left[1]);
		for (size_t i = 0; i < sizeof(*out); i++)
			if (((uint8_t *)out)[i] != ((uint8_t *)(out + 1))[i])
				fprintf(stderr, "insn %zu: %02x %02x\n", i,
					((uint8_t *)out)[i],
					((uint8_t *)(out + 1))[i]);
		for (size_t i = 0; i < sizeof(*d); i++)
			if (((uint8_t *)d)[i] != ((uint8_t *)(d + 1))[i])
				fprintf(stderr, "detail %zu: %02x %02x\n", i,
					((uint8_t *)d)[i],
					((uint8_t *)(d + 1))[i]);
		exit(3);
	}
	if (ok[0]) {
		const size_t used = out[0].size;
		assert(used && used <= n && ip[0] == src + used &&
		       left[0] == n - used &&
		       pc[0] == UINT64_C(0xfffffffc) + used);
		assert(!memcmp(out[0].bytes, src, used));
		if (record && mode) {
			cs_regs read[2], written[2];
			uint8_t nr[2], nw[2];
			for (int i = 0; i < 2; i++)
				assert(!cs_regs_access(h[i], cache[i][1],
						       read[i], nr + i,
						       written[i], nw + i));
			assert(nr[0] == nr[1] && nw[0] == nw[1] &&
			       !memcmp(read, read + 1,
				       nr[0] * sizeof(uint16_t)) &&
			       !memcmp(written, written + 1,
				       nw[0] * sizeof(uint16_t)));
		}
		by_op[buf[2]]++;
		good++;
	} else {
		assert(ip[0] == src && left[0] == n &&
		       pc[0] == UINT64_C(0xfffffffc));
		bad++;
	}
	cases++;
	if (mode) {
		if (record)
			full++;
		else
			old_slot++;
	} else {
		if (record)
			retained++;
		else
			fresh++;
	}
}
int main(void)
{
	long page = sysconf(_SC_PAGESIZE);
	assert(page > 64);
	uint8_t *mem = mmap(NULL, page * 2, PROT_READ | PROT_WRITE,
			    MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	assert(mem != MAP_FAILED);
	stop = mem + page;
	assert(!mprotect(stop, page, PROT_NONE));
	cs_opt_mnem custom = { X86_INS_UD2, "ud2" };
	for (unsigned side = 0; side < 2; side++) {
		assert(!cs_open(CS_ARCH_X86, CS_MODE_32, h + side));
		assert(!cs_option(h[side], CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT));
		if (side)
			assert(!cs_option(h[side], CS_OPT_MNEMONIC,
					  (size_t)&custom));
		cache[side][0] = cs_malloc(h[side]);
		assert(cache[side][0] && !cache[side][0]->detail);
		assert(!cs_option(h[side], CS_OPT_DETAIL, CS_OPT_ON));
		cache[side][1] = cs_malloc(h[side]);
		assert(cache[side][1] && cache[side][1]->detail);
		store[side] = cache[side][1]->detail;
	}
	const uint8_t ops[] = { 0x74, 0x75, 0x7c, 0xc6, 0xd0, 0xe5, 0xeb,
				0xf5, 0xfd, 0xfe, 0x70, 0x7d, 0xd6 };
	for (phase = 0; phase < 5; phase++) {
		mode = (phase == 0 || phase == 2 || phase == 4);
		number = (phase == 2);
		for (int side = 0; side < 2; side++) {
			assert(!cs_option(h[side], CS_OPT_DETAIL,
					  mode ? CS_OPT_ON : CS_OPT_OFF));
			assert(!cs_option(h[side], CS_OPT_UNSIGNED,
					  number ? CS_OPT_ON : CS_OPT_OFF));
			assert(!cs_option(h[side], CS_OPT_SYNTAX,
					  phase == 3 ? CS_OPT_SYNTAX_INTEL :
						       CS_OPT_SYNTAX_ATT));
		}
		for (int record = 0; record < 2; record++)
			for (unsigned j = 0; j < sizeof(ops); j++) {
				for (unsigned mr = 0; mr < 256; mr++) {
					uint8_t bytes[] = { 0x66, 0x0f, ops[j],
							    mr,	  0x24, 0x80,
							    0x11, 0xff, 0x80,
							    0xfe, 0x90 };
					for (size_t n = 0; n <= sizeof(bytes);
					     n++)
						one(bytes, n, record);
					if (phase < 2) {
						if (mr < 192 && (mr & 7) == 4) {
							for (unsigned sib = 0;
							     sib < 256; sib++) {
								bytes[4] = sib;
								for (size_t n =
									     5;
								     n <= 10;
								     n++)
									one(bytes,
									    n,
									    record);
							}
						}
						if (ops[j] == 0xc6 ||
						    ops[j] == 0x70) {
							bytes[4] = 0x24;
							unsigned
								mod = mr >> 6,
								rm = mr & 7,
								end = 4 +
								      (mod != 3 &&
								       rm == 4) +
								      (mod == 2 || (!mod &&
										    rm == 5) ?
									       4 :
								       mod == 1 ?
									       1 :
									       0);
							for (unsigned ctl = 0;
							     ctl < 256; ctl++) {
								bytes[end] =
									ctl;
								one(bytes,
								    end + 1,
								    record);
							}
						}
					}
				}
			}
	}
	assert(cases ==
	       10 * 13 * 256 * 12 + 4 * (13 * 24 * 256 * 6 + 2 * 256 * 256));
	for (size_t i = 0; i < sizeof(ops); i++)
		assert(by_op[ops[i]]);
	printf("%zu %zu %zu %zu %zu %zu %zu\n", cases, good, bad, old_slot,
	       retained, full, fresh);
	for (int i = 0; i < 2; i++) {
		cs_free(cache[i][0], 1);
		cs_free(cache[i][1], 1);
		assert(!cs_close(h + i));
	}
	assert(!munmap(mem, 2 * page));
}
