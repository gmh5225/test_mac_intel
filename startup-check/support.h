#include <stdint.h>
#include <stdbool.h>
typedef uintptr_t W;
typedef uint32_t U;
typedef void (*_tls_callback_type)(void);
#define GetExceptionCode() ((U)_exception_code())
#define GetExceptionInformation() ((struct _EXCEPTION_POINTERS *)_exception_info())
struct _EXCEPTION_POINTERS { U *record; void *context; };
__declspec(dllimport) void __stdcall RaiseException(U,U,U,const W *);
int __cdecl printf(const char*,...);
#define SIGNAL 0xE1243461U
#define APP 0x87654321U
static volatile U input,lockword,reports,locks,filtered,final_status,at_exit,failures,stage,called,managed,early,tls_seen,active_slots,managed_checks;
static W slots[2];static W *addresses[2];static U expected_app,optimized;
static U argc0=3; static char **argv0;
__declspec(noinline) static void signal_case(void) {
  RaiseException(SIGNAL,0,0,0);
  ++failures;
}
__declspec(noinline) static W start(U flag) {
  if(flag!=1)++failures;
  return input;
}
__declspec(noinline) static W acquire(void) {
  ++locks;
  if(stage==1)signal_case();
  return lockword;
}
__declspec(noinline) static W report(U reason) {
  ++reports;
  if(reason!=7)++failures;
  if(stage==reports+1)signal_case();
  return 0x5423;
}
__declspec(noinline) static W release_lock(U v) {
  if((uint8_t)v!=(uint8_t)lockword)++failures;
  return 0;
}
__declspec(noinline) static W get_first(void){return(W)addresses[0];}
__declspec(noinline) static W get_second(void){return(W)addresses[1];}
__declspec(noinline) static W guard_slot(W p) {
  if(p!=(W)addresses[tls_seen & 1])++failures;
  ++tls_seen;
  return 0;
}
__declspec(noinline) static W user_main(){
  ++called;
  return expected_app;
}
__declspec(noinline) static W is_managed(void){++managed_checks;return managed;}
__declspec(noinline) static W uninit(U a,U b){if((uint8_t)a!=!optimized || (uint8_t)b)++failures;return 1;}
__declspec(noinline) static int test_filter(U code,struct _EXCEPTION_POINTERS *p) {
  ++filtered;
  if(code!=SIGNAL||!p || *p->record!=SIGNAL)++failures;
  return 0;
}
__declspec(noinline) static int filter64(struct _EXCEPTION_POINTERS *p,void *frame) {
  return test_filter(*p->record,p);
}
__declspec(noinline) __declspec(noreturn) static void stop_test(U status) {
  ++at_exit;
  final_status=status;
  signal_case();
  __builtin_trap();
}
#define _seh_filter_exe test_filter
#define exit stop_test
#define _exit stop_test
#define _cexit() ((void)0)
#define _c_exit() ((void)0)
#define _register_thread_local_exe_atexit_callback(x) ((void)(++failures))
#define _get_initial_narrow_environment() (argv0)
#define __p___argc() (&argc0)
#define __p___argv() (&argv0)
#define _initterm_e(a,b) ((void)(a),(void)(b), (int)early)
#define _initterm(a,b) ((void)(a),(void)(b))
typedef W (*runner)(W);
__declspec(noinline) static W drive(runner fn,W reg) {
  __try { return fn(reg); }
  __except(GetExceptionCode()==SIGNAL?1:0) {return 9;}
}
__declspec(noinline) static int verify(const char *name,runner fn,volatile U *state,U spec,W *first,W *second,U app) {
  addresses[0]=first;addresses[1]=second;expected_app=app;optimized=spec;
  const U lows[]={0,1,0xff,0x8743cabd};
  const W values[]={(W)0,(W)0x12345678,(W)0x89abcdf5,(W)0xffffffff,(W)0x4455667712345678ull};
  U total=0;
  for(U i=0;i<5;i++)for(U l=0;l<4;l++)for(U path=0;path<9;path++) {
#ifndef _WIN64
    if(path==1)continue;
#endif
    W v=values[i];
    input=path>2;
    *state=path<6?1:path==6?0:2;
    lockword=lows[l];early=path==6;managed=path==8;
    stage=path==0?2:path==1?3:path==3?1:path==4?2:0;
    reports=locks=filtered=final_status=at_exit=failures=called=tls_seen=managed_checks=0;
    *first=*second=1;
    W rv=drive(fn,v);
    U r=path==0?1:path<=2?2:path==4||path==5?1:0;
#ifndef _WIN64
    if (path==2) r=1;
#endif
    U gotexit=path==2||path==5||path==7;
    U expect_filter=(path==3||path==4||path==5||path==7);
    U expected=path==7?app:(U)v;
#ifdef _WIN64
    if(path==5)expected=(expected&~255u)|(lows[l]&255u);
    if(path==1||path==2)expect_filter=1;
#else
#endif
    if(failures || reports!=r || locks!=input || filtered!=expect_filter || at_exit!=gotexit ||
       (gotexit && final_status!=expected) || (U)rv!=(path==6?255:path==8?app:9) ||
       called!=(path>=7) || tls_seen!=(path>=7?2:0)) {
      printf("FAIL %s i%u l%u p%u rv%X faults%u reports%u locks%u filters%u exit%u status%X expected%X called%u tls%u\n",
         name,i,l,path,(U)rv,failures,reports,locks,filtered,at_exit,final_status,expected,called,tls_seen);
      return 1;
    }
    ++total;
  }
  printf("VERIFIED %s %u\n",name,total);
  return 0;
}
