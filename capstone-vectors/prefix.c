#include <emmintrin.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "prefix.inc"

static int check(const uint8_t *p) {
	char a[16],b[16];
	memset(a,0x95,sizeof(a));
	memset(b,0x95,sizeof(b));
	memset(a,0,8);
	unsigned n=0;
	for (;n!=8 && p[n]!=0 && p[n]!=' ' && p[n]!='\t' && p[n]!='|';n++)
		a[n]=(char)p[n];
	unsigned out=copyMnemonicPrefix8(b,(const char*)p);
	if (n!=out || memcmp(a,b,sizeof(a))) {
		fprintf(stderr,"first difference at length %u vs %u\n",n,out);
		return 0;
	}
	return 1;
}

int main(void) {
	size_t page=(size_t)sysconf(_SC_PAGESIZE);
	uint8_t *map=mmap(NULL,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
	if (map==MAP_FAILED || mprotect(map+page,page,PROT_NONE)) return 2;
	uint64_t checked=0;
	for (unsigned align=0;align<16;align++) {
		uint8_t *p=map+page-8-align;
		for(unsigned pos=0;pos<8;pos++)
		for(unsigned a=0;a<256;a++)
		for(unsigned b=0;b<256;b++) {
			memset(p,'m',8);
			p[pos]=(uint8_t)a;p[(pos+1)%8]=(uint8_t)b;
			if(!check(p))return 3;
			++checked;
		}
	}
	munmap(map,2*page);
	printf("%llu\n",(unsigned long long)checked);
	return 0;
}

