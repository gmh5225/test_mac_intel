/* Use the linked CMake consumer. Compare the complete initialized public
 * record stream to the original, including errors and consumed lengths. */
#include <capstone/capstone.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>

static uint8_t *end;
static size_t records, succeeds, accepted[2], short_forms;
static void put(const void *p, size_t n)
{
	if (fwrite(p, 1, n, stdout) != n)
		exit(2);
}
static void step(csh handle, const uint8_t *code, size_t n, bool detail)
{
	uint8_t *start = end - n;
	memcpy(start, code, n);
	const uint8_t *p = start;
	uint64_t ip = UINT64_C(0xfffffffc);
	size_t left = n;
	cs_insn o;
	cs_detail d;
	memset(&o, 0xa5, sizeof(o));
	o.is_alias = o.usesAliasDetails = o.illegal = false;
	memset(&d, 0x5a, sizeof(d));
	o.detail = detail ? &d : NULL;
	bool ok = cs_disasm_iter(handle, &p, &left, &ip, &o);
	cs_err err = cs_errno(handle);
	if (o.detail != (detail ? &d : NULL) || left > n || p != start + n - left)
		exit(3);
	o.detail = NULL;
	if (ok) {
		if (o.size != n - left || !o.size || memcmp(o.bytes, start, o.size))
			exit(4);
		succeeds++;
		accepted[code[0]==0xc4]++;
	} else {
		short_forms++;
	}
	put(&ok, sizeof(ok));
	put(&err, sizeof(err));
	put(&ip, sizeof(ip));
	put(&left, sizeof(left));
	put(&o, sizeof(o));
	if (detail)
		put(&d, sizeof(d));
	records++;
}
int main(void)
{
	size_t page = sysconf(_SC_PAGESIZE);
	void *mem = mmap(NULL, 2*page, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
	if (mem == MAP_FAILED)
		return 5;
	end = (uint8_t *)mem + page;
	if (mprotect(end, page, PROT_NONE))
		return 6;
	csh h;
	if (cs_open(CS_ARCH_X86, CS_MODE_32, &h))
		return 7;
	for (unsigned phase=0; phase<4; phase++) {
		bool detail = phase & 1;
		if (cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF) ||
		    cs_option(h, CS_OPT_SYNTAX, phase & 2 ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL))
			return 8;
		for (unsigned prefix=2; prefix<=3; prefix++) {
			uint8_t code[8]={prefix==2 ? 0xc5 : 0xc4};
			for (unsigned map=1; map<=(prefix==2?1:3); map++) {
				code[1]=0xe0|map;
				for (unsigned bits=0; bits<16; bits++) {
					code[prefix-1]=(prefix==2?0xc1:0x41)|(bits<<2);
					for (unsigned op=0; op<256; op++) {
						code[prefix]=op;
						code[prefix+1]=0xc0|((op+13*bits)%64);
						code[prefix+2]=37*op+bits;
						step(h,code,prefix+2,detail);
						step(h,code,prefix+3,detail);
					}
				}
			}
			for (unsigned bits=0; bits<256; bits++) {
				code[1]=bits;
				if (prefix==3) code[2]=(bits&1)?0x7d:0xfd;
				code[prefix]=0x72;
				code[prefix+1]=(bits&1)?0xd3:0x52;
				code[prefix+2]=bits;
				for (unsigned n=1; n<=prefix+3; n++)
					step(h,code,n,detail);
			}
		}
	}
	if (cs_close(&h))
		return 10;
	/* Compare ordinary legacy XMM register forms with and without REX,
	 * including the exact bound, a one-byte truncation, a following
	 * instruction and the corresponding memory form. */
	for (unsigned wide=0; wide<2; wide++) {
		if (cs_open(CS_ARCH_X86,wide ? CS_MODE_64 : CS_MODE_32,&h))
			return 11;
		for (unsigned phase=0; phase<4; phase++) {
			bool detail=phase&1;
			if (cs_option(h, CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF) ||
			    cs_option(h, CS_OPT_SYNTAX, phase & 2 ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL))
				return 12;
			for (unsigned r=0; r<=(wide?16:0); ++r) {
				unsigned n=4+(r!=0);
				uint8_t code[8]={0x66,0x0f};
				if (r) {
					code[1]=0x40+r-1;
					code[2]=0x0f;
				}
				for (unsigned op=0; op<256; op++) {
					code[n-2]=op;
					code[n-1]=0xc0|((op*5+r*13)%64);
					code[n]=0x90;
					step(h,code,n-1,detail);
					step(h,code,n,detail);
					step(h,code,n+1,detail);
					code[n-1]&=0x3f;
					step(h,code,n,detail);
				}
			}
		}
		if (!wide && cs_close(&h))
			return 13;
	}
	/* Keep one handle while transitioning into and out of the prepared
	 * route. Compare the whole retained detail even when decoding fails. */
	static const uint8_t samples[][12] = {
		{0x48,0x89,0xd8}, {0x48,0x8b,0x45,0xf0}, {0x48,0x83,0xec,0x20}, {0x0f,0x85,0x50,0xff,0xff,0xff},
		{0x66,0x0f,0x58,0xe1}, {0xc5,0xf8,0x58,0xc1}, {0xc4,0xe2,0x75,0x40,0xd5}, {0x62,0xf1,0x7c,0x48,0x58,0xc1},
		{0x62,0xf1,0x7c,0x58,0x58,0xc1}, {0x62,0xf1,0x7c,0x48,0x58,0x44,0x24,1}, {0x0f,0x1f,0x44,0,0}, {0xc5,0xf8,0x77},
		{0x75,0xfe}, {0xeb,0xd8}, {0xe8,0xff,0xff,0xff,0xff}, {0xc3}, {0x90}, {0x55}, {0x48,0x83,0xc0,0xfb}, {0x0f,0x0b}
	};
	for (unsigned phase=0; phase<6; phase++) {
		if (cs_option(h,CS_OPT_MODE,phase==1?CS_MODE_32:CS_MODE_64) ||
		    cs_option(h,CS_OPT_SYNTAX,phase==2?CS_OPT_SYNTAX_INTEL:CS_OPT_SYNTAX_ATT) ||
		    cs_option(h,CS_OPT_SKIPDATA,phase==3?CS_OPT_ON:CS_OPT_OFF) ||
		    cs_option(h,CS_OPT_TEXT,phase==4?CS_OPT_OFF:CS_OPT_ON))
			return 14;
		for (unsigned detail=0; detail<3; detail++) {
			if (cs_option(h,CS_OPT_DETAIL,detail==1?CS_OPT_ON:CS_OPT_OFF))
				return 15;
			for (unsigned hook=0;hook<4;hook++) {
				cs_opt_mnem m={X86_INS_MOV,hook&2?"custom_move":NULL};
				if (cs_option(h,CS_OPT_MNEMONIC,(size_t)&m) ||
				    cs_option(h,CS_OPT_UNSIGNED,hook&1?CS_OPT_ON:CS_OPT_OFF))
					return 16;
				for(size_t j=0;j<sizeof(samples)/sizeof(*samples);j++)
					for(size_t n=1;n<=sizeof(*samples);n++)
						step(h,samples[j],n,detail!=0);
			}
		}
	}
	/* Register immediates and memory fallbacks; absolute end, truncated tail and following byte.
	 * Reset nondefault options before exercising Intel. */
	cs_opt_mnem def = { X86_INS_MOV, NULL };
	if (cs_option(h, CS_OPT_MNEMONIC, (size_t)&def) ||
	    cs_option(h, CS_OPT_UNSIGNED, CS_OPT_OFF) ||
	    cs_option(h, CS_OPT_SKIPDATA, CS_OPT_OFF) ||
	    cs_option(h, CS_OPT_TEXT, CS_OPT_ON))
		return 17;
	const uint32_t values[] = { 0, 1, 9, 10, 15, 16, 127, 128, 255, 256, 4095,
		4096, 0x12345678, 0x7fffffff, 0x80000000, 0xffffffff };
	const uint8_t ops[] = { 0x81, 0x83, 0xc1, 0x68, 0x6a, 0xb8, 0xbf };
	for (unsigned wide=0; wide<2; ++wide) {
		if (cs_option(h, CS_OPT_MODE, wide ? CS_MODE_64 : CS_MODE_32))
			return 18;
		for (unsigned fmt=0; fmt<2; ++fmt) {
			if (cs_option(h, CS_OPT_SYNTAX, fmt ? CS_OPT_SYNTAX_ATT : CS_OPT_SYNTAX_INTEL))
				return 19;
			for (unsigned detail=0; detail<3; ++detail) {
				if (cs_option(h, CS_OPT_DETAIL, detail==1 ? CS_OPT_ON : CS_OPT_OFF))
					return 20;
				for (unsigned prefix=0; prefix<=(wide?16:0); ++prefix) {
					for (unsigned idx=0; idx<sizeof(ops); ++idx) {
						uint8_t op=ops[idx];
						for (unsigned m=0; m<(idx<3 ? 16u : 1u); ++m) {
							for (unsigned v=0; v<16; ++v) {
								uint8_t seq[16]={0};
								unsigned n=0;
								if (prefix)
									seq[n++]=0x3f+prefix;
								seq[n++]=op;
								if (idx<3)
									seq[n++]=(m<8 ? 0xc0 : 0x00)|((m&7)<<3)|((v+idx)&7);
								unsigned width=(op==0x83 || op==0x6a || op==0xc1) ? 1 : 4;
								for (unsigned i=0; i<width; ++i)
									seq[n++]=(uint8_t)(values[v]>>(8*i));
								seq[n]=0x90;
								for (unsigned limit=n-1; limit<=n+1; ++limit)
									step(h,seq,limit,detail!=0);
							}
						}
					}
				}
			}
		}
	}
	fprintf(stderr,"%zu %zu %zu %zu %zu\n",records,succeeds,accepted[0],accepted[1],short_forms);
	if (munmap(mem,2*page) || fflush(stdout))
		return 9;
	return cs_close(&h);
}
