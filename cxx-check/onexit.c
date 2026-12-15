#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef uint32_t W;
uint8_t GLOBAL[65536];
#define FLAG (GLOBAL + OFFSET)
volatile W expected, after, choice, testesi, testbp, q, seen, called, report, stopped, filtered, faults;
__declspec(noinline) W QUERY(void) { ++seen; return q; }
__declspec(noinline) W REPORT(W v) { report=v; return 23; }
#define A 0x3456abcdU
#define B 0x99abcdefU
#define TEST_CODE 0xe1261337U
__declspec(noinline) W __stdcall registered(W saved,W z,W pc) {
  ++called;
  if (saved!=testesi || z || pc!=expected) ++faults;
  return 17;
}
int __cdecl test_filter(W a,W b) __asm__("__seh_filter_dll");
int __cdecl test_filter(W a,W b) {
  ++filtered;
  if (a!=A || b!=B) ++faults;
  RaiseException(TEST_CODE,0,0,0);
  return 0;
}
BODY
__attribute__((naked)) W invoke(void) {
  __asm__("pushl %esi\n\tpushl %ebp\n\tmovl _testbp,%ebp\n\tmovl _testesi,%esi\n\t"
          "pushl $0x99abcdef\n\tpushl $0x3456abcd\n\tpushl _choice\n\t"
          "movl $1f,_expected\n\tcalll _ENTRY\n1: movl %esi,_after\n\t"
          "addl $12,%esp\n\tpopl %ebp\n\tpopl %esi\n\tmovzbl %al,%eax\n\tretl");
}
static int observe(EXCEPTION_POINTERS *x) {
  CONTEXT *c=x->ContextRecord;
  EXCEPTION_RECORD *r=x->ExceptionRecord;
  if (r->ExceptionCode==TEST_CODE && filtered==1 && stopped==1) return EXCEPTION_EXECUTE_HANDLER;
  if (r->ExceptionCode!=EXCEPTION_BREAKPOINT || stopped || report!=5 ||
      *(const BYTE*)r->ExceptionAddress!=0xcc ||
      (uintptr_t)r->ExceptionAddress<(uintptr_t)&ENTRY ||
      (uintptr_t)r->ExceptionAddress>=(uintptr_t)&ENTRY+187) return EXCEPTION_CONTINUE_SEARCH;
  ++stopped;
  W *s=(W*)c->Esp;
  if (s[0]!=5 || s[1]!=testesi || s[2]!=testbp || s[3]!=expected || s[4]!=choice ||
      s[5]!=A || s[6]!=B || c->Esi!=choice || c->Ebp!=c->Esp+8) ++faults;
  if (c->Eip==(W)r->ExceptionAddress) ++c->Eip;
  if (c->Eip!=(W)r->ExceptionAddress+1) return EXCEPTION_EXECUTE_HANDLER;
  return EXCEPTION_CONTINUE_EXECUTION;
}
__declspec(noinline) static W check(void) {
  __try { return invoke(); }
  __except(observe(GetExceptionInformation())) { return 9; }
}
int main(void) {
  W normal=0, resume=0, callbacks=0;
  for(W i=0;i<3;i++)for(W j=0;j<2;j++)for(W k=0;k<2;k++)
    for(W p=0;p<2;p++)for(W t=0;t<3;t++) {
      memset(FLAG-1,0,30);
      *FLAG=(BYTE)j;
      choice=i<2?i:(W)&registered;
      q=k; testbp=p?1:0x38751234;testesi=t?0x87654321u*t:0;
      seen=called=report=stopped=filtered=faults=after=0;
      W result=check(), bad=i==2 && !j;
      W callback=bad && !k && p;
      W ok=result==(bad?9:1) && *FLAG==!bad && (bad || after==testesi) && seen==!j &&
        called==callback && stopped==bad && filtered==bad && report==bad*5 && !faults;
      if(!bad && !j && (i || !k))for(W h=3;h<27;h++)if(FLAG[h]!=255)ok=0;
      if (FLAG[-1] || FLAG[1] || FLAG[2] || FLAG[27])ok=0;
      if(!ok) {
        printf("failed %u %u %u %u %u result=%u seen=%u called=%u stopped=%u filtered=%u report=%u faults=%u\n",i,j,k,p,t,result,seen,called,stopped,filtered,report,faults);
        return 1;
      }
      normal+=!bad;resume+=bad;callbacks+=callback;
    }
  printf("ONEXIT OK normal=%u resumed=%u callbacks=%u\n",normal,resume,callbacks);
  return normal!=60 || resume!=12 || callbacks!=3;
}
