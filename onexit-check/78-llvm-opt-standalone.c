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
    void* v3;
    uint8_t ld0;
    uint32_t call4;
    uint32_t call915;
    uint32_t call1086;
    uint32_t call1417;
    uint32_t call1538;
    void* v2;
    uint32_t retaddr9;
    uint32_t ld1821;
    uint32_t call19510;
    uint32_t ESP_9_011;
    uint32_t call20512;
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

    v3 = __builtin_frame_address(1);
    frame0.var_m4 = (uint32_t)v3;
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 1; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_400000 + 16713))[image_byte13];
    if ((uint8_t)(ld0) != (uint8_t)(0)) {
        return 1;
    }
    if ((unsigned)arg0 < (unsigned)(void*)2) {
        goto L_bb_4;
    } else {
        goto L_bb_12;
    }
L_bb_4:
    call4 = sub_402792();
    if ((((unsigned)call4 != 0) ? (arg0 == (void*)0) : 0)) {
        goto L_bb_6;
    } else {
        goto L_bb_9;
    }
L_bb_6:
    frame0.var_mC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x414CU);
    frame0.var_m10 = 0x401CAB;
    call915 = _initialize_onexit_table((struct _onexit_table_t *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x414CU)));
    if (call915) {
        return 0;
    }
    frame0.var_mC = (uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4158U);
    frame0.var_m10 = 0x401CBA;
    call1086 = _initialize_onexit_table((struct _onexit_table_t *)(uintptr_t)((uint32_t)(void*)(void*)(uintptr_t)((uint32_t)(uintptr_t)(unk_400000) + 0x4158U)));
    if (!(call1086)) {
        goto L_bb_10;
    }
    return 0;
L_bb_9:
    { uint32_t image_bits14 = -1;
        for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
            ((volatile uint8_t*)(unk_400000 + 16716))[image_byte15] = ((const uint8_t*)&image_bits14)[image_byte15];
    }
    { uint32_t image_bits16 = -1;
        for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
            ((volatile uint8_t*)(unk_400000 + 16720))[image_byte17] = ((const uint8_t*)&image_bits16)[image_byte17];
    }
    { uint32_t image_bits18 = -1;
        for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
            ((volatile uint8_t*)(unk_400000 + 16724))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
    }
    { uint32_t image_bits20 = -1;
        for (unsigned image_byte21 = 0; image_byte21 < 4; ++image_byte21)
            ((volatile uint8_t*)(unk_400000 + 16728))[image_byte21] = ((const uint8_t*)&image_bits20)[image_byte21];
    }
    { uint32_t image_bits22 = -1;
        for (unsigned image_byte23 = 0; image_byte23 < 4; ++image_byte23)
            ((volatile uint8_t*)(unk_400000 + 16732))[image_byte23] = ((const uint8_t*)&image_bits22)[image_byte23];
    }
    { uint32_t image_bits24 = -1;
        for (unsigned image_byte25 = 0; image_byte25 < 4; ++image_byte25)
            ((volatile uint8_t*)(unk_400000 + 16736))[image_byte25] = ((const uint8_t*)&image_bits24)[image_byte25];
    }
L_bb_10:
    { uint8_t image_bits26 = 1;
        for (unsigned image_byte27 = 0; image_byte27 < 1; ++image_byte27)
            ((volatile uint8_t*)(unk_400000 + 16713))[image_byte27] = ((const uint8_t*)&image_bits26)[image_byte27];
    }
    return 1;
L_bb_12:
    frame0.var_m8 = (__builtin_trap(), 0 /* no recovered machine state (source address unavailable) */);
    frame0.var_mC = 5;
    frame0.var_m10 = 0x401CFD;
    call1417 = sub_401FF8(5);
    __debugbreak();
    frame0.var_m10 = (uint32_t)(uintptr_t)(&frame0.var_m4);
    frame0.var_m14 = 0x401D06;
    call1538 = sub_402792(&frame0.var_m4);
    if ((((unsigned)call1538 == 0) ? ((unsigned)frame0.var_m4 == 1) : 0)) {
        goto L_bb_14;
    } else {
        ESP_9_011 = (uint32_t)(uintptr_t)(&frame0.var_m10);
        goto L_bb_15;
    }
L_bb_14:
    v2 = __builtin_return_address(0);
    retaddr9 = (uint32_t)v2;
    frame0.var_m14 = retaddr9;
    frame0.var_m18 = 0;
    ld1821 = frame0.var_m8;
    frame0.var_m1C = ld1821;
    call19510 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t))(arg0))(ld1821, 0, retaddr9);
    ESP_9_011 = (uint32_t)(uintptr_t)(&frame0.var_m1C);
L_bb_15:
    *(uint32_t *)((void*)(ESP_9_011 + -4)) = arg2;
    *(uint32_t *)((void*)(ESP_9_011 + -8)) = arg1;
    call20512 = _seh_filter_dll(arg1, (struct _EXCEPTION_POINTERS *)(uintptr_t)(arg2));
    return (uint8_t)(call20512);
}

_Static_assert(sizeof(void*)==4,"requires x86");
int main(void) {
  int *commode=__p__commode();
  unsigned int before=*commode;
  int checks=0;
  for(unsigned init=0;init<=1;++init)for(unsigned started=0;started<=1;++started) {
    for(unsigned kind=0;kind<3;++kind) {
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

      result=(uint8_t)entry((void*)(uintptr_t)kind,0xa7d80316,0xd8431164);
      if(result!=1 || bytes[16716-3]!=1)return 2;
      if(bytes[16716-4]!=0xa6 || bytes[16716+24]!=0x71)return 3;
      for(int t=0;t<6;++t)if(actual[t]!=reference[t])return 4;
      if(*commode!=(kind==3?0:7))return 5;
      ++checks;
    }
  }
  *commode=before;
  return checks==10?0:6;
}
