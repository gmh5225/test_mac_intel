/* Extracted NeverD output on the MIT NeverSight/testbins corpus.
 * Run the caller and the empty table function. Observe external calls
 * and inject a synchronous exception at each protected call boundary. */
#ifndef LOCAL
#include <windows.h>
#include <excpt.h>
#include <stdio.h>
#else
#define AbnormalTermination() __abnormal_termination()
#define EXCEPTION_EXECUTE_HANDLER 1
__declspec(dllimport) void RaiseException(unsigned long, unsigned long, unsigned long, void *);
int printf(const char*,...);
#endif
#include <stdint.h>
_Alignas(16) static unsigned char buffer[0x20000];
#define CELL(x) (*(uint32_t*)(buffer+(x)))
static volatile uint64_t trace,key,post,arg4,arg5,arg6;
static volatile unsigned fault;
__declspec(noinline) static uint64_t sim(unsigned code,uint64_t x) {
    trace = 10*trace + code;
    if (fault && code==fault) RaiseException(0xE0001223,0,0,0);
    if (code==1) return key;
    if (code==4) arg4=x;
    if (code==5) arg5=x;
    if (code==6) { arg6=x; return post; }
    return 0x4277;
}

uint64_t helper_52(uint64_t arg0) {
    return arg0;
}
#define sub_180003B88 entry_52
#define sub_1800042A0(...) sim(1,0)
#define sub_180004588(...) sim(2,0)
#define sub_1800040B8(...) sim(3,0)
#define sub_180004938(x,...) (sim(4,(uint64_t)(x)),helper_52(x))
#define sub_180004300(x,...) sim(5,(uint64_t)(x))
#define sub_1800043A0(x,...) sim(6,(uint64_t)(x))
#define sub_1800045C8(...) sim(7,0)
#define sub_180004D78(...) sim(8,0)
#define sub_180004DA0(...) sim(9,0)
#define sub_180004830(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_180003B88(uint64_t arg0) {
    uint32_t ld0;
    uint64_t X0_1_01;
    uint64_t call1782;
    uint32_t ld973;
    uint64_t call1011794;
    uint64_t call1461838;
    uint64_t call1559;
    uint64_t v10;
    uint64_t v12;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
        ((uint8_t*)&ld0)[image_byte14] = ((volatile uint8_t*)(unk_180001000 + 24744))[image_byte14];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_01 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_01;
L_bb_3:
    { uint32_t image_bits15 = (ld0 - 1);
        for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
            ((volatile uint8_t*)(unk_180001000 + 24744))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1782 = sub_1800042A0();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1782);
        goto L_bb_5;
