#include <stdint.h>
#include <stdbool.h>
static _Alignas(16) uint8_t bytes[0x10000];
static volatile int ctl[6];
__declspec(dllimport) int __cdecl _initialize_onexit_table(void *);
__declspec(dllimport) int *__cdecl __p__commode(void);
#define unk_400000 bytes
#define g_404000_bytes (*(struct {uint8_t b[65536];}*)(bytes+0x4000))
#define _builtin_return_address __builtin_return_address
#define _set_app_type(v) (ctl[4]=(v))
#define _set_fmode(v) (ctl[5]=(v))
#define _seh_filter_dll(...) (__builtin_trap(), 0)
#define sub_402AE2(...) (*(volatile uint32_t*)(bytes+16668)!=0)
#define sub_402342(...) (__builtin_trap(),0)
#define sub_401FC1 entry

int8_t sub_401FC1(void* arg0, int32_t arg1, int32_t arg2) {
    _Alignas(16) struct frame_401FC1 {
        uint8_t gap0[16];
        uint32_t var_m10;
        uint32_t var_mC;
        int32_t var_m8;
        int32_t var_m4;
        uint8_t gap20[32];
    } stack_storage;
    int32_t t36_2;
    int32_t t36_4;
    uint32_t v10;
    int8_t v11;
    int32_t v12;
    int8_t v20;
    int32_t v5;
    uint32_t v6;
    uint32_t v7;
    uint32_t v8;

    stack_storage.var_m4 = (uintptr_t)__builtin_frame_address(1);
    if (*(int8_t *)(uintptr_t)(&g_404000_bytes.b[1133])) {
        return 1;
    }
    if ((uintptr_t)arg0 && (uintptr_t)arg0 != 1) {
        stack_storage.var_m8 = (__builtin_trap(), 0 /* incoming register has no definition at 0x401FD1 */);
        stack_storage.var_mC = 5;
        stack_storage.var_m10 = 0x402047;
        sub_402342(5);
        __debugbreak();
        v6 = (uintptr_t)&stack_storage.var_m10;
        stack_storage.var_m10 = (uintptr_t)&stack_storage.var_m4;
        *(uint32_t *)(v6 - 4) = 0x402050;
        v5 = sub_402AE2();
        if (v5 == 0) {
            if (*(int32_t *)(v6 + 0xC) == 1) {
                t36_2 = (uint32_t)_builtin_return_address(0);
                v7 = v6 - 4;
                *(int32_t *)(v6 - 4) = t36_2;
                v8 = v7 - 4;
                *(int32_t *)(v7 - 4) = v5;
                t36_4 = *(int32_t *)(v6 + 8);
                ((uint32_t (*)())(uintptr_t)((uintptr_t)arg0))(t36_4, v5, t36_2);
                v6 = v8 - 4;
            }
        }
        v10 = v6 - 4;
        *(int32_t *)(v6 - 4) = arg2;
        *(int32_t *)(v10 - 4) = arg1;
        v11 = (uint8_t)(_seh_filter_dll(arg1, (struct _EXCEPTION_POINTERS *)arg2));
        return v11;
    }
    v12 = sub_402AE2();
    if (v12 && (uintptr_t)arg0 == 0) {
        stack_storage.var_mC = (uint32_t)(uintptr_t)&g_404000_bytes.b[1136];
        stack_storage.var_m10 = 0x401FF5;
        if (_initialize_onexit_table((struct _onexit_table_t *)(uint32_t)(uintptr_t)&g_404000_bytes.b[1136])) {
            v20 = 0;
            return v20;
        }
        stack_storage.var_mC = (uint32_t)(uintptr_t)&g_404000_bytes.b[1148];
        stack_storage.var_m10 = 0x402004;
        if (!_initialize_onexit_table((struct _onexit_table_t *)(uint32_t)(uintptr_t)&g_404000_bytes.b[1148])) {
            *(uint8_t *)(uintptr_t)(&g_404000_bytes.b[1133]) = 1;
            v20 = 1;
            return v20;
        }
        v20 = 0;
        return v20;
    }
    *(uint32_t *)(uintptr_t)(&g_404000_bytes.b[1136]) = 0xFFFFFFFF;
    *(uint32_t *)(uintptr_t)(&g_404000_bytes.b[1140]) = 0xFFFFFFFF;
    *(uint32_t *)(uintptr_t)(&g_404000_bytes.b[1144]) = 0xFFFFFFFF;
    *(uint32_t *)(uintptr_t)(&g_404000_bytes.b[1148]) = 0xFFFFFFFF;
    *(uint32_t *)(uintptr_t)(&g_404000_bytes.b[1152]) = 0xFFFFFFFF;
    *(uint32_t *)(uintptr_t)(&g_404000_bytes.b[1156]) = 0xFFFFFFFF;
    *(uint8_t *)(uintptr_t)(&g_404000_bytes.b[1133]) = 1;
    v20 = 1;
    return v20;
}

#define sub_401B52 caller
#define sub_402228() 0x4000
#define sub_402225() 0
int32_t sub_401B52(void) {
    int32_t v12;
    int32_t v2;
    int32_t v21;
    int8_t v25;
    int32_t v28;
    int32_t v5;
    int32_t v6;
    int8_t v7;

    _set_app_type(1);
    v2 = sub_402228();
    _set_fmode(v2);
    v5 = sub_402225();
    v6 = (uintptr_t)__p__commode();
    *(int32_t *)((uint32_t)v6) = v5;
    v7 = (uint8_t)((uint32_t)((uint8_t)sub_401FC1((void*)(uintptr_t)1, 0, 0)));
return v7;
}

_Static_assert(sizeof(void*)==4,"requires x86");
int main(void) {
  int *commode=__p__commode();
  unsigned int before=*commode;
  int checks=0;
  for(unsigned init=0;init<=1;++init)for(unsigned started=0;started<=1;++started) {
    for(unsigned kind=0;kind<4;++kind) {
      if(kind==2 && !init)continue;
      unsigned *actual=(unsigned*)(bytes+17520);
      unsigned reference[6]={0};
      for(int t=0;t<6;++t)actual[t]=0;
      bytes[17520-4]=0xa6;bytes[17520+24]=0x71;
      bytes[17520-3]=(uint8_t)init;
      *(volatile unsigned*)(bytes+16668)=started;
      if(!init) {
        if(kind==0 && started) {
          if(_initialize_onexit_table(reference)||_initialize_onexit_table(reference+3))return 1;
        } else for(int t=0;t<6;++t)reference[t]=0xffffffff;
      }
      *commode=7;
      unsigned result;
if(kind==3){result=caller();if(ctl[4]!=1||ctl[5]!=0x4000)return 7;}else
      result=(uint8_t)entry((void*)(uintptr_t)kind,0xa7d80316,0xd8431164);
      if(result!=1 || bytes[17520-3]!=1)return 2;
      if(bytes[17520-4]!=0xa6 || bytes[17520+24]!=0x71)return 3;
      for(int t=0;t<6;++t)if(actual[t]!=reference[t])return 4;
      if(*commode!=(kind==3?0:7))return 5;
      ++checks;
    }
  }
  *commode=before;
  return checks==14?0:6;
}
