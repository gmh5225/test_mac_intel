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
#define sub_402792(...) (*(volatile uint32_t*)(bytes+16660)!=0)
#define sub_401FF8(...) (__builtin_trap(),0)
#define sub_401C77 entry

uint8_t sub_401C77(void* arg0, uint32_t arg1, uint32_t arg2) {
    void* v4;
    uint8_t ld0;
    uint32_t call5;
    uint32_t call906;
    uint32_t call1077;
    uint8_t EAX_13_0_low8;
    uint32_t call1409;
    uint32_t call1512;
    void* v3;
    uint32_t retaddr10;
    uint32_t ld1791;
    uint32_t call19211;
    uint32_t ESP_9_012;
    uint32_t call20213;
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
    for (unsigned image_byte14 = 0; image_byte14 < 1; ++image_byte14)
        ((uint8_t*)&ld0)[image_byte14] = ((volatile uint8_t*)(unk_400000 + 16713))[image_byte14];
    if ((uint8_t)(ld0) != (uint8_t)(0)) {
        return 1;
    }
    if (!((uint32_t)arg0)) {
        goto L_bb_4;
    }
    if ((uint32_t)arg0 != 1) {
        goto L_bb_12;
    }
L_bb_4:
    call5 = sub_402792();
    if (!(call5) || (uint32_t)arg0) {
        goto L_bb_9;
    }
    frame0.var_mC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x414CU);
    frame0.var_m10 = 0x401CAB;
    call906 = _initialize_onexit_table((struct _onexit_table_t *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x414CU)));
    if (call906) {
        EAX_13_0_low8 = 0;
        goto L_bb_11;
    }
    frame0.var_mC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4158U);
    frame0.var_m10 = 0x401CBA;
    call1077 = _initialize_onexit_table((struct _onexit_table_t *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4158U)));
    if (!(call1077)) {
        goto L_bb_10;
    } else {
        EAX_13_0_low8 = 0;
        goto L_bb_11;
    }
L_bb_9:
    { uint32_t image_bits19 = -1;
        for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
            ((volatile uint8_t*)(unk_400000 + 16716))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
    }
    { uint32_t image_bits21 = -1;
        for (unsigned image_byte22 = 0; image_byte22 < 4; ++image_byte22)
            ((volatile uint8_t*)(unk_400000 + 16720))[image_byte22] = ((const uint8_t*)&image_bits21)[image_byte22];
    }
    { uint32_t image_bits23 = -1;
        for (unsigned image_byte24 = 0; image_byte24 < 4; ++image_byte24)
            ((volatile uint8_t*)(unk_400000 + 16724))[image_byte24] = ((const uint8_t*)&image_bits23)[image_byte24];
    }
    { uint32_t image_bits25 = -1;
        for (unsigned image_byte26 = 0; image_byte26 < 4; ++image_byte26)
            ((volatile uint8_t*)(unk_400000 + 16728))[image_byte26] = ((const uint8_t*)&image_bits25)[image_byte26];
    }
    { uint32_t image_bits27 = -1;
        for (unsigned image_byte28 = 0; image_byte28 < 4; ++image_byte28)
            ((volatile uint8_t*)(unk_400000 + 16732))[image_byte28] = ((const uint8_t*)&image_bits27)[image_byte28];
    }
    { uint32_t image_bits29 = -1;
        for (unsigned image_byte30 = 0; image_byte30 < 4; ++image_byte30)
            ((volatile uint8_t*)(unk_400000 + 16736))[image_byte30] = ((const uint8_t*)&image_bits29)[image_byte30];
    }
L_bb_10:
    { uint8_t image_bits31 = 1;
        for (unsigned image_byte32 = 0; image_byte32 < 1; ++image_byte32)
            ((volatile uint8_t*)(unk_400000 + 16713))[image_byte32] = ((const uint8_t*)&image_bits31)[image_byte32];
    }
    EAX_13_0_low8 = 1;
L_bb_11:
    return EAX_13_0_low8;
