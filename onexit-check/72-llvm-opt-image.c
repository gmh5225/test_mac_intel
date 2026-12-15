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

uint8_t sub_401FC1(void* arg0, uint32_t arg1, uint32_t arg2) {
    void* v4;
    uint8_t ld0;
    uint8_t common_ret_op5;
    uint32_t call6;
    uint32_t call907;
    uint32_t call1078;
    uint32_t EAX_11_09;
    uint8_t EAX_13_0_low10;
    uint32_t call14011;
    uint32_t call1512;
    void* v3;
    uint32_t retaddr12;
    uint32_t ld1791;
    uint32_t call19213;
    uint32_t ESP_9_014;
    uint32_t call20215;
    _Alignas(16) struct {
        uint8_t gap0[4];
        uint32_t var_m1C;
        uint32_t var_m18;
        uint32_t var_m14;
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap20[96];
    } frame0;

    v4 = __builtin_frame_address(1);
    frame0.var_m4 = (uint32_t)v4;
    ld0 = 0;
    for (unsigned image_byte16 = 0; image_byte16 < 1; ++image_byte16)
        ((uint8_t*)&ld0)[image_byte16] = ((volatile uint8_t*)(unk_400000 + 17517))[image_byte16];
    if ((uint8_t)(ld0) == (uint8_t)(0)) {
        goto L_bb_2;
    } else {
        common_ret_op5 = 1;
        goto L_common_ret;
    }
L_common_ret:
    return common_ret_op5;
L_bb_2:
    if ((unsigned)arg0 < (unsigned)(void*)2) {
        goto L_bb_4;
    } else {
        goto L_bb_12;
    }
L_bb_4:
    call6 = sub_402AE2();
    if ((((unsigned)call6 != 0) ? (arg0 == (void*)0) : 0)) {
        goto L_bb_6;
    } else {
        goto L_bb_9;
    }
L_bb_6:
    frame0.var_mC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4470U);
    frame0.var_m10 = 0x401FF5;
    call907 = _initialize_onexit_table((struct _onexit_table_t *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4470U)));
    if (!(call907)) {
        goto L_bb_7;
    } else {
        EAX_13_0_low10 = 0;
        common_ret_op5 = EAX_13_0_low10;
        goto L_common_ret;
    }
L_bb_7:
    frame0.var_mC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x447CU);
    frame0.var_m10 = 0x402004;
    call1078 = _initialize_onexit_table((struct _onexit_table_t *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x447CU)));
    if (!(call1078)) {
        EAX_11_09 = call1078;
        goto L_bb_10;
    } else {
        EAX_13_0_low10 = 0;
        common_ret_op5 = EAX_13_0_low10;
        goto L_common_ret;
    }
L_bb_9:
    { uint32_t image_bits17 = -1;
        for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
            ((volatile uint8_t*)(unk_400000 + 17520))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
    }
    { uint32_t image_bits19 = -1;
        for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
            ((volatile uint8_t*)(unk_400000 + 17524))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
    }
    { uint32_t image_bits21 = -1;
        for (unsigned image_byte22 = 0; image_byte22 < 4; ++image_byte22)
            ((volatile uint8_t*)(unk_400000 + 17528))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
    }
    { uint32_t image_bits23 = -1;
        for (unsigned image_byte24 = 0; image_byte24 < 4; ++image_byte24)
            ((volatile uint8_t*)(unk_400000 + 17532))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
    }
    { uint32_t image_bits25 = -1;
        for (unsigned image_byte26 = 0; image_byte26 < 4; ++image_byte26)
            ((volatile uint8_t*)(unk_400000 + 17536))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
    }
    { uint32_t image_bits27 = -1;
        for (unsigned image_byte28 = 0; image_byte28 < 4; ++image_byte28)
            ((volatile uint8_t*)(unk_400000 + 17540))[image_byte28] = ((const uint8_t*)&image_bits27)[image_byte28];
    }
    EAX_11_09 = call6;
L_bb_10:
    { uint8_t image_bits29 = 1;
        for (unsigned image_byte30 = 0; image_byte30 < 1; ++image_byte30)
            ((volatile uint8_t*)(unk_400000 + 17517))[image_byte30] = ((const uint8_t*)&image_bits29)[image_byte30];
    }
    EAX_13_0_low10 = (uint8_t)(((EAX_11_09 & -256) | 1));
    common_ret_op5 = EAX_13_0_low10;
    goto L_common_ret;
L_bb_12:
    frame0.var_m8 = (__builtin_trap(), 0 /* no recovered machine state (source address unavailable) */);
    frame0.var_mC = 5;
    frame0.var_m10 = 0x402047;
    call14011 = sub_402342(5);
    __debugbreak();
    frame0.var_m10 = (uint32_t)(uintptr_t)(&frame0.var_m4);
    frame0.var_m14 = 0x402050;
    call1512 = sub_402AE2();
    if ((((unsigned)call1512 == 0) ? ((unsigned)frame0.var_m4 == 1) : 0)) {
        goto L_bb_14;
    } else {
        ESP_9_014 = (uint32_t)(uintptr_t)(&frame0.var_m10);
        goto L_bb_15;
    }
L_bb_14:
    v3 = __builtin_return_address(0);
    retaddr12 = (uint32_t)v3;
    frame0.var_m14 = retaddr12;
    frame0.var_m18 = call1512;
    ld1791 = frame0.var_m8;
    frame0.var_m1C = ld1791;
    call19213 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(arg0))(ld1791, call1512, retaddr12);
    ESP_9_014 = (uint32_t)(uintptr_t)(&frame0.var_m1C);
L_bb_15:
    *(uint32_t *)((void*)(ESP_9_014 + -4)) = arg2;
    *(uint32_t *)((void*)(ESP_9_014 + -8)) = arg1;
    call20215 = _seh_filter_dll(arg1, (struct _EXCEPTION_POINTERS *)(uintptr_t)(arg2));
    common_ret_op5 = (uint8_t)(call20215);
    goto L_common_ret;
}

#define sub_401B52 caller
#define sub_402228() 0x4000
#define sub_402225() 0
uint32_t sub_401B52() {
    uint32_t call673;
    uint32_t call754;
    uint32_t call785;
    uint32_t call806;
    uint8_t call897;
    uint32_t call1129;
    uint32_t call1180;
    uint32_t call13010;
    uint32_t call14912;
    uint32_t call18416;
    uint32_t call1901;
    uint32_t call20217;
    uint8_t call21318;
    uint32_t call22519;
    uint32_t call23120;
    uint32_t call23621;
    uint32_t call24622;

    _set_app_type(1);
    call673 = sub_402228();
    call754 = _set_fmode(call673);
    call785 = sub_402225();
    call806 = ((uint32_t)(uintptr_t)__p__commode());
    *(uint32_t *)((void*)call806) = call785;
    call897 = sub_401FC1((void*)1, 0, 0);
return call897;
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