L_bb_5:
        __try {
            ld973 = 0;
            for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
                ((uint8_t*)&ld973)[image_byte17] = ((volatile uint8_t*)(unk_180001000 + 24784))[image_byte17];
            if (((uint8_t)(((unsigned)ld973 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1011794 = sub_180004588();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_1800040B8((uint64_t)(void*)call1011794);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_180004938(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits18 = 0;
                for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
                    ((volatile uint8_t*)(unk_180001000 + 24784))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_180004D78(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_180004300((uint64_t)(void*)(uint64_t)((uint32_t)(call1782)));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1461838 = sub_1800043A0((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v10 = sub_180004DA0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call1559 = sub_1800045C8();
    X0_1_01 = (uint64_t)((uint32_t)((uint8_t)(call1461838)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180004830(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_180004D78(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v12 = sub_180004DA0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_180003B88
#undef sub_1800042A0
#undef sub_180004588
#undef sub_1800040B8
#undef sub_180004938
#undef sub_180004300
#undef sub_1800043A0
#undef sub_1800045C8
#undef sub_180004D78
#undef sub_180004DA0
#undef sub_180004830
#undef unk_180001000

static int run_52(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x70a8)=trial<2?0:3; CELL(0x70d0)=2;
    CELL(0x70a8-4)=CELL(0x70a8+4)=CELL(0x70d0-4)=CELL(0x70d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_52((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x70a8-4)!=0x55aa5500||CELL(0x70a8+4)!=0x55aa5500||
       CELL(0x70d0-4)!=0x55aa5500||CELL(0x70d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x70a8)||CELL(0x70d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x70d0)!=(fault<5?2:0)||CELL(0x70a8)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 52 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x70d0)||CELL(0x70a8)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 52 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x70a8),CELL(0x70d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_58(uint64_t arg0) {
    return arg0;
}
#define sub_1800014B8 entry_58
#define sub_180001A48(...) sim(1,0)
#define sub_180001D30(...) sim(2,0)
#define sub_180001900(...) sim(3,0)
#define sub_180001E80(x,...) (sim(4,(uint64_t)(x)),helper_58(x))
#define sub_180001AA8(x,...) sim(5,(uint64_t)(x))
#define sub_180001B48(x,...) sim(6,(uint64_t)(x))
#define sub_180001D70(...) sim(7,0)
#define sub_180001F3C(...) sim(8,0)
#define sub_180001F64(...) sim(9,0)
#define sub_180001E10(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_1800014B8(uint64_t arg0) {
    uint32_t ld0;
    uint64_t X0_1_01;
    uint64_t call1782;
    uint32_t ld973;
    uint64_t call1011794;
    uint64_t call1461838;
    uint64_t call1559;
    uint64_t v10;
    uint64_t v12;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
        ((uint8_t*)&ld0)[image_byte14] = ((volatile uint8_t*)(unk_180001000 + 12456))[image_byte14];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_01 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_01;
L_bb_3:
    { uint32_t image_bits15 = (ld0 - 1);
        for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
            ((volatile uint8_t*)(unk_180001000 + 12456))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1782 = sub_180001A48();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1782);
        goto L_bb_5;
L_bb_5:
        __try {
            ld973 = 0;
            for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
                ((uint8_t*)&ld973)[image_byte17] = ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte17];
            if (((uint8_t)(((unsigned)ld973 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1011794 = sub_180001D30();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_180001900((uint64_t)(void*)call1011794);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_180001E80(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits18 = 0;
                for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
                    ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_180001F3C(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_180001AA8((uint64_t)(void*)(uint64_t)((uint32_t)(call1782)));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1461838 = sub_180001B48((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v10 = sub_180001F64(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call1559 = sub_180001D70();
    X0_1_01 = (uint64_t)((uint32_t)((uint8_t)(call1461838)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180001E10(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_180001F3C(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v12 = sub_180001F64(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_1800014B8
#undef sub_180001A48
#undef sub_180001D30
#undef sub_180001900
#undef sub_180001E80
#undef sub_180001AA8
#undef sub_180001B48
#undef sub_180001D70
#undef sub_180001F3C
#undef sub_180001F64
#undef sub_180001E10
#undef unk_180001000

static int run_58(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x40a8)=trial<2?0:3; CELL(0x40d0)=2;
    CELL(0x40a8-4)=CELL(0x40a8+4)=CELL(0x40d0-4)=CELL(0x40d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_58((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x40a8-4)!=0x55aa5500||CELL(0x40a8+4)!=0x55aa5500||
       CELL(0x40d0-4)!=0x55aa5500||CELL(0x40d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x40a8)||CELL(0x40d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x40d0)!=(fault<5?2:0)||CELL(0x40a8)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 58 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a8)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 58 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a8),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_64(uint64_t arg0) {
    return arg0;
}
#define sub_180003B88 entry_64
#define sub_1800042A0(...) sim(1,0)
#define sub_180004588(...) sim(2,0)
#define sub_1800040B8(...) sim(3,0)
#define sub_180004938(x,...) (sim(4,(uint64_t)(x)),helper_64(x))
#define sub_180004300(x,...) sim(5,(uint64_t)(x))
#define sub_1800043A0(x,...) sim(6,(uint64_t)(x))
#define sub_1800045C8(...) sim(7,0)
#define sub_180004D78(...) sim(8,0)
#define sub_180004DA0(...) sim(9,0)
#define sub_180004830(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_180003B88(uint64_t arg0) {
    uint32_t ld0;
    uint64_t X0_1_01;
    uint64_t call1782;
    uint32_t ld973;
    uint64_t call1011794;
    uint64_t call1461838;
    uint64_t call1559;
    uint64_t v10;
    uint64_t v12;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
        ((uint8_t*)&ld0)[image_byte14] = ((volatile uint8_t*)(unk_180001000 + 24744))[image_byte14];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_01 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_01;
L_bb_3:
    { uint32_t image_bits15 = (ld0 - 1);
        for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
            ((volatile uint8_t*)(unk_180001000 + 24744))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1782 = sub_1800042A0();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1782);
        goto L_bb_5;
L_bb_5:
        __try {
            ld973 = 0;
            for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
                ((uint8_t*)&ld973)[image_byte17] = ((volatile uint8_t*)(unk_180001000 + 24784))[image_byte17];
            if (((uint8_t)(((unsigned)ld973 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1011794 = sub_180004588();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_1800040B8((uint64_t)(void*)call1011794);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_180004938(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits18 = 0;
                for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
                    ((volatile uint8_t*)(unk_180001000 + 24784))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_180004D78(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_180004300((uint64_t)(void*)(uint64_t)((uint32_t)(call1782)));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1461838 = sub_1800043A0((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v10 = sub_180004DA0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call1559 = sub_1800045C8();
    X0_1_01 = (uint64_t)((uint32_t)((uint8_t)(call1461838)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180004830(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_180004D78(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v12 = sub_180004DA0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_180003B88
#undef sub_1800042A0
#undef sub_180004588
#undef sub_1800040B8
#undef sub_180004938
#undef sub_180004300
#undef sub_1800043A0
#undef sub_1800045C8
#undef sub_180004D78
#undef sub_180004DA0
#undef sub_180004830
#undef unk_180001000

static int run_64(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x70a8)=trial<2?0:3; CELL(0x70d0)=2;
    CELL(0x70a8-4)=CELL(0x70a8+4)=CELL(0x70d0-4)=CELL(0x70d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_64((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x70a8-4)!=0x55aa5500||CELL(0x70a8+4)!=0x55aa5500||
       CELL(0x70d0-4)!=0x55aa5500||CELL(0x70d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x70a8)||CELL(0x70d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x70d0)!=(fault<5?2:0)||CELL(0x70a8)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 64 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x70d0)||CELL(0x70a8)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 64 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x70a8),CELL(0x70d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_70(uint64_t arg0) {
    return arg0;
}
#define sub_1800014B8 entry_70
#define sub_180001A48(...) sim(1,0)
#define sub_180001D30(...) sim(2,0)
#define sub_180001900(...) sim(3,0)
#define sub_180001E80(x,...) (sim(4,(uint64_t)(x)),helper_70(x))
#define sub_180001AA8(x,...) sim(5,(uint64_t)(x))
#define sub_180001B48(x,...) sim(6,(uint64_t)(x))
#define sub_180001D70(...) sim(7,0)
#define sub_180001F3C(...) sim(8,0)
#define sub_180001F64(...) sim(9,0)
#define sub_180001E10(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_1800014B8(uint64_t arg0) {
    uint32_t ld0;
    uint64_t X0_1_01;
    uint64_t call1782;
    uint32_t ld973;
    uint64_t call1011794;
    uint64_t call1461838;
    uint64_t call1559;
    uint64_t v10;
    uint64_t v12;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
        ((uint8_t*)&ld0)[image_byte14] = ((volatile uint8_t*)(unk_180001000 + 12456))[image_byte14];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_01 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_01;
L_bb_3:
    { uint32_t image_bits15 = (ld0 - 1);
        for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
            ((volatile uint8_t*)(unk_180001000 + 12456))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1782 = sub_180001A48();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1782);
        goto L_bb_5;
L_bb_5:
        __try {
            ld973 = 0;
            for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
                ((uint8_t*)&ld973)[image_byte17] = ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte17];
            if (((uint8_t)(((unsigned)ld973 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1011794 = sub_180001D30();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_180001900((uint64_t)(void*)call1011794);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_180001E80(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits18 = 0;
                for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
                    ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_180001F3C(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_180001AA8((uint64_t)(void*)(uint64_t)((uint32_t)(call1782)));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1461838 = sub_180001B48((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v10 = sub_180001F64(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call1559 = sub_180001D70();
    X0_1_01 = (uint64_t)((uint32_t)((uint8_t)(call1461838)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180001E10(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_180001F3C(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v12 = sub_180001F64(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_1800014B8
#undef sub_180001A48
#undef sub_180001D30
#undef sub_180001900
#undef sub_180001E80
#undef sub_180001AA8
#undef sub_180001B48
#undef sub_180001D70
#undef sub_180001F3C
#undef sub_180001F64
#undef sub_180001E10
#undef unk_180001000

static int run_70(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x40a8)=trial<2?0:3; CELL(0x40d0)=2;
    CELL(0x40a8-4)=CELL(0x40a8+4)=CELL(0x40d0-4)=CELL(0x40d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_70((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x40a8-4)!=0x55aa5500||CELL(0x40a8+4)!=0x55aa5500||
       CELL(0x40d0-4)!=0x55aa5500||CELL(0x40d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x40a8)||CELL(0x40d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x40d0)!=(fault<5?2:0)||CELL(0x40a8)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 70 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a8)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 70 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a8),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_100(uint64_t arg0) {
    return arg0;
}
#define sub_180003A90 entry_100
#define sub_1800040A0(...) sim(1,0)
#define sub_180004260(...) sim(2,0)
#define sub_180003F58(...) sim(3,0)
#define sub_1800047D8(x,...) (sim(4,(uint64_t)(x)),helper_100(x))
#define sub_1800044A0(x,...) sim(5,(uint64_t)(x))
#define sub_1800044E8(x,...) sim(6,(uint64_t)(x))
#define sub_1800042A0(...) sim(7,0)
#define sub_180004EB0(...) sim(8,0)
#define sub_180004ED8(...) sim(9,0)
#define sub_1800045D8(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_180003A90(uint64_t arg0) {
    uint32_t ld0;
    uint64_t X0_1_01;
    uint64_t call1782;
    uint32_t ld973;
    uint64_t call1011794;
    uint64_t call1461838;
    uint64_t call1559;
    uint64_t v10;
    uint64_t v12;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
        ((uint8_t*)&ld0)[image_byte14] = ((volatile uint8_t*)(unk_180001000 + 24736))[image_byte14];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_01 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_01;
L_bb_3:
    { uint32_t image_bits15 = (ld0 - 1);
        for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
            ((volatile uint8_t*)(unk_180001000 + 24736))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1782 = sub_1800040A0();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1782);
        goto L_bb_5;
L_bb_5:
        __try {
            ld973 = 0;
            for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
                ((uint8_t*)&ld973)[image_byte17] = ((volatile uint8_t*)(unk_180001000 + 24784))[image_byte17];
            if (((uint8_t)(((unsigned)ld973 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1011794 = sub_180004260();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_180003F58((uint64_t)(void*)call1011794);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_1800047D8(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits18 = 0;
                for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
                    ((volatile uint8_t*)(unk_180001000 + 24784))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_180004EB0(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_1800044A0((uint64_t)(void*)(uint64_t)((uint32_t)(call1782)));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1461838 = sub_1800044E8((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v10 = sub_180004ED8(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call1559 = sub_1800042A0();
    X0_1_01 = (uint64_t)((uint32_t)((uint8_t)(call1461838)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_1800045D8(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_180004EB0(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v12 = sub_180004ED8(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_180003A90
#undef sub_1800040A0
#undef sub_180004260
#undef sub_180003F58
#undef sub_1800047D8
#undef sub_1800044A0
#undef sub_1800044E8
#undef sub_1800042A0
#undef sub_180004EB0
#undef sub_180004ED8
#undef sub_1800045D8
#undef unk_180001000

static int run_100(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x70a0)=trial<2?0:3; CELL(0x70d0)=2;
    CELL(0x70a0-4)=CELL(0x70a0+4)=CELL(0x70d0-4)=CELL(0x70d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_100((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x70a0-4)!=0x55aa5500||CELL(0x70a0+4)!=0x55aa5500||
       CELL(0x70d0-4)!=0x55aa5500||CELL(0x70d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x70a0)||CELL(0x70d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x70d0)!=(fault<5?2:0)||CELL(0x70a0)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 100 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x70d0)||CELL(0x70a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 100 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x70a0),CELL(0x70d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_106(uint64_t arg0) {
    return arg0;
}
#define sub_1800014E8 entry_106
#define sub_180001938(...) sim(1,0)
#define sub_180001AF8(...) sim(2,0)
#define sub_1800018C8(...) sim(3,0)
#define sub_180001E48(x,...) (sim(4,(uint64_t)(x)),helper_106(x))
#define sub_180001D38(x,...) sim(5,(uint64_t)(x))
#define sub_180001D80(x,...) sim(6,(uint64_t)(x))
#define sub_180001B38(...) sim(7,0)
#define sub_1800020B8(...) sim(8,0)
#define sub_1800020E0(...) sim(9,0)
#define sub_180001DD8(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_1800014E8(uint64_t arg0) {
    uint32_t ld0;
    uint64_t X0_1_01;
    uint64_t call1782;
    uint32_t ld973;
    uint64_t call1011794;
    uint64_t call1461838;
    uint64_t call1559;
    uint64_t v10;
    uint64_t v12;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
        ((uint8_t*)&ld0)[image_byte14] = ((volatile uint8_t*)(unk_180001000 + 12448))[image_byte14];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_01 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_01;
L_bb_3:
    { uint32_t image_bits15 = (ld0 - 1);
        for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
            ((volatile uint8_t*)(unk_180001000 + 12448))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1782 = sub_180001938();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1782);
        goto L_bb_5;
L_bb_5:
        __try {
            ld973 = 0;
            for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
                ((uint8_t*)&ld973)[image_byte17] = ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte17];
            if (((uint8_t)(((unsigned)ld973 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1011794 = sub_180001AF8();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_1800018C8((uint64_t)(void*)call1011794);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_180001E48(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits18 = 0;
                for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
                    ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_1800020B8(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_180001D38((uint64_t)(void*)(uint64_t)((uint32_t)(call1782)));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1461838 = sub_180001D80((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v10 = sub_1800020E0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call1559 = sub_180001B38();
    X0_1_01 = (uint64_t)((uint32_t)((uint8_t)(call1461838)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180001DD8(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_1800020B8(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v12 = sub_1800020E0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_1800014E8
#undef sub_180001938
#undef sub_180001AF8
#undef sub_1800018C8
#undef sub_180001E48
#undef sub_180001D38
#undef sub_180001D80
#undef sub_180001B38
#undef sub_1800020B8
#undef sub_1800020E0
#undef sub_180001DD8
#undef unk_180001000

static int run_106(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x40a0)=trial<2?0:3; CELL(0x40d0)=2;
    CELL(0x40a0-4)=CELL(0x40a0+4)=CELL(0x40d0-4)=CELL(0x40d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_106((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x40a0-4)!=0x55aa5500||CELL(0x40a0+4)!=0x55aa5500||
       CELL(0x40d0-4)!=0x55aa5500||CELL(0x40d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x40a0)||CELL(0x40d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x40d0)!=(fault<5?2:0)||CELL(0x40a0)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 106 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 106 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a0),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_112(uint64_t arg0) {
    return arg0;
}
#define sub_180003A90 entry_112
#define sub_1800040A0(...) sim(1,0)
#define sub_180004260(...) sim(2,0)
#define sub_180003F58(...) sim(3,0)
#define sub_1800047D8(x,...) (sim(4,(uint64_t)(x)),helper_112(x))
#define sub_1800044A0(x,...) sim(5,(uint64_t)(x))
#define sub_1800044E8(x,...) sim(6,(uint64_t)(x))
#define sub_1800042A0(...) sim(7,0)
#define sub_180004EB0(...) sim(8,0)
#define sub_180004ED8(...) sim(9,0)
#define sub_1800045D8(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_180003A90(uint64_t arg0) {
    uint32_t ld0;
    uint64_t X0_1_01;
    uint64_t call1782;
    uint32_t ld973;
    uint64_t call1011794;
    uint64_t call1461838;
    uint64_t call1559;
    uint64_t v10;
    uint64_t v12;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
        ((uint8_t*)&ld0)[image_byte14] = ((volatile uint8_t*)(unk_180001000 + 24736))[image_byte14];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_01 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_01;
L_bb_3:
    { uint32_t image_bits15 = (ld0 - 1);
        for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
            ((volatile uint8_t*)(unk_180001000 + 24736))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1782 = sub_1800040A0();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1782);
        goto L_bb_5;
L_bb_5:
        __try {
            ld973 = 0;
            for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
                ((uint8_t*)&ld973)[image_byte17] = ((volatile uint8_t*)(unk_180001000 + 24784))[image_byte17];
            if (((uint8_t)(((unsigned)ld973 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1011794 = sub_180004260();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_180003F58((uint64_t)(void*)call1011794);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_1800047D8(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits18 = 0;
                for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
                    ((volatile uint8_t*)(unk_180001000 + 24784))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_180004EB0(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_1800044A0((uint64_t)(void*)(uint64_t)((uint32_t)(call1782)));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1461838 = sub_1800044E8((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v10 = sub_180004ED8(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call1559 = sub_1800042A0();
    X0_1_01 = (uint64_t)((uint32_t)((uint8_t)(call1461838)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_1800045D8(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_180004EB0(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v12 = sub_180004ED8(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_180003A90
#undef sub_1800040A0
#undef sub_180004260
#undef sub_180003F58
#undef sub_1800047D8
#undef sub_1800044A0
#undef sub_1800044E8
#undef sub_1800042A0
#undef sub_180004EB0
#undef sub_180004ED8
#undef sub_1800045D8
#undef unk_180001000

static int run_112(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x70a0)=trial<2?0:3; CELL(0x70d0)=2;
    CELL(0x70a0-4)=CELL(0x70a0+4)=CELL(0x70d0-4)=CELL(0x70d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_112((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x70a0-4)!=0x55aa5500||CELL(0x70a0+4)!=0x55aa5500||
       CELL(0x70d0-4)!=0x55aa5500||CELL(0x70d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x70a0)||CELL(0x70d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x70d0)!=(fault<5?2:0)||CELL(0x70a0)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 112 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x70d0)||CELL(0x70a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 112 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x70a0),CELL(0x70d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_118(uint64_t arg0) {
    return arg0;
}
#define sub_1800014E8 entry_118
#define sub_180001938(...) sim(1,0)
#define sub_180001AF8(...) sim(2,0)
#define sub_1800018C8(...) sim(3,0)
#define sub_180001E48(x,...) (sim(4,(uint64_t)(x)),helper_118(x))
#define sub_180001D38(x,...) sim(5,(uint64_t)(x))
#define sub_180001D80(x,...) sim(6,(uint64_t)(x))
#define sub_180001B38(...) sim(7,0)
#define sub_1800020B8(...) sim(8,0)
#define sub_1800020E0(...) sim(9,0)
#define sub_180001DD8(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_1800014E8(uint64_t arg0) {
    uint32_t ld0;
    uint64_t X0_1_01;
    uint64_t call1782;
    uint32_t ld973;
    uint64_t call1011794;
    uint64_t call1461838;
    uint64_t call1559;
    uint64_t v10;
    uint64_t v12;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte14 = 0; image_byte14 < 4; ++image_byte14)
        ((uint8_t*)&ld0)[image_byte14] = ((volatile uint8_t*)(unk_180001000 + 12448))[image_byte14];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_01 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_01;
L_bb_3:
    { uint32_t image_bits15 = (ld0 - 1);
        for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
            ((volatile uint8_t*)(unk_180001000 + 12448))[image_byte16] = ((const uint8_t*)&image_bits15)[image_byte16];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1782 = sub_180001938();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1782);
        goto L_bb_5;
L_bb_5:
        __try {
            ld973 = 0;
            for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
                ((uint8_t*)&ld973)[image_byte17] = ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte17];
            if (((uint8_t)(((unsigned)ld973 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1011794 = sub_180001AF8();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_1800018C8((uint64_t)(void*)call1011794);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_180001E48(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits18 = 0;
                for (unsigned image_byte19 = 0; image_byte19 < 4; ++image_byte19)
                    ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte19] = ((const uint8_t*)&image_bits18)[image_byte19];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_1800020B8(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_180001D38((uint64_t)(void*)(uint64_t)((uint32_t)(call1782)));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1461838 = sub_180001D80((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v10 = sub_1800020E0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call1559 = sub_180001B38();
    X0_1_01 = (uint64_t)((uint32_t)((uint8_t)(call1461838)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180001DD8(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_1800020B8(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v12 = sub_1800020E0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_1800014E8
#undef sub_180001938
#undef sub_180001AF8
#undef sub_1800018C8
#undef sub_180001E48
#undef sub_180001D38
#undef sub_180001D80
#undef sub_180001B38
#undef sub_1800020B8
#undef sub_1800020E0
#undef sub_180001DD8
#undef unk_180001000

static int run_118(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x40a0)=trial<2?0:3; CELL(0x40d0)=2;
    CELL(0x40a0-4)=CELL(0x40a0+4)=CELL(0x40d0-4)=CELL(0x40d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_118((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x40a0-4)!=0x55aa5500||CELL(0x40a0+4)!=0x55aa5500||
       CELL(0x40d0-4)!=0x55aa5500||CELL(0x40d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x40a0)||CELL(0x40d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x40d0)!=(fault<5?2:0)||CELL(0x40a0)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 118 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 118 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a0),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_124(uint64_t arg0) {
    return arg0;
}
#define sub_1800014C8 entry_124
#define sub_180001A70(...) sim(1,0)
#define sub_180001C28(...) sim(2,0)
#define sub_180001938(...) sim(3,0)
#define sub_180002168(x,...) (sim(4,(uint64_t)(x)),helper_124(x))
#define sub_180001E50(x,...) sim(5,(uint64_t)(x))
#define sub_180001E88(x,...) sim(6,(uint64_t)(x))
#define sub_180001C60(...) sim(7,0)
#define sub_18000274C(...) sim(8,0)
#define sub_18000276C(...) sim(9,0)
#define sub_180001F68(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_1800014C8(uint64_t arg0) {
    void* v0;
    uint32_t ld1;
    uint64_t X0_1_02;
    uint64_t call1793;
    uint32_t ld994;
    uint64_t call1031805;
    uint64_t call1451849;
    uint64_t call15810;
    uint64_t v11;
    uint64_t v13;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = 0;
    for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
        ((uint8_t*)&ld1)[image_byte15] = ((volatile uint8_t*)(unk_180001000 + 12336))[image_byte15];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld1))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_02 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_02;
L_bb_3:
    { uint32_t image_bits16 = (ld1 - 1);
        for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
            ((volatile uint8_t*)(unk_180001000 + 12336))[image_byte17] = ((const uint8_t*)&image_bits16)[image_byte17];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1793 = sub_180001A70();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1793);
        goto L_bb_5;
L_bb_5:
        __try {
            ld994 = 0;
            for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                ((uint8_t*)&ld994)[image_byte18] = ((volatile uint8_t*)(unk_180001000 + 12384))[image_byte18];
            if (((uint8_t)(((unsigned)ld994 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1031805 = sub_180001C28();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_180001938((uint64_t)(void*)call1031805);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_180002168(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits19 = 0;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_180001000 + 12384))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_18000274C(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_180001E50((uint64_t)(void*)(uint64_t)((uint32_t)((uint8_t)((uint32_t)(call1793)))));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1451849 = sub_180001E88((uint64_t)(void*)(uint64_t)((uint32_t)((uint8_t)(arg0))), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v11 = sub_18000276C(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call15810 = sub_180001C60();
    X0_1_02 = (uint64_t)((uint32_t)((((uint8_t)((((uint32_t)((uint8_t)((uint32_t)(call1451849)))) != 0)) != (uint8_t)(0)) ? 1 : 0)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180001F68(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_18000274C(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v13 = sub_18000276C(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_1800014C8
#undef sub_180001A70
#undef sub_180001C28
#undef sub_180001938
#undef sub_180002168
#undef sub_180001E50
#undef sub_180001E88
#undef sub_180001C60
#undef sub_18000274C
#undef sub_18000276C
#undef sub_180001F68
#undef unk_180001000

static int run_124(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x4030)=trial<2?0:3; CELL(0x4060)=2;
    CELL(0x4030-4)=CELL(0x4030+4)=CELL(0x4060-4)=CELL(0x4060+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_124((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x4030-4)!=0x55aa5500||CELL(0x4030+4)!=0x55aa5500||
       CELL(0x4060-4)!=0x55aa5500||CELL(0x4060+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x4030)||CELL(0x4060)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x4060)!=(fault<5?2:0)||CELL(0x4030)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 124 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x4060)||CELL(0x4030)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 124 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x4030),CELL(0x4060));return 4;
    }
  }
  return 0;
}
uint64_t helper_130(uint64_t arg0) {
    return arg0;
}
#define sub_1800013B8 entry_130
#define sub_1800017E0(...) sim(1,0)
#define sub_180001998(...) sim(2,0)
#define sub_180001778(...) sim(3,0)
#define sub_180001CC0(x,...) (sim(4,(uint64_t)(x)),helper_130(x))
#define sub_180001BC0(x,...) sim(5,(uint64_t)(x))
#define sub_180001BF8(x,...) sim(6,(uint64_t)(x))
#define sub_1800019D0(...) sim(7,0)
#define sub_180001F1C(...) sim(8,0)
#define sub_180001F3C(...) sim(9,0)
#define sub_180001C50(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_1800013B8(uint64_t arg0) {
    void* v0;
    uint32_t ld1;
    uint64_t X0_1_02;
    uint64_t call1793;
    uint32_t ld994;
    uint64_t call1031805;
    uint64_t call1451849;
    uint64_t call15810;
    uint64_t v11;
    uint64_t v13;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = 0;
    for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
        ((uint8_t*)&ld1)[image_byte15] = ((volatile uint8_t*)(unk_180001000 + 8240))[image_byte15];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld1))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_02 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_02;
L_bb_3:
    { uint32_t image_bits16 = (ld1 - 1);
        for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
            ((volatile uint8_t*)(unk_180001000 + 8240))[image_byte17] = ((const uint8_t*)&image_bits16)[image_byte17];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1793 = sub_1800017E0();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1793);
        goto L_bb_5;
L_bb_5:
        __try {
            ld994 = 0;
            for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                ((uint8_t*)&ld994)[image_byte18] = ((volatile uint8_t*)(unk_180001000 + 8288))[image_byte18];
            if (((uint8_t)(((unsigned)ld994 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1031805 = sub_180001998();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_180001778((uint64_t)(void*)call1031805);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_180001CC0(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits19 = 0;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_180001000 + 8288))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_180001F1C(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_180001BC0((uint64_t)(void*)(uint64_t)((uint32_t)((uint8_t)((uint32_t)(call1793)))));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1451849 = sub_180001BF8((uint64_t)(void*)(uint64_t)((uint32_t)((uint8_t)(arg0))), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v11 = sub_180001F3C(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call15810 = sub_1800019D0();
    X0_1_02 = (uint64_t)((uint32_t)((((uint8_t)((((uint32_t)((uint8_t)((uint32_t)(call1451849)))) != 0)) != (uint8_t)(0)) ? 1 : 0)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180001C50(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_180001F1C(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v13 = sub_180001F3C(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_1800013B8
#undef sub_1800017E0
#undef sub_180001998
#undef sub_180001778
#undef sub_180001CC0
#undef sub_180001BC0
#undef sub_180001BF8
#undef sub_1800019D0
#undef sub_180001F1C
#undef sub_180001F3C
#undef sub_180001C50
#undef unk_180001000

static int run_130(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x3030)=trial<2?0:3; CELL(0x3060)=2;
    CELL(0x3030-4)=CELL(0x3030+4)=CELL(0x3060-4)=CELL(0x3060+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_130((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x3030-4)!=0x55aa5500||CELL(0x3030+4)!=0x55aa5500||
       CELL(0x3060-4)!=0x55aa5500||CELL(0x3060+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x3030)||CELL(0x3060)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x3060)!=(fault<5?2:0)||CELL(0x3030)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 130 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x3060)||CELL(0x3030)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 130 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x3030),CELL(0x3060));return 4;
    }
  }
  return 0;
}
uint64_t helper_136(uint64_t arg0) {
    return arg0;
}
#define sub_1800014C8 entry_136
#define sub_180001A70(...) sim(1,0)
#define sub_180001C28(...) sim(2,0)
#define sub_180001938(...) sim(3,0)
#define sub_180002168(x,...) (sim(4,(uint64_t)(x)),helper_136(x))
#define sub_180001E50(x,...) sim(5,(uint64_t)(x))
#define sub_180001E88(x,...) sim(6,(uint64_t)(x))
#define sub_180001C60(...) sim(7,0)
#define sub_18000274C(...) sim(8,0)
#define sub_18000276C(...) sim(9,0)
#define sub_180001F68(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_1800014C8(uint64_t arg0) {
    void* v0;
    uint32_t ld1;
    uint64_t X0_1_02;
    uint64_t call1793;
    uint32_t ld994;
    uint64_t call1031805;
    uint64_t call1451849;
    uint64_t call15810;
    uint64_t v11;
    uint64_t v13;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = 0;
    for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
        ((uint8_t*)&ld1)[image_byte15] = ((volatile uint8_t*)(unk_180001000 + 12336))[image_byte15];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld1))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_02 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_02;
L_bb_3:
    { uint32_t image_bits16 = (ld1 - 1);
        for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
            ((volatile uint8_t*)(unk_180001000 + 12336))[image_byte17] = ((const uint8_t*)&image_bits16)[image_byte17];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1793 = sub_180001A70();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1793);
        goto L_bb_5;
L_bb_5:
        __try {
            ld994 = 0;
            for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                ((uint8_t*)&ld994)[image_byte18] = ((volatile uint8_t*)(unk_180001000 + 12384))[image_byte18];
            if (((uint8_t)(((unsigned)ld994 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1031805 = sub_180001C28();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_180001938((uint64_t)(void*)call1031805);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_180002168(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits19 = 0;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_180001000 + 12384))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_18000274C(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_180001E50((uint64_t)(void*)(uint64_t)((uint32_t)((uint8_t)((uint32_t)(call1793)))));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1451849 = sub_180001E88((uint64_t)(void*)(uint64_t)((uint32_t)((uint8_t)(arg0))), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v11 = sub_18000276C(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call15810 = sub_180001C60();
    X0_1_02 = (uint64_t)((uint32_t)((((uint8_t)((((uint32_t)((uint8_t)((uint32_t)(call1451849)))) != 0)) != (uint8_t)(0)) ? 1 : 0)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180001F68(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_18000274C(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v13 = sub_18000276C(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_1800014C8
#undef sub_180001A70
#undef sub_180001C28
#undef sub_180001938
#undef sub_180002168
#undef sub_180001E50
#undef sub_180001E88
#undef sub_180001C60
#undef sub_18000274C
#undef sub_18000276C
#undef sub_180001F68
#undef unk_180001000

static int run_136(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x4030)=trial<2?0:3; CELL(0x4060)=2;
    CELL(0x4030-4)=CELL(0x4030+4)=CELL(0x4060-4)=CELL(0x4060+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_136((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x4030-4)!=0x55aa5500||CELL(0x4030+4)!=0x55aa5500||
       CELL(0x4060-4)!=0x55aa5500||CELL(0x4060+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x4030)||CELL(0x4060)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x4060)!=(fault<5?2:0)||CELL(0x4030)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 136 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x4060)||CELL(0x4030)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 136 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x4030),CELL(0x4060));return 4;
    }
  }
  return 0;
}
uint64_t helper_142(uint64_t arg0) {
    return arg0;
}
#define sub_1800013B8 entry_142
#define sub_1800017E0(...) sim(1,0)
#define sub_180001998(...) sim(2,0)
#define sub_180001778(...) sim(3,0)
#define sub_180001CC0(x,...) (sim(4,(uint64_t)(x)),helper_142(x))
#define sub_180001BC0(x,...) sim(5,(uint64_t)(x))
#define sub_180001BF8(x,...) sim(6,(uint64_t)(x))
#define sub_1800019D0(...) sim(7,0)
#define sub_180001F1C(...) sim(8,0)
#define sub_180001F3C(...) sim(9,0)
#define sub_180001C50(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_1800013B8(uint64_t arg0) {
    void* v0;
    uint32_t ld1;
    uint64_t X0_1_02;
    uint64_t call1793;
    uint32_t ld994;
    uint64_t call1031805;
    uint64_t call1451849;
    uint64_t call15810;
    uint64_t v11;
    uint64_t v13;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[127];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    v0 = __builtin_return_address(0);
    *(uint64_t *)((char*)&frame0 + 8) = (uint64_t)v0;
    ld1 = 0;
    for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
        ((uint8_t*)&ld1)[image_byte15] = ((volatile uint8_t*)(unk_180001000 + 8240))[image_byte15];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld1))) != (uint8_t)(0))) {
        goto L_bb_3;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    X0_1_02 = 0;
    goto L_bb_2;
L_bb_2:
    return X0_1_02;
L_bb_3:
    { uint32_t image_bits16 = (ld1 - 1);
        for (unsigned image_byte17 = 0; image_byte17 < 4; ++image_byte17)
            ((volatile uint8_t*)(unk_180001000 + 8240))[image_byte17] = ((const uint8_t*)&image_bits16)[image_byte17];
    }
    goto L_bb_4;
L_bb_4:
    neverd_seh_normal = 0;
    __try {
        call1793 = sub_1800017E0();
        goto L_bb_4_seh_cont;
L_bb_4_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1793);
        goto L_bb_5;
L_bb_5:
        __try {
            ld994 = 0;
            for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                ((uint8_t*)&ld994)[image_byte18] = ((volatile uint8_t*)(unk_180001000 + 8288))[image_byte18];
            if (((uint8_t)(((unsigned)ld994 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_9;
            } else {
                goto L_bb_6;
            }
L_bb_6:
            call1031805 = sub_180001998();
            goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
            sub_180001778((uint64_t)(void*)call1031805);
            goto L_bb_6_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont:
            sub_180001CC0(0);
            goto L_bb_6_seh_cont_seh_cont_seh_cont;
L_bb_6_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits19 = 0;
                for (unsigned image_byte20 = 0; image_byte20 < 4; ++image_byte20)
                    ((volatile uint8_t*)(unk_180001000 + 8288))[image_byte20] = ((const uint8_t*)&image_bits19)[image_byte20];
            }
            neverd_seh_normal = 1;
            goto L_bb_7;
        } __finally {
            if (!neverd_seh_normal) {
                sub_180001F1C(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_7:
        neverd_seh_normal = 0;
        sub_180001BC0((uint64_t)(void*)(uint64_t)((uint32_t)((uint8_t)((uint32_t)(call1793)))));
        goto L_bb_7_seh_cont;
L_bb_7_seh_cont:
        call1451849 = sub_180001BF8((uint64_t)(void*)(uint64_t)((uint32_t)((uint8_t)(arg0))), 0);
        neverd_seh_normal = 1;
        goto L_bb_8;
    } __finally {
        if (!neverd_seh_normal) {
            v11 = sub_180001F3C(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_8:
    call15810 = sub_1800019D0();
    X0_1_02 = (uint64_t)((uint32_t)((((uint8_t)((((uint32_t)((uint8_t)((uint32_t)(call1451849)))) != 0)) != (uint8_t)(0)) ? 1 : 0)));
    goto L_bb_2;
L_bb_9:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180001C50(7);
            __builtin_unreachable();
L_bb_9_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_180001F1C(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v13 = sub_180001F3C(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_1800013B8
#undef sub_1800017E0
#undef sub_180001998
#undef sub_180001778
#undef sub_180001CC0
#undef sub_180001BC0
#undef sub_180001BF8
#undef sub_1800019D0
#undef sub_180001F1C
#undef sub_180001F3C
#undef sub_180001C50
#undef unk_180001000

static int run_142(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x3030)=trial<2?0:3; CELL(0x3060)=2;
    CELL(0x3030-4)=CELL(0x3030+4)=CELL(0x3060-4)=CELL(0x3060+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_142((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x3030-4)!=0x55aa5500||CELL(0x3030+4)!=0x55aa5500||
       CELL(0x3060-4)!=0x55aa5500||CELL(0x3060+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x3030)||CELL(0x3060)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x3060)!=(fault<5?2:0)||CELL(0x3030)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 142 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x3060)||CELL(0x3030)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 142 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x3030),CELL(0x3060));return 4;
    }
  }
  return 0;
}
uint64_t helper_220(uint64_t arg0) {
    return arg0;
}
#define sub_180003AD8 entry_220
#define sub_180004198(...) sim(1,0)
#define sub_180004400(...) sim(2,0)
#define sub_180004058(...) sim(3,0)
#define sub_1800049C0(x,...) (sim(4,(uint64_t)(x)),helper_220(x))
#define sub_180004650(x,...) sim(5,(uint64_t)(x))
#define sub_180004698(x,...) sim(6,(uint64_t)(x))
#define sub_180004448(...) sim(7,0)
#define sub_180005188(...) sim(8,0)
#define sub_1800051B0(...) sim(9,0)
#define sub_1800047B8(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_180003AD8(uint64_t arg0) {
    uint32_t ld0;
    uint64_t call1531;
    uint32_t ld802;
    uint64_t call841543;
    uint64_t call1291587;
    uint64_t call1368;
    uint64_t v9;
    uint64_t v11;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[191];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_180001000 + 28832))[image_byte13];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_2;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    return 0;
L_bb_2:
    { uint32_t image_bits14 = (ld0 - 1);
        for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
            ((volatile uint8_t*)(unk_180001000 + 28832))[image_byte15] = ((const uint8_t*)&image_bits14)[image_byte15];
    }
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        call1531 = sub_180004198();
        goto L_bb_3_seh_cont;
L_bb_3_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1531);
        goto L_bb_4;
L_bb_4:
        __try {
            ld802 = 0;
            for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
                ((uint8_t*)&ld802)[image_byte16] = ((volatile uint8_t*)(unk_180001000 + 28880))[image_byte16];
            if (((uint8_t)(((unsigned)ld802 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_8;
            } else {
                goto L_bb_5;
            }
L_bb_5:
            call841543 = sub_180004400();
            goto L_bb_5_seh_cont;
L_bb_5_seh_cont:
            sub_180004058((uint64_t)(void*)call841543);
            goto L_bb_5_seh_cont_seh_cont;
L_bb_5_seh_cont_seh_cont:
            sub_1800049C0(0);
            goto L_bb_5_seh_cont_seh_cont_seh_cont;
L_bb_5_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits17 = 0;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_180001000 + 28880))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
            neverd_seh_normal = 1;
            goto L_bb_6;
        } __finally {
            if (!neverd_seh_normal) {
                sub_180005188(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_6:
        neverd_seh_normal = 0;
        sub_180004650((uint64_t)(void*)(uint64_t)((uint32_t)(call1531)));
        goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
        call1291587 = sub_180004698((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_7;
    } __finally {
        if (!neverd_seh_normal) {
            v9 = sub_1800051B0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_7:
    call1368 = sub_180004448();
    return (uint64_t)((uint32_t)((uint8_t)(call1291587)));
L_bb_8:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_1800047B8(7);
            __builtin_unreachable();
L_bb_8_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_180005188(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v11 = sub_1800051B0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_180003AD8
#undef sub_180004198
#undef sub_180004400
#undef sub_180004058
#undef sub_1800049C0
#undef sub_180004650
#undef sub_180004698
#undef sub_180004448
#undef sub_180005188
#undef sub_1800051B0
#undef sub_1800047B8
#undef unk_180001000

static int run_220(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x80a0)=trial<2?0:3; CELL(0x80d0)=2;
    CELL(0x80a0-4)=CELL(0x80a0+4)=CELL(0x80d0-4)=CELL(0x80d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_220((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x80a0-4)!=0x55aa5500||CELL(0x80a0+4)!=0x55aa5500||
       CELL(0x80d0-4)!=0x55aa5500||CELL(0x80d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x80a0)||CELL(0x80d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x80d0)!=(fault<5?2:0)||CELL(0x80a0)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 220 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x80d0)||CELL(0x80a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 220 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x80a0),CELL(0x80d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_226(uint64_t arg0) {
    return arg0;
}
#define sub_180001540 entry_226
#define sub_1800019B8(...) sim(1,0)
#define sub_180001C20(...) sim(2,0)
#define sub_180001948(...) sim(3,0)
#define sub_180001EC8(x,...) (sim(4,(uint64_t)(x)),helper_226(x))
#define sub_180001DB8(x,...) sim(5,(uint64_t)(x))
#define sub_180001E00(x,...) sim(6,(uint64_t)(x))
#define sub_180001C68(...) sim(7,0)
#define sub_18000220C(...) sim(8,0)
#define sub_180002234(...) sim(9,0)
#define sub_180001E58(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_180001540(uint64_t arg0) {
    uint32_t ld0;
    uint64_t call1531;
    uint32_t ld802;
    uint64_t call841543;
    uint64_t call1291587;
    uint64_t call1368;
    uint64_t v9;
    uint64_t v11;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[191];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_180001000 + 12448))[image_byte13];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_2;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    return 0;
L_bb_2:
    { uint32_t image_bits14 = (ld0 - 1);
        for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
            ((volatile uint8_t*)(unk_180001000 + 12448))[image_byte15] = ((const uint8_t*)&image_bits14)[image_byte15];
    }
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        call1531 = sub_1800019B8();
        goto L_bb_3_seh_cont;
L_bb_3_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1531);
        goto L_bb_4;
L_bb_4:
        __try {
            ld802 = 0;
            for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
                ((uint8_t*)&ld802)[image_byte16] = ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte16];
            if (((uint8_t)(((unsigned)ld802 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_8;
            } else {
                goto L_bb_5;
            }
L_bb_5:
            call841543 = sub_180001C20();
            goto L_bb_5_seh_cont;
L_bb_5_seh_cont:
            sub_180001948((uint64_t)(void*)call841543);
            goto L_bb_5_seh_cont_seh_cont;
L_bb_5_seh_cont_seh_cont:
            sub_180001EC8(0);
            goto L_bb_5_seh_cont_seh_cont_seh_cont;
L_bb_5_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits17 = 0;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
            neverd_seh_normal = 1;
            goto L_bb_6;
        } __finally {
            if (!neverd_seh_normal) {
                sub_18000220C(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_6:
        neverd_seh_normal = 0;
        sub_180001DB8((uint64_t)(void*)(uint64_t)((uint32_t)(call1531)));
        goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
        call1291587 = sub_180001E00((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_7;
    } __finally {
        if (!neverd_seh_normal) {
            v9 = sub_180002234(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_7:
    call1368 = sub_180001C68();
    return (uint64_t)((uint32_t)((uint8_t)(call1291587)));
L_bb_8:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180001E58(7);
            __builtin_unreachable();
L_bb_8_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_18000220C(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v11 = sub_180002234(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_180001540
#undef sub_1800019B8
#undef sub_180001C20
#undef sub_180001948
#undef sub_180001EC8
#undef sub_180001DB8
#undef sub_180001E00
#undef sub_180001C68
#undef sub_18000220C
#undef sub_180002234
#undef sub_180001E58
#undef unk_180001000

static int run_226(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x40a0)=trial<2?0:3; CELL(0x40d0)=2;
    CELL(0x40a0-4)=CELL(0x40a0+4)=CELL(0x40d0-4)=CELL(0x40d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_226((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x40a0-4)!=0x55aa5500||CELL(0x40a0+4)!=0x55aa5500||
       CELL(0x40d0-4)!=0x55aa5500||CELL(0x40d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x40a0)||CELL(0x40d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x40d0)!=(fault<5?2:0)||CELL(0x40a0)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 226 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 226 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a0),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_232(uint64_t arg0) {
    return arg0;
}
#define sub_180003AD8 entry_232
#define sub_180004198(...) sim(1,0)
#define sub_180004400(...) sim(2,0)
#define sub_180004058(...) sim(3,0)
#define sub_1800049C0(x,...) (sim(4,(uint64_t)(x)),helper_232(x))
#define sub_180004650(x,...) sim(5,(uint64_t)(x))
#define sub_180004698(x,...) sim(6,(uint64_t)(x))
#define sub_180004448(...) sim(7,0)
#define sub_180005188(...) sim(8,0)
#define sub_1800051B0(...) sim(9,0)
#define sub_1800047B8(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_180003AD8(uint64_t arg0) {
    uint32_t ld0;
    uint64_t call1531;
    uint32_t ld802;
    uint64_t call841543;
    uint64_t call1291587;
    uint64_t call1368;
    uint64_t v9;
    uint64_t v11;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[191];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_180001000 + 28832))[image_byte13];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_2;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    return 0;
L_bb_2:
    { uint32_t image_bits14 = (ld0 - 1);
        for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
            ((volatile uint8_t*)(unk_180001000 + 28832))[image_byte15] = ((const uint8_t*)&image_bits14)[image_byte15];
    }
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        call1531 = sub_180004198();
        goto L_bb_3_seh_cont;
L_bb_3_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1531);
        goto L_bb_4;
L_bb_4:
        __try {
            ld802 = 0;
            for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
                ((uint8_t*)&ld802)[image_byte16] = ((volatile uint8_t*)(unk_180001000 + 28880))[image_byte16];
            if (((uint8_t)(((unsigned)ld802 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_8;
            } else {
                goto L_bb_5;
            }
L_bb_5:
            call841543 = sub_180004400();
            goto L_bb_5_seh_cont;
L_bb_5_seh_cont:
            sub_180004058((uint64_t)(void*)call841543);
            goto L_bb_5_seh_cont_seh_cont;
L_bb_5_seh_cont_seh_cont:
            sub_1800049C0(0);
            goto L_bb_5_seh_cont_seh_cont_seh_cont;
L_bb_5_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits17 = 0;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_180001000 + 28880))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
            neverd_seh_normal = 1;
            goto L_bb_6;
        } __finally {
            if (!neverd_seh_normal) {
                sub_180005188(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_6:
        neverd_seh_normal = 0;
        sub_180004650((uint64_t)(void*)(uint64_t)((uint32_t)(call1531)));
        goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
        call1291587 = sub_180004698((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_7;
    } __finally {
        if (!neverd_seh_normal) {
            v9 = sub_1800051B0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_7:
    call1368 = sub_180004448();
    return (uint64_t)((uint32_t)((uint8_t)(call1291587)));
L_bb_8:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_1800047B8(7);
            __builtin_unreachable();
L_bb_8_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_180005188(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v11 = sub_1800051B0(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_180003AD8
#undef sub_180004198
#undef sub_180004400
#undef sub_180004058
#undef sub_1800049C0
#undef sub_180004650
#undef sub_180004698
#undef sub_180004448
#undef sub_180005188
#undef sub_1800051B0
#undef sub_1800047B8
#undef unk_180001000

static int run_232(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x80a0)=trial<2?0:3; CELL(0x80d0)=2;
    CELL(0x80a0-4)=CELL(0x80a0+4)=CELL(0x80d0-4)=CELL(0x80d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_232((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x80a0-4)!=0x55aa5500||CELL(0x80a0+4)!=0x55aa5500||
       CELL(0x80d0-4)!=0x55aa5500||CELL(0x80d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x80a0)||CELL(0x80d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x80d0)!=(fault<5?2:0)||CELL(0x80a0)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 232 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x80d0)||CELL(0x80a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 232 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x80a0),CELL(0x80d0));return 4;
    }
  }
  return 0;
}
uint64_t helper_238(uint64_t arg0) {
    return arg0;
}
#define sub_180001540 entry_238
#define sub_1800019B8(...) sim(1,0)
#define sub_180001C20(...) sim(2,0)
#define sub_180001948(...) sim(3,0)
#define sub_180001EC8(x,...) (sim(4,(uint64_t)(x)),helper_238(x))
#define sub_180001DB8(x,...) sim(5,(uint64_t)(x))
#define sub_180001E00(x,...) sim(6,(uint64_t)(x))
#define sub_180001C68(...) sim(7,0)
#define sub_18000220C(...) sim(8,0)
#define sub_180002234(...) sim(9,0)
#define sub_180001E58(...) sim(10,0)
#define unk_180001000 (buffer+0x1000)
__declspec(noinline) uint64_t sub_180001540(uint64_t arg0) {
    uint32_t ld0;
    uint64_t call1531;
    uint32_t ld802;
    uint64_t call841543;
    uint64_t call1291587;
    uint64_t call1368;
    uint64_t v9;
    uint64_t v11;
    _Alignas(16) struct {
        uint8_t gap0[16];
        uint8_t var_m30;
        uint8_t gap11[191];
    } frame0;

    volatile unsigned char neverd_seh_normal;
L_frame_setup:
    goto L_bb_0;
L_bb_0:
    ld0 = 0;
    for (unsigned image_byte13 = 0; image_byte13 < 4; ++image_byte13)
        ((uint8_t*)&ld0)[image_byte13] = ((volatile uint8_t*)(unk_180001000 + 12448))[image_byte13];
    if (((uint8_t)(((int32_t)(0) < (int32_t)(ld0))) != (uint8_t)(0))) {
        goto L_bb_2;
    } else {
        goto L_bb_1;
    }
L_bb_1:
    return 0;
L_bb_2:
    { uint32_t image_bits14 = (ld0 - 1);
        for (unsigned image_byte15 = 0; image_byte15 < 4; ++image_byte15)
            ((volatile uint8_t*)(unk_180001000 + 12448))[image_byte15] = ((const uint8_t*)&image_bits14)[image_byte15];
    }
    goto L_bb_3;
L_bb_3:
    neverd_seh_normal = 0;
    __try {
        call1531 = sub_1800019B8();
        goto L_bb_3_seh_cont;
L_bb_3_seh_cont:
        *(volatile uint8_t*)(&frame0.var_m30) = (uint8_t)(call1531);
        goto L_bb_4;
L_bb_4:
        __try {
            ld802 = 0;
            for (unsigned image_byte16 = 0; image_byte16 < 4; ++image_byte16)
                ((uint8_t*)&ld802)[image_byte16] = ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte16];
            if (((uint8_t)(((unsigned)ld802 != 2)) != (uint8_t)(0))) {
                neverd_seh_normal = 1;
                goto L_bb_8;
            } else {
                goto L_bb_5;
            }
L_bb_5:
            call841543 = sub_180001C20();
            goto L_bb_5_seh_cont;
L_bb_5_seh_cont:
            sub_180001948((uint64_t)(void*)call841543);
            goto L_bb_5_seh_cont_seh_cont;
L_bb_5_seh_cont_seh_cont:
            sub_180001EC8(0);
            goto L_bb_5_seh_cont_seh_cont_seh_cont;
L_bb_5_seh_cont_seh_cont_seh_cont:
            { uint32_t image_bits17 = 0;
                for (unsigned image_byte18 = 0; image_byte18 < 4; ++image_byte18)
                    ((volatile uint8_t*)(unk_180001000 + 12496))[image_byte18] = ((const uint8_t*)&image_bits17)[image_byte18];
            }
            neverd_seh_normal = 1;
            goto L_bb_6;
        } __finally {
            if (!neverd_seh_normal) {
                sub_18000220C(1, (void*)(uintptr_t)(&frame0));
            }
        }
L_bb_6:
        neverd_seh_normal = 0;
        sub_180001DB8((uint64_t)(void*)(uint64_t)((uint32_t)(call1531)));
        goto L_bb_6_seh_cont;
L_bb_6_seh_cont:
        call1291587 = sub_180001E00((uint64_t)(void*)(uint64_t)((uint32_t)(arg0)), 0);
        neverd_seh_normal = 1;
        goto L_bb_7;
    } __finally {
        if (!neverd_seh_normal) {
            v9 = sub_180002234(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
L_bb_7:
    call1368 = sub_180001C68();
    return (uint64_t)((uint32_t)((uint8_t)(call1291587)));
L_bb_8:
    neverd_seh_normal = 0;
    __try {
        __try {
            sub_180001E58(7);
            __builtin_unreachable();
L_bb_8_seh_cont:
            neverd_seh_normal = 0;
            __builtin_unreachable();
        } __finally {
            if (!neverd_seh_normal) {
                sub_18000220C(1, (void*)(uintptr_t)(&frame0));
            }
        }
    } __finally {
        if (!neverd_seh_normal) {
            v11 = sub_180002234(1, (uint64_t)(uintptr_t)(&frame0));
        }
    }
}
#undef sub_180001540
#undef sub_1800019B8
#undef sub_180001C20
#undef sub_180001948
#undef sub_180001EC8
#undef sub_180001DB8
#undef sub_180001E00
#undef sub_180001C68
#undef sub_18000220C
#undef sub_180002234
#undef sub_180001E58
#undef unk_180001000

static int run_238(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={19,1289,12389,123459,1234569};
    fault=trial>=12?points[(trial-12)/4]:0;
    trace=0; arg4=arg5=arg6=~0ULL;
    key=(trial*83)&255;post=trial&1?0x765401:0x543200;
    CELL(0x40a0)=trial<2?0:3; CELL(0x40d0)=2;
    CELL(0x40a0-4)=CELL(0x40a0+4)=CELL(0x40d0-4)=CELL(0x40d0+4)=0x55aa5500;
    volatile uint64_t ret=0xfe;volatile unsigned caught=0;
    __try {ret=entry_238((trial*73)&255);}
    __except(EXCEPTION_EXECUTE_HANDLER) {caught=1;}
    if (CELL(0x40a0-4)!=0x55aa5500||CELL(0x40a0+4)!=0x55aa5500||
       CELL(0x40d0-4)!=0x55aa5500||CELL(0x40d0+4)!=0x55aa5500) return 1;
    if (trial<2) {
      if (trace||ret||caught||CELL(0x40a0)||CELL(0x40d0)!=2) return 2;
    } else if (fault) {
      if (!caught||ret!=0xfe||trace!=traces[(trial-12)/4]||CELL(0x40d0)!=(fault<5?2:0)||CELL(0x40a0)!=2||
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12389==12357&&arg5!=key)) {
        printf("fault 238 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 238 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a0),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
int main(void){int rc;
if((rc=run_52())){printf("sample 52 rc %d\n",rc);return rc;}
if((rc=run_58())){printf("sample 58 rc %d\n",rc);return rc;}
if((rc=run_64())){printf("sample 64 rc %d\n",rc);return rc;}
if((rc=run_70())){printf("sample 70 rc %d\n",rc);return rc;}
if((rc=run_100())){printf("sample 100 rc %d\n",rc);return rc;}
if((rc=run_106())){printf("sample 106 rc %d\n",rc);return rc;}
if((rc=run_112())){printf("sample 112 rc %d\n",rc);return rc;}
if((rc=run_118())){printf("sample 118 rc %d\n",rc);return rc;}
if((rc=run_124())){printf("sample 124 rc %d\n",rc);return rc;}
if((rc=run_130())){printf("sample 130 rc %d\n",rc);return rc;}
if((rc=run_136())){printf("sample 136 rc %d\n",rc);return rc;}
if((rc=run_142())){printf("sample 142 rc %d\n",rc);return rc;}
if((rc=run_220())){printf("sample 220 rc %d\n",rc);return rc;}
if((rc=run_226())){printf("sample 226 rc %d\n",rc);return rc;}
if((rc=run_232())){printf("sample 232 rc %d\n",rc);return rc;}
if((rc=run_238())){printf("sample 238 rc %d\n",rc);return rc;}
printf("EMPTY OK 512 checks\n");return 0;}
