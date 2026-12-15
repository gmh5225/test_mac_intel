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
    if (code==1) return key;
    if (fault && code==fault) RaiseException(0xE0001223,0,0,0);
    if (code==4) arg4=x;
    if (code==5) arg5=x;
    if (code==6) { arg6=x; return post; }
    return 0x4277;
}

int64_t helper_52(int64_t arg0) {
    int64_t t9_2;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v23_0;
    int64_t v3;

    v0 = arg0;
    return v0;
}
#define sub_180003B88 entry_52
#define sub_1800042A0(...) sim(1,0)
#define sub_180004588(...) sim(2,0)
#define sub_1800040B8(...) sim(3,0)
#define sub_180004938(x,...) (sim(4,(uint64_t)(x)),helper_52(x))
#define sub_180004300(x,...) sim(5,(uint64_t)(x))
#define sub_1800043A0(x,...) sim(6,(uint64_t)(x))
#define sub_1800045C8(...) sim(7,0)
#define sub_180004830(...) sim(0,0)
#define g_180007000_bytes (buffer+0x7000)
__declspec(noinline) int64_t sub_180003B88(int64_t arg0) {
    int8_t var_m30;
    uint32_t t17;
    int64_t v0;
    int32_t v1;
    int64_t v19_0;
    uint32_t v2;
    int32_t v7;

    t17 = *(uint32_t *)(uintptr_t)(&g_180007000_bytes[168]);
    v19_0 = t17;
    if ((int32_t)v19_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180007000_bytes[168]) = (uint32_t)v19_0 - 1;
    __try {
        v1 = (uint32_t)(sub_1800042A0());
        v2 = v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180007000_bytes[208]) == 2) {
                sub_180004588();
                sub_1800040B8();
                sub_180004938(0);
                *(uint32_t *)(uintptr_t)(&g_180007000_bytes[208]) = 0;
            } else {
                sub_180004830();
            }
        } __finally {
            /* finally handler @ 0x180004D78 */
            if (AbnormalTermination()) {
                sub_180004300((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180004300((int64_t)v2);
        v7 = (uint8_t)(sub_1800043A0((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x180004DA0 */
        if (AbnormalTermination()) {
            sub_1800045C8();
        }
    }
    sub_1800045C8();
    v0 = (uint32_t)((int32_t)(uint8_t)v7);
    return v0;
}
#undef sub_180003B88
#undef sub_1800042A0
#undef sub_180004588
#undef sub_1800040B8
#undef sub_180004938
#undef sub_180004300
#undef sub_1800043A0
#undef sub_1800045C8
#undef sub_180004830
#undef g_180007000_bytes

static int run_52(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 52 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x70d0)||CELL(0x70a8)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 52 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x70a8),CELL(0x70d0));return 4;
    }
  }
  return 0;
}
int64_t helper_58(int64_t arg0) {
    int64_t t9_2;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v23_0;
    int64_t v3;

    v0 = arg0;
    return v0;
}
#define sub_1800014B8 entry_58
#define sub_180001A48(...) sim(1,0)
#define sub_180001D30(...) sim(2,0)
#define sub_180001900(...) sim(3,0)
#define sub_180001E80(x,...) (sim(4,(uint64_t)(x)),helper_58(x))
#define sub_180001AA8(x,...) sim(5,(uint64_t)(x))
#define sub_180001B48(x,...) sim(6,(uint64_t)(x))
#define sub_180001D70(...) sim(7,0)
#define sub_180001E10(...) sim(0,0)
#define g_180004000_bytes (buffer+0x4000)
__declspec(noinline) int64_t sub_1800014B8(int64_t arg0) {
    int8_t var_m30;
    uint32_t t17;
    int64_t v0;
    int32_t v1;
    int64_t v19_0;
    uint32_t v2;
    int32_t v7;

    t17 = *(uint32_t *)(uintptr_t)(&g_180004000_bytes[168]);
    v19_0 = t17;
    if ((int32_t)v19_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180004000_bytes[168]) = (uint32_t)v19_0 - 1;
    __try {
        v1 = (uint32_t)(sub_180001A48());
        v2 = v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180004000_bytes[208]) == 2) {
                sub_180001D30();
                sub_180001900();
                sub_180001E80(0);
                *(uint32_t *)(uintptr_t)(&g_180004000_bytes[208]) = 0;
            } else {
                sub_180001E10();
            }
        } __finally {
            /* finally handler @ 0x180001F3C */
            if (AbnormalTermination()) {
                sub_180001AA8((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180001AA8((int64_t)v2);
        v7 = (uint8_t)(sub_180001B48((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x180001F64 */
        if (AbnormalTermination()) {
            sub_180001D70();
        }
    }
    sub_180001D70();
    v0 = (uint32_t)((int32_t)(uint8_t)v7);
    return v0;
}
#undef sub_1800014B8
#undef sub_180001A48
#undef sub_180001D30
#undef sub_180001900
#undef sub_180001E80
#undef sub_180001AA8
#undef sub_180001B48
#undef sub_180001D70
#undef sub_180001E10
#undef g_180004000_bytes

static int run_58(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 58 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a8)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 58 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a8),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
int64_t helper_64(int64_t arg0) {
    int64_t t9_2;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v23_0;
    int64_t v3;

    v0 = arg0;
    return v0;
}
#define sub_180003B88 entry_64
#define sub_1800042A0(...) sim(1,0)
#define sub_180004588(...) sim(2,0)
#define sub_1800040B8(...) sim(3,0)
#define sub_180004938(x,...) (sim(4,(uint64_t)(x)),helper_64(x))
#define sub_180004300(x,...) sim(5,(uint64_t)(x))
#define sub_1800043A0(x,...) sim(6,(uint64_t)(x))
#define sub_1800045C8(...) sim(7,0)
#define sub_180004830(...) sim(0,0)
#define g_180007000_bytes (buffer+0x7000)
__declspec(noinline) int64_t sub_180003B88(int64_t arg0) {
    int8_t var_m30;
    uint32_t t17;
    int64_t v0;
    int32_t v1;
    int64_t v19_0;
    uint32_t v2;
    int32_t v7;

    t17 = *(uint32_t *)(uintptr_t)(&g_180007000_bytes[168]);
    v19_0 = t17;
    if ((int32_t)v19_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180007000_bytes[168]) = (uint32_t)v19_0 - 1;
    __try {
        v1 = (uint32_t)(sub_1800042A0());
        v2 = v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180007000_bytes[208]) == 2) {
                sub_180004588();
                sub_1800040B8();
                sub_180004938(0);
                *(uint32_t *)(uintptr_t)(&g_180007000_bytes[208]) = 0;
            } else {
                sub_180004830();
            }
        } __finally {
            /* finally handler @ 0x180004D78 */
            if (AbnormalTermination()) {
                sub_180004300((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180004300((int64_t)v2);
        v7 = (uint8_t)(sub_1800043A0((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x180004DA0 */
        if (AbnormalTermination()) {
            sub_1800045C8();
        }
    }
    sub_1800045C8();
    v0 = (uint32_t)((int32_t)(uint8_t)v7);
    return v0;
}
#undef sub_180003B88
#undef sub_1800042A0
#undef sub_180004588
#undef sub_1800040B8
#undef sub_180004938
#undef sub_180004300
#undef sub_1800043A0
#undef sub_1800045C8
#undef sub_180004830
#undef g_180007000_bytes

static int run_64(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 64 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x70d0)||CELL(0x70a8)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 64 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x70a8),CELL(0x70d0));return 4;
    }
  }
  return 0;
}
int64_t helper_70(int64_t arg0) {
    int64_t t9_2;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v23_0;
    int64_t v3;

    v0 = arg0;
    return v0;
}
#define sub_1800014B8 entry_70
#define sub_180001A48(...) sim(1,0)
#define sub_180001D30(...) sim(2,0)
#define sub_180001900(...) sim(3,0)
#define sub_180001E80(x,...) (sim(4,(uint64_t)(x)),helper_70(x))
#define sub_180001AA8(x,...) sim(5,(uint64_t)(x))
#define sub_180001B48(x,...) sim(6,(uint64_t)(x))
#define sub_180001D70(...) sim(7,0)
#define sub_180001E10(...) sim(0,0)
#define g_180004000_bytes (buffer+0x4000)
__declspec(noinline) int64_t sub_1800014B8(int64_t arg0) {
    int8_t var_m30;
    uint32_t t17;
    int64_t v0;
    int32_t v1;
    int64_t v19_0;
    uint32_t v2;
    int32_t v7;

    t17 = *(uint32_t *)(uintptr_t)(&g_180004000_bytes[168]);
    v19_0 = t17;
    if ((int32_t)v19_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180004000_bytes[168]) = (uint32_t)v19_0 - 1;
    __try {
        v1 = (uint32_t)(sub_180001A48());
        v2 = v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180004000_bytes[208]) == 2) {
                sub_180001D30();
                sub_180001900();
                sub_180001E80(0);
                *(uint32_t *)(uintptr_t)(&g_180004000_bytes[208]) = 0;
            } else {
                sub_180001E10();
            }
        } __finally {
            /* finally handler @ 0x180001F3C */
            if (AbnormalTermination()) {
                sub_180001AA8((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180001AA8((int64_t)v2);
        v7 = (uint8_t)(sub_180001B48((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x180001F64 */
        if (AbnormalTermination()) {
            sub_180001D70();
        }
    }
    sub_180001D70();
    v0 = (uint32_t)((int32_t)(uint8_t)v7);
    return v0;
}
#undef sub_1800014B8
#undef sub_180001A48
#undef sub_180001D30
#undef sub_180001900
#undef sub_180001E80
#undef sub_180001AA8
#undef sub_180001B48
#undef sub_180001D70
#undef sub_180001E10
#undef g_180004000_bytes

static int run_70(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 70 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a8)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 70 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a8),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
int64_t helper_100(int64_t arg0) {
    int64_t t9_2;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v23_0;
    int64_t v3;

    v0 = arg0;
    return v0;
}
#define sub_180003A90 entry_100
#define sub_1800040A0(...) sim(1,0)
#define sub_180004260(...) sim(2,0)
#define sub_180003F58(...) sim(3,0)
#define sub_1800047D8(x,...) (sim(4,(uint64_t)(x)),helper_100(x))
#define sub_1800044A0(x,...) sim(5,(uint64_t)(x))
#define sub_1800044E8(x,...) sim(6,(uint64_t)(x))
#define sub_1800042A0(...) sim(7,0)
#define sub_1800045D8(...) sim(0,0)
#define g_180007000_bytes (buffer+0x7000)
__declspec(noinline) int64_t sub_180003A90(int64_t arg0) {
    int8_t var_m30;
    uint32_t t17;
    int64_t v0;
    int32_t v1;
    int64_t v19_0;
    uint32_t v2;
    int32_t v7;

    t17 = *(uint32_t *)(uintptr_t)(&g_180007000_bytes[160]);
    v19_0 = t17;
    if ((int32_t)v19_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180007000_bytes[160]) = (uint32_t)v19_0 - 1;
    __try {
        v1 = (uint32_t)(sub_1800040A0());
        v2 = v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180007000_bytes[208]) == 2) {
                sub_180004260();
                sub_180003F58();
                sub_1800047D8(0);
                *(uint32_t *)(uintptr_t)(&g_180007000_bytes[208]) = 0;
            } else {
                sub_1800045D8();
            }
        } __finally {
            /* finally handler @ 0x180004EB0 */
            if (AbnormalTermination()) {
                sub_1800044A0((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_1800044A0((int64_t)v2);
        v7 = (uint8_t)(sub_1800044E8((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x180004ED8 */
        if (AbnormalTermination()) {
            sub_1800042A0();
        }
    }
    sub_1800042A0();
    v0 = (uint32_t)((int32_t)(uint8_t)v7);
    return v0;
}
#undef sub_180003A90
#undef sub_1800040A0
#undef sub_180004260
#undef sub_180003F58
#undef sub_1800047D8
#undef sub_1800044A0
#undef sub_1800044E8
#undef sub_1800042A0
#undef sub_1800045D8
#undef g_180007000_bytes

static int run_100(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 100 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x70d0)||CELL(0x70a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 100 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x70a0),CELL(0x70d0));return 4;
    }
  }
  return 0;
}
int64_t helper_106(int64_t arg0) {
    int64_t t9_2;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v23_0;
    int64_t v3;

    v0 = arg0;
    return v0;
}
#define sub_1800014E8 entry_106
#define sub_180001938(...) sim(1,0)
#define sub_180001AF8(...) sim(2,0)
#define sub_1800018C8(...) sim(3,0)
#define sub_180001E48(x,...) (sim(4,(uint64_t)(x)),helper_106(x))
#define sub_180001D38(x,...) sim(5,(uint64_t)(x))
#define sub_180001D80(x,...) sim(6,(uint64_t)(x))
#define sub_180001B38(...) sim(7,0)
#define sub_180001DD8(...) sim(0,0)
#define g_180004000_bytes (buffer+0x4000)
__declspec(noinline) int64_t sub_1800014E8(int64_t arg0) {
    int8_t var_m30;
    uint32_t t17;
    int64_t v0;
    int32_t v1;
    int64_t v19_0;
    uint32_t v2;
    int32_t v7;

    t17 = *(uint32_t *)(uintptr_t)(&g_180004000_bytes[160]);
    v19_0 = t17;
    if ((int32_t)v19_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180004000_bytes[160]) = (uint32_t)v19_0 - 1;
    __try {
        v1 = (uint32_t)(sub_180001938());
        v2 = v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180004000_bytes[208]) == 2) {
                sub_180001AF8();
                sub_1800018C8();
                sub_180001E48(0);
                *(uint32_t *)(uintptr_t)(&g_180004000_bytes[208]) = 0;
            } else {
                sub_180001DD8();
            }
        } __finally {
            /* finally handler @ 0x1800020B8 */
            if (AbnormalTermination()) {
                sub_180001D38((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180001D38((int64_t)v2);
        v7 = (uint8_t)(sub_180001D80((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x1800020E0 */
        if (AbnormalTermination()) {
            sub_180001B38();
        }
    }
    sub_180001B38();
    v0 = (uint32_t)((int32_t)(uint8_t)v7);
    return v0;
}
#undef sub_1800014E8
#undef sub_180001938
#undef sub_180001AF8
#undef sub_1800018C8
#undef sub_180001E48
#undef sub_180001D38
#undef sub_180001D80
#undef sub_180001B38
#undef sub_180001DD8
#undef g_180004000_bytes

static int run_106(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 106 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 106 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a0),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
int64_t helper_112(int64_t arg0) {
    int64_t t9_2;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v23_0;
    int64_t v3;

    v0 = arg0;
    return v0;
}
#define sub_180003A90 entry_112
#define sub_1800040A0(...) sim(1,0)
#define sub_180004260(...) sim(2,0)
#define sub_180003F58(...) sim(3,0)
#define sub_1800047D8(x,...) (sim(4,(uint64_t)(x)),helper_112(x))
#define sub_1800044A0(x,...) sim(5,(uint64_t)(x))
#define sub_1800044E8(x,...) sim(6,(uint64_t)(x))
#define sub_1800042A0(...) sim(7,0)
#define sub_1800045D8(...) sim(0,0)
#define g_180007000_bytes (buffer+0x7000)
__declspec(noinline) int64_t sub_180003A90(int64_t arg0) {
    int8_t var_m30;
    uint32_t t17;
    int64_t v0;
    int32_t v1;
    int64_t v19_0;
    uint32_t v2;
    int32_t v7;

    t17 = *(uint32_t *)(uintptr_t)(&g_180007000_bytes[160]);
    v19_0 = t17;
    if ((int32_t)v19_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180007000_bytes[160]) = (uint32_t)v19_0 - 1;
    __try {
        v1 = (uint32_t)(sub_1800040A0());
        v2 = v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180007000_bytes[208]) == 2) {
                sub_180004260();
                sub_180003F58();
                sub_1800047D8(0);
                *(uint32_t *)(uintptr_t)(&g_180007000_bytes[208]) = 0;
            } else {
                sub_1800045D8();
            }
        } __finally {
            /* finally handler @ 0x180004EB0 */
            if (AbnormalTermination()) {
                sub_1800044A0((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_1800044A0((int64_t)v2);
        v7 = (uint8_t)(sub_1800044E8((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x180004ED8 */
        if (AbnormalTermination()) {
            sub_1800042A0();
        }
    }
    sub_1800042A0();
    v0 = (uint32_t)((int32_t)(uint8_t)v7);
    return v0;
}
#undef sub_180003A90
#undef sub_1800040A0
#undef sub_180004260
#undef sub_180003F58
#undef sub_1800047D8
#undef sub_1800044A0
#undef sub_1800044E8
#undef sub_1800042A0
#undef sub_1800045D8
#undef g_180007000_bytes

static int run_112(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 112 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x70d0)||CELL(0x70a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 112 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x70a0),CELL(0x70d0));return 4;
    }
  }
  return 0;
}
int64_t helper_118(int64_t arg0) {
    int64_t t9_2;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v23_0;
    int64_t v3;

    v0 = arg0;
    return v0;
}
#define sub_1800014E8 entry_118
#define sub_180001938(...) sim(1,0)
#define sub_180001AF8(...) sim(2,0)
#define sub_1800018C8(...) sim(3,0)
#define sub_180001E48(x,...) (sim(4,(uint64_t)(x)),helper_118(x))
#define sub_180001D38(x,...) sim(5,(uint64_t)(x))
#define sub_180001D80(x,...) sim(6,(uint64_t)(x))
#define sub_180001B38(...) sim(7,0)
#define sub_180001DD8(...) sim(0,0)
#define g_180004000_bytes (buffer+0x4000)
__declspec(noinline) int64_t sub_1800014E8(int64_t arg0) {
    int8_t var_m30;
    uint32_t t17;
    int64_t v0;
    int32_t v1;
    int64_t v19_0;
    uint32_t v2;
    int32_t v7;

    t17 = *(uint32_t *)(uintptr_t)(&g_180004000_bytes[160]);
    v19_0 = t17;
    if ((int32_t)v19_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180004000_bytes[160]) = (uint32_t)v19_0 - 1;
    __try {
        v1 = (uint32_t)(sub_180001938());
        v2 = v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180004000_bytes[208]) == 2) {
                sub_180001AF8();
                sub_1800018C8();
                sub_180001E48(0);
                *(uint32_t *)(uintptr_t)(&g_180004000_bytes[208]) = 0;
            } else {
                sub_180001DD8();
            }
        } __finally {
            /* finally handler @ 0x1800020B8 */
            if (AbnormalTermination()) {
                sub_180001D38((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180001D38((int64_t)v2);
        v7 = (uint8_t)(sub_180001D80((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x1800020E0 */
        if (AbnormalTermination()) {
            sub_180001B38();
        }
    }
    sub_180001B38();
    v0 = (uint32_t)((int32_t)(uint8_t)v7);
    return v0;
}
#undef sub_1800014E8
#undef sub_180001938
#undef sub_180001AF8
#undef sub_1800018C8
#undef sub_180001E48
#undef sub_180001D38
#undef sub_180001D80
#undef sub_180001B38
#undef sub_180001DD8
#undef g_180004000_bytes

static int run_118(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 118 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 118 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a0),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
int64_t helper_124(int64_t arg0) {
    int64_t t10_3;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v26_0;
    int64_t v3;
    int64_t v4;

    v0 = arg0;
    return v0;
}
#define sub_1800014C8 entry_124
#define sub_180001A70(...) sim(1,0)
#define sub_180001C28(...) sim(2,0)
#define sub_180001938(...) sim(3,0)
#define sub_180002168(x,...) (sim(4,(uint64_t)(x)),helper_124(x))
#define sub_180001E50(x,...) sim(5,(uint64_t)(x))
#define sub_180001E88(x,...) sim(6,(uint64_t)(x))
#define sub_180001C60(...) sim(7,0)
#define sub_180001F68(...) sim(0,0)
#define g_180004000_bytes (buffer+0x4000)
__declspec(noinline) int64_t sub_1800014C8(int64_t arg0) {
    int8_t var_m30;
    uint32_t t19;
    int64_t v0;
    int32_t v1;
    uint32_t v2;
    int64_t v21_0;
    int32_t v7;

    t19 = *(uint32_t *)(uintptr_t)(&g_180004000_bytes[48]);
    v21_0 = t19;
    if ((int32_t)v21_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180004000_bytes[48]) = (uint32_t)v21_0 - 1;
    __try {
        v1 = (uint8_t)(sub_180001A70());
        v2 = (uint8_t)v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180004000_bytes[96]) == 2) {
                sub_180001C28();
                sub_180001938();
                sub_180002168(0);
                *(uint32_t *)(uintptr_t)(&g_180004000_bytes[96]) = 0;
            } else {
                sub_180001F68();
            }
        } __finally {
            /* finally handler @ 0x18000274C */
            if (AbnormalTermination()) {
                sub_180001E50((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180001E50((int64_t)v2);
        v7 = (uint8_t)(sub_180001E88((int64_t)(uint32_t)((int32_t)(uint8_t)arg0), 0));
    } __finally {
        /* finally handler @ 0x18000276C */
        if (AbnormalTermination()) {
            sub_180001C60();
        }
    }
    sub_180001C60();
    v0 = (uint32_t)((int32_t)((uint8_t)v7 != 0));
    return v0;
}
#undef sub_1800014C8
#undef sub_180001A70
#undef sub_180001C28
#undef sub_180001938
#undef sub_180002168
#undef sub_180001E50
#undef sub_180001E88
#undef sub_180001C60
#undef sub_180001F68
#undef g_180004000_bytes

static int run_124(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 124 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x4060)||CELL(0x4030)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 124 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x4030),CELL(0x4060));return 4;
    }
  }
  return 0;
}
int64_t helper_130(int64_t arg0) {
    int64_t t10_3;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v26_0;
    int64_t v3;
    int64_t v4;

    v0 = arg0;
    return v0;
}
#define sub_1800013B8 entry_130
#define sub_1800017E0(...) sim(1,0)
#define sub_180001998(...) sim(2,0)
#define sub_180001778(...) sim(3,0)
#define sub_180001CC0(x,...) (sim(4,(uint64_t)(x)),helper_130(x))
#define sub_180001BC0(x,...) sim(5,(uint64_t)(x))
#define sub_180001BF8(x,...) sim(6,(uint64_t)(x))
#define sub_1800019D0(...) sim(7,0)
#define sub_180001C50(...) sim(0,0)
#define g_180003000_bytes (buffer+0x3000)
__declspec(noinline) int64_t sub_1800013B8(int64_t arg0) {
    int8_t var_m30;
    uint32_t t19;
    int64_t v0;
    int32_t v1;
    uint32_t v2;
    int64_t v21_0;
    int32_t v7;

    t19 = *(uint32_t *)(uintptr_t)(&g_180003000_bytes[48]);
    v21_0 = t19;
    if ((int32_t)v21_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180003000_bytes[48]) = (uint32_t)v21_0 - 1;
    __try {
        v1 = (uint8_t)(sub_1800017E0());
        v2 = (uint8_t)v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180003000_bytes[96]) == 2) {
                sub_180001998();
                sub_180001778();
                sub_180001CC0(0);
                *(uint32_t *)(uintptr_t)(&g_180003000_bytes[96]) = 0;
            } else {
                sub_180001C50();
            }
        } __finally {
            /* finally handler @ 0x180001F1C */
            if (AbnormalTermination()) {
                sub_180001BC0((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180001BC0((int64_t)v2);
        v7 = (uint8_t)(sub_180001BF8((int64_t)(uint32_t)((int32_t)(uint8_t)arg0), 0));
    } __finally {
        /* finally handler @ 0x180001F3C */
        if (AbnormalTermination()) {
            sub_1800019D0();
        }
    }
    sub_1800019D0();
    v0 = (uint32_t)((int32_t)((uint8_t)v7 != 0));
    return v0;
}
#undef sub_1800013B8
#undef sub_1800017E0
#undef sub_180001998
#undef sub_180001778
#undef sub_180001CC0
#undef sub_180001BC0
#undef sub_180001BF8
#undef sub_1800019D0
#undef sub_180001C50
#undef g_180003000_bytes

static int run_130(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 130 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x3060)||CELL(0x3030)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 130 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x3030),CELL(0x3060));return 4;
    }
  }
  return 0;
}
int64_t helper_136(int64_t arg0) {
    int64_t t10_3;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v26_0;
    int64_t v3;
    int64_t v4;

    v0 = arg0;
    return v0;
}
#define sub_1800014C8 entry_136
#define sub_180001A70(...) sim(1,0)
#define sub_180001C28(...) sim(2,0)
#define sub_180001938(...) sim(3,0)
#define sub_180002168(x,...) (sim(4,(uint64_t)(x)),helper_136(x))
#define sub_180001E50(x,...) sim(5,(uint64_t)(x))
#define sub_180001E88(x,...) sim(6,(uint64_t)(x))
#define sub_180001C60(...) sim(7,0)
#define sub_180001F68(...) sim(0,0)
#define g_180004000_bytes (buffer+0x4000)
__declspec(noinline) int64_t sub_1800014C8(int64_t arg0) {
    int8_t var_m30;
    uint32_t t19;
    int64_t v0;
    int32_t v1;
    uint32_t v2;
    int64_t v21_0;
    int32_t v7;

    t19 = *(uint32_t *)(uintptr_t)(&g_180004000_bytes[48]);
    v21_0 = t19;
    if ((int32_t)v21_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180004000_bytes[48]) = (uint32_t)v21_0 - 1;
    __try {
        v1 = (uint8_t)(sub_180001A70());
        v2 = (uint8_t)v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180004000_bytes[96]) == 2) {
                sub_180001C28();
                sub_180001938();
                sub_180002168(0);
                *(uint32_t *)(uintptr_t)(&g_180004000_bytes[96]) = 0;
            } else {
                sub_180001F68();
            }
        } __finally {
            /* finally handler @ 0x18000274C */
            if (AbnormalTermination()) {
                sub_180001E50((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180001E50((int64_t)v2);
        v7 = (uint8_t)(sub_180001E88((int64_t)(uint32_t)((int32_t)(uint8_t)arg0), 0));
    } __finally {
        /* finally handler @ 0x18000276C */
        if (AbnormalTermination()) {
            sub_180001C60();
        }
    }
    sub_180001C60();
    v0 = (uint32_t)((int32_t)((uint8_t)v7 != 0));
    return v0;
}
#undef sub_1800014C8
#undef sub_180001A70
#undef sub_180001C28
#undef sub_180001938
#undef sub_180002168
#undef sub_180001E50
#undef sub_180001E88
#undef sub_180001C60
#undef sub_180001F68
#undef g_180004000_bytes

static int run_136(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 136 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x4060)||CELL(0x4030)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 136 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x4030),CELL(0x4060));return 4;
    }
  }
  return 0;
}
int64_t helper_142(int64_t arg0) {
    int64_t t10_3;
    int64_t v0;
    uint64_t v1;
    uint64_t v2;
    int64_t v26_0;
    int64_t v3;
    int64_t v4;

    v0 = arg0;
    return v0;
}
#define sub_1800013B8 entry_142
#define sub_1800017E0(...) sim(1,0)
#define sub_180001998(...) sim(2,0)
#define sub_180001778(...) sim(3,0)
#define sub_180001CC0(x,...) (sim(4,(uint64_t)(x)),helper_142(x))
#define sub_180001BC0(x,...) sim(5,(uint64_t)(x))
#define sub_180001BF8(x,...) sim(6,(uint64_t)(x))
#define sub_1800019D0(...) sim(7,0)
#define sub_180001C50(...) sim(0,0)
#define g_180003000_bytes (buffer+0x3000)
__declspec(noinline) int64_t sub_1800013B8(int64_t arg0) {
    int8_t var_m30;
    uint32_t t19;
    int64_t v0;
    int32_t v1;
    uint32_t v2;
    int64_t v21_0;
    int32_t v7;

    t19 = *(uint32_t *)(uintptr_t)(&g_180003000_bytes[48]);
    v21_0 = t19;
    if ((int32_t)v21_0 <= 0) {
        v0 = 0;
        return v0;
    }
    *(int32_t *)(uintptr_t)(&g_180003000_bytes[48]) = (uint32_t)v21_0 - 1;
    __try {
        v1 = (uint8_t)(sub_1800017E0());
        v2 = (uint8_t)v1;
        var_m30 = (int8_t)v2;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180003000_bytes[96]) == 2) {
                sub_180001998();
                sub_180001778();
                sub_180001CC0(0);
                *(uint32_t *)(uintptr_t)(&g_180003000_bytes[96]) = 0;
            } else {
                sub_180001C50();
            }
        } __finally {
            /* finally handler @ 0x180001F1C */
            if (AbnormalTermination()) {
                sub_180001BC0((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180001BC0((int64_t)v2);
        v7 = (uint8_t)(sub_180001BF8((int64_t)(uint32_t)((int32_t)(uint8_t)arg0), 0));
    } __finally {
        /* finally handler @ 0x180001F3C */
        if (AbnormalTermination()) {
            sub_1800019D0();
        }
    }
    sub_1800019D0();
    v0 = (uint32_t)((int32_t)((uint8_t)v7 != 0));
    return v0;
}
#undef sub_1800013B8
#undef sub_1800017E0
#undef sub_180001998
#undef sub_180001778
#undef sub_180001CC0
#undef sub_180001BC0
#undef sub_180001BF8
#undef sub_1800019D0
#undef sub_180001C50
#undef g_180003000_bytes

static int run_142(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 142 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x3060)||CELL(0x3030)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 142 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x3030),CELL(0x3060));return 4;
    }
  }
  return 0;
}
int64_t helper_220(int64_t arg0) {
    int64_t v0;

    v0 = arg0;
    return v0;
}
#define sub_180003AD8 entry_220
#define sub_180004198(...) sim(1,0)
#define sub_180004400(...) sim(2,0)
#define sub_180004058(...) sim(3,0)
#define sub_1800049C0(x,...) (sim(4,(uint64_t)(x)),helper_220(x))
#define sub_180004650(x,...) sim(5,(uint64_t)(x))
#define sub_180004698(x,...) sim(6,(uint64_t)(x))
#define sub_180004448(...) sim(7,0)
#define sub_1800047B8(...) sim(0,0)
#define g_180008000_bytes (buffer+0x8000)
__declspec(noinline) int64_t sub_180003AD8(int64_t arg0) {
    int8_t var_m30;
    uint32_t t22;
    int32_t v0;
    uint32_t v1;
    int64_t v24_0;
    int32_t v6;

    t22 = *(uint32_t *)(uintptr_t)(&g_180008000_bytes[160]);
    v24_0 = t22;
    if ((int32_t)v24_0 <= 0) {
        return 0;
    }
    *(int32_t *)(uintptr_t)(&g_180008000_bytes[160]) = (uint32_t)v24_0 - 1;
    __try {
        v0 = (uint32_t)(sub_180004198());
        v1 = v0;
        var_m30 = (int8_t)v1;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180008000_bytes[208]) == 2) {
                sub_180004400();
                sub_180004058();
                sub_1800049C0(0);
                *(uint32_t *)(uintptr_t)(&g_180008000_bytes[208]) = 0;
            } else {
                sub_1800047B8();
            }
        } __finally {
            /* finally handler @ 0x180005188 */
            if (AbnormalTermination()) {
                sub_180004650((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180004650((int64_t)v1);
        v6 = (uint8_t)(sub_180004698((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x1800051B0 */
        if (AbnormalTermination()) {
            sub_180004448();
        }
    }
    sub_180004448();
    return (int64_t)(uint32_t)((int32_t)(uint8_t)v6);
}
#undef sub_180003AD8
#undef sub_180004198
#undef sub_180004400
#undef sub_180004058
#undef sub_1800049C0
#undef sub_180004650
#undef sub_180004698
#undef sub_180004448
#undef sub_1800047B8
#undef g_180008000_bytes

static int run_220(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 220 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x80d0)||CELL(0x80a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 220 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x80a0),CELL(0x80d0));return 4;
    }
  }
  return 0;
}
int64_t helper_226(int64_t arg0) {
    int64_t v0;

    v0 = arg0;
    return v0;
}
#define sub_180001540 entry_226
#define sub_1800019B8(...) sim(1,0)
#define sub_180001C20(...) sim(2,0)
#define sub_180001948(...) sim(3,0)
#define sub_180001EC8(x,...) (sim(4,(uint64_t)(x)),helper_226(x))
#define sub_180001DB8(x,...) sim(5,(uint64_t)(x))
#define sub_180001E00(x,...) sim(6,(uint64_t)(x))
#define sub_180001C68(...) sim(7,0)
#define sub_180001E58(...) sim(0,0)
#define g_180004000_bytes (buffer+0x4000)
__declspec(noinline) int64_t sub_180001540(int64_t arg0) {
    int8_t var_m30;
    uint32_t t22;
    int32_t v0;
    uint32_t v1;
    int64_t v24_0;
    int32_t v6;

    t22 = *(uint32_t *)(uintptr_t)(&g_180004000_bytes[160]);
    v24_0 = t22;
    if ((int32_t)v24_0 <= 0) {
        return 0;
    }
    *(int32_t *)(uintptr_t)(&g_180004000_bytes[160]) = (uint32_t)v24_0 - 1;
    __try {
        v0 = (uint32_t)(sub_1800019B8());
        v1 = v0;
        var_m30 = (int8_t)v1;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180004000_bytes[208]) == 2) {
                sub_180001C20();
                sub_180001948();
                sub_180001EC8(0);
                *(uint32_t *)(uintptr_t)(&g_180004000_bytes[208]) = 0;
            } else {
                sub_180001E58();
            }
        } __finally {
            /* finally handler @ 0x18000220C */
            if (AbnormalTermination()) {
                sub_180001DB8((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180001DB8((int64_t)v1);
        v6 = (uint8_t)(sub_180001E00((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x180002234 */
        if (AbnormalTermination()) {
            sub_180001C68();
        }
    }
    sub_180001C68();
    return (int64_t)(uint32_t)((int32_t)(uint8_t)v6);
}
#undef sub_180001540
#undef sub_1800019B8
#undef sub_180001C20
#undef sub_180001948
#undef sub_180001EC8
#undef sub_180001DB8
#undef sub_180001E00
#undef sub_180001C68
#undef sub_180001E58
#undef g_180004000_bytes

static int run_226(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 226 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x40d0)||CELL(0x40a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 226 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x40a0),CELL(0x40d0));return 4;
    }
  }
  return 0;
}
int64_t helper_232(int64_t arg0) {
    int64_t v0;

    v0 = arg0;
    return v0;
}
#define sub_180003AD8 entry_232
#define sub_180004198(...) sim(1,0)
#define sub_180004400(...) sim(2,0)
#define sub_180004058(...) sim(3,0)
#define sub_1800049C0(x,...) (sim(4,(uint64_t)(x)),helper_232(x))
#define sub_180004650(x,...) sim(5,(uint64_t)(x))
#define sub_180004698(x,...) sim(6,(uint64_t)(x))
#define sub_180004448(...) sim(7,0)
#define sub_1800047B8(...) sim(0,0)
#define g_180008000_bytes (buffer+0x8000)
__declspec(noinline) int64_t sub_180003AD8(int64_t arg0) {
    int8_t var_m30;
    uint32_t t22;
    int32_t v0;
    uint32_t v1;
    int64_t v24_0;
    int32_t v6;

    t22 = *(uint32_t *)(uintptr_t)(&g_180008000_bytes[160]);
    v24_0 = t22;
    if ((int32_t)v24_0 <= 0) {
        return 0;
    }
    *(int32_t *)(uintptr_t)(&g_180008000_bytes[160]) = (uint32_t)v24_0 - 1;
    __try {
        v0 = (uint32_t)(sub_180004198());
        v1 = v0;
        var_m30 = (int8_t)v1;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180008000_bytes[208]) == 2) {
                sub_180004400();
                sub_180004058();
                sub_1800049C0(0);
                *(uint32_t *)(uintptr_t)(&g_180008000_bytes[208]) = 0;
            } else {
                sub_1800047B8();
            }
        } __finally {
            /* finally handler @ 0x180005188 */
            if (AbnormalTermination()) {
                sub_180004650((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180004650((int64_t)v1);
        v6 = (uint8_t)(sub_180004698((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x1800051B0 */
        if (AbnormalTermination()) {
            sub_180004448();
        }
    }
    sub_180004448();
    return (int64_t)(uint32_t)((int32_t)(uint8_t)v6);
}
#undef sub_180003AD8
#undef sub_180004198
#undef sub_180004400
#undef sub_180004058
#undef sub_1800049C0
#undef sub_180004650
#undef sub_180004698
#undef sub_180004448
#undef sub_1800047B8
#undef g_180008000_bytes

static int run_232(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
        printf("fault 232 trial %u trace %llu key %llu arg5 %llu caught %u\n", trial,trace,key,arg5,caught);return 3;
      }
    } else if(caught||ret!=(post&255)||trace!=1234567||CELL(0x80d0)||CELL(0x80a0)!=2||
               arg4!=0||arg5!=key||arg6!=((trial*73)&255)) {
        printf("normal 232 trial %u trace %llu key %llu arg4/5/6 %llu %llu %llu ret %llu count %u state %u\n",trial,trace,key,arg4,arg5,arg6,ret,CELL(0x80a0),CELL(0x80d0));return 4;
    }
  }
  return 0;
}
int64_t helper_238(int64_t arg0) {
    int64_t v0;

    v0 = arg0;
    return v0;
}
#define sub_180001540 entry_238
#define sub_1800019B8(...) sim(1,0)
#define sub_180001C20(...) sim(2,0)
#define sub_180001948(...) sim(3,0)
#define sub_180001EC8(x,...) (sim(4,(uint64_t)(x)),helper_238(x))
#define sub_180001DB8(x,...) sim(5,(uint64_t)(x))
#define sub_180001E00(x,...) sim(6,(uint64_t)(x))
#define sub_180001C68(...) sim(7,0)
#define sub_180001E58(...) sim(0,0)
#define g_180004000_bytes (buffer+0x4000)
__declspec(noinline) int64_t sub_180001540(int64_t arg0) {
    int8_t var_m30;
    uint32_t t22;
    int32_t v0;
    uint32_t v1;
    int64_t v24_0;
    int32_t v6;

    t22 = *(uint32_t *)(uintptr_t)(&g_180004000_bytes[160]);
    v24_0 = t22;
    if ((int32_t)v24_0 <= 0) {
        return 0;
    }
    *(int32_t *)(uintptr_t)(&g_180004000_bytes[160]) = (uint32_t)v24_0 - 1;
    __try {
        v0 = (uint32_t)(sub_1800019B8());
        v1 = v0;
        var_m30 = (int8_t)v1;
        __try {
            if (*(int32_t *)(uintptr_t)(&g_180004000_bytes[208]) == 2) {
                sub_180001C20();
                sub_180001948();
                sub_180001EC8(0);
                *(uint32_t *)(uintptr_t)(&g_180004000_bytes[208]) = 0;
            } else {
                sub_180001E58();
            }
        } __finally {
            /* finally handler @ 0x18000220C */
            if (AbnormalTermination()) {
                sub_180001DB8((int64_t)(uint32_t)((int32_t)(uint8_t)var_m30));
            }
        }
        sub_180001DB8((int64_t)v1);
        v6 = (uint8_t)(sub_180001E00((int64_t)(uint32_t)arg0, 0));
    } __finally {
        /* finally handler @ 0x180002234 */
        if (AbnormalTermination()) {
            sub_180001C68();
        }
    }
    sub_180001C68();
    return (int64_t)(uint32_t)((int32_t)(uint8_t)v6);
}
#undef sub_180001540
#undef sub_1800019B8
#undef sub_180001C20
#undef sub_180001948
#undef sub_180001EC8
#undef sub_180001DB8
#undef sub_180001E00
#undef sub_180001C68
#undef sub_180001E58
#undef g_180004000_bytes

static int run_238(void) {
  for (unsigned trial=0;trial<32;++trial) {
    const unsigned points[]={1,2,3,5,6};
    const uint64_t traces[]={17,1257,12357,123457,1234567};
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
          arg4!=(fault<5?~0ULL:0)||arg6!=~0ULL||(fault>1&&fault<5&&12357==12357&&arg5!=key)) {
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