L_bb_12:
    frame0.var_m8 = (__builtin_trap(), 0 /* no recovered machine state (source address unavailable) */);
    frame0.var_mC = 5;
    frame0.var_m10 = 0x401CFD;
    call1409 = sub_401FF8(5);
    __debugbreak();
    frame0.var_m10 = (uint32_t)(uintptr_t)(&frame0.var_m4);
    frame0.var_m14 = 0x401D06;
    call1512 = sub_402792();
    if (call1512) {
        ESP_9_012 = (uint32_t)(uintptr_t)(&frame0.var_m10);
        goto L_bb_15;
    }
    if ((unsigned)frame0.var_m4 != 1) {
        ESP_9_012 = (uint32_t)(uintptr_t)(&frame0.var_m10);
        goto L_bb_15;
    }
    v3 = __builtin_return_address(0);
    retaddr10 = (uint32_t)v3;
    frame0.var_m14 = retaddr10;
    frame0.var_m18 = call1512;
    ld1791 = frame0.var_m8;
    frame0.var_m1C = ld1791;
    call19211 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))((uint32_t)arg0))((uint32_t)(void*)ld1791, (uint32_t)(void*)call1512, (uint32_t)(void*)retaddr10);
    ESP_9_012 = (uint32_t)(uintptr_t)(&frame0.var_m1C);
L_bb_15:
    *(uint32_t *)((void*)(ESP_9_012 - 4)) = arg2;
    *(uint32_t *)((void*)((ESP_9_012 - 4) - 4)) = arg1;
    call20213 = _seh_filter_dll((uint32_t)(void*)arg1, (struct _EXCEPTION_POINTERS *)(uintptr_t)((uint32_t)(void*)arg2));
    return (uint8_t)(call20213);
}

#define sub_401808 caller
#define sub_401EDE() 0x4000
#define sub_401EDB() 0
uint32_t sub_401808() {
    uint32_t call670;
    uint32_t call754;
    uint32_t call785;
    uint32_t call806;
    uint8_t call897;
    uint32_t call1129;
    uint32_t call1181;
    uint32_t call13010;
    uint32_t call14912;
    uint32_t ESP_13_014;
    uint32_t call18417;
    uint32_t call1902;
    uint32_t sub19318;
    uint32_t call20219;
    uint32_t add21020;
    uint8_t call21321;
    uint32_t call22522;
    uint32_t call23123;
    uint32_t call23624;
    uint32_t ESP_16_025;
    uint32_t call24626;
    _Alignas(16) struct {
        uint32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint32_t var_m4;
        uint8_t gap10[80];
    } frame0;

    frame0.var_m8 = 1;
    frame0.var_mC = 0x401810;
    _set_app_type(1);
    frame0.var_mC = 0x401815;
    call670 = sub_401EDE();
    frame0.var_mC = call670;
    call754 = _set_fmode((uint32_t)(void*)call670);
    call785 = sub_401EDB();
    call806 = ((uint32_t)(uintptr_t)__p__commode());
    frame0.var_m10 = 1;
    *(uint32_t *)((void*)(uint64_t)((uint32_t)(call806))) = call785;
    call897 = sub_401C77((void*)1, 0, 0);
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
      unsigned *actual=(unsigned*)(bytes+16716);
      unsigned reference[6]={0};
      for(int t=0;t<6;++t)actual[t]=0;
      bytes[16716-4]=0xa6;bytes[16716+24]=0x71;
      bytes[16716-3]=(uint8_t)init;
      *(volatile unsigned*)(bytes+16660)=started;
      if(!init) {
        if(kind==0 && started) {
          if(_initialize_onexit_table(reference)||_initialize_onexit_table(reference+3))return 1;
        } else for(int t=0;t<6;++t)reference[t]=0xffffffff;
      }
      *commode=7;
      unsigned result;
if(kind==3){result=caller();if(ctl[4]!=1||ctl[5]!=0x4000)return 7;}else
      result=(uint8_t)entry((void*)(uintptr_t)kind,0xa7d80316,0xd8431164);
      if(result!=1 || bytes[16716-3]!=1)return 2;
      if(bytes[16716-4]!=0xa6 || bytes[16716+24]!=0x71)return 3;
      for(int t=0;t<6;++t)if(actual[t]!=reference[t])return 4;
      if(*commode!=(kind==3?0:7))return 5;
      ++checks;
    }
  }
  *commode=before;
  return checks==14?0:6;
}
