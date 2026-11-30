
#include <stdint.h>
#include <string.h>
extern uint64_t before(void *,void *), after(void *,void *);
extern uint64_t before_patch(void *,void *), after_patch(void *,void *);
static uint64_t trace[64];
static unsigned calls;
static void *expected_bank;
static int bad_identity;
void observe_guest(void *ctx, uint64_t x) {
 unsigned char *p=ctx;
 trace[calls++]=x;
 p[1]^=(unsigned char)x;
}
uint64_t observe_bank(void *s, void *ctx) {
 unsigned char *p=s, *c=ctx;
 if(s!=expected_bank) bad_identity=1;
 uint64_t hash=17;
 for(unsigned j=0;j<64;j++) hash=(hash*131)^p[j];
 trace[calls++]=hash;
 /* Mutate both cached and otherwise untouched bytes at an opaque boundary. */
 for(unsigned j=0;j<64;j++) p[j]^=(unsigned char)(j*13+c[1]);
 c[2]++;
 return c[3] && c[2]>=c[3] ? UINT64_C(0x8000000000000017) : 0;
}
int main(void) {
 for(unsigned k=0;k<2048;k++) {
  unsigned char a[96], b[96], ca[8], cb[8];
  for(unsigned j=0;j<96;j++) a[j]=(unsigned char)(k*29+j*71);
  for(unsigned j=0;j<8;j++) ca[j]=(unsigned char)(k*7+j);
  ca[0]=k&15; ca[2]=0; ca[3]=(k>>4)&7;
  memcpy(b,a,96); memcpy(cb,ca,8);
  unsigned off=1+(k&15);uint64_t saved[64];
  calls=0; expected_bank=a+off;
  uint64_t ra=before(a+off,ca);unsigned n=calls;
  memcpy(saved,trace,n*8);
  calls=0; expected_bank=b+off;
  uint64_t rb=after(b+off,cb);
  if(bad_identity || ra!=rb || calls!=n || memcmp(saved,trace,n*8) ||
     memcmp(a,b,96) || memcmp(ca,cb,8)) return 1;
  if(before_patch(a+off,ca)!=after_patch(b+off,cb) || memcmp(a,b,96)) return 2;
 }
 return 0;
}
