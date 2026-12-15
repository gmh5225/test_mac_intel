
#include <stdint.h>
void __stdcall ExitProcess(int);
void __stdcall RaiseException(unsigned,unsigned,unsigned,void*);
int __attribute__((returns_twice)) __cdecl _setjmp3(int32_t*,int,...);
void __cdecl _longjmpex(int32_t*,int);
void __stdcall _seh_longjmp_unwind(void*);
int32_t buf[64];
unsigned result;
__declspec(noinline) void go(void) {
  volatile unsigned n=0; if(_setjmp3(buf,2,_seh_longjmp_unwind,-1)==0){
    __try {
      __try {
        __try {
          __try {
           ++n;
           if(1)RaiseException(0xc0000095,0,0,0);
          }__finally {++n;}
        }__finally {++n;_longjmpex(buf,1);}
      }__finally {++n;}
    }__except(1) {n+=100;}
  }
  ++n;result=n;
}
void mainCRTStartup(void){go();ExitProcess(result);}
