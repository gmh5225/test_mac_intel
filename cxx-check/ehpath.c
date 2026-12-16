// Public NeverSight/testbins MIT xcpt4. Extracted HighC test65, 66 and 67.
#include <stdint.h>
#ifdef LOCAL
int printf(const char*,...);int fflush(void*);
#define EXCEPTION_EXECUTE_HANDLER 1
#else
#include <stdio.h>
#include <windows.h>
#endif
static volatile uint32_t zero;
#if defined(__clang__)
#define ATTR __declspec(noinline) __attribute__((optnone))
#else
#define ATTR __declspec(noinline)
#endif

ATTR static int site_0(uint32_t delta,int mode) {
    struct frame_401530 {
        uint8_t gap0[12];
        int32_t var_m114;
        int32_t var_m110;
        uint32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        int64_t var_mF8;
        uint8_t var_mF0[16];
        uint64_t var_mE0;
        uint8_t gap48[40];
        uint32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        int32_t var_mA4;
        int32_t var_mA0;
        int32_t var_m9C;
        int32_t var_m98;
        int32_t var_m94;
        int32_t var_m90;
        uint8_t gap94[8];
        int32_t var_m84;
        uint8_t gapA0[8];
        uint32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        int32_t var_m60;
        int32_t var_m5C;
        int32_t var_m58;
        int32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint8_t var_m48[64];
        int32_t var_m8;
        uint8_t gap11C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t238;
uint32_t t74_351;
int32_t t74_352;
uint32_t t74_353;
uint32_t t74_359;
uint32_t t74_360;
int32_t t74_362;
uint32_t t74_365;
uint32_t t74_366;
uint32_t t74_372;
uint32_t t74_373;
int32_t t74_375;
uint32_t t74_377;
uint32_t t74_378;
uint32_t t74_380;
int32_t v775;
int32_t v776;
int32_t v777;
uint32_t v779;
int32_t v786;
int32_t v787;
int32_t v788;
uint32_t v790;
uint32_t v800;
int32_t v801;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m4C;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m5C;
stack_storage->var_m5C=expected;
stack_storage->var_m58=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        __asm { fwait };
                        t238 = stack_storage->var_m5C;
                    } __finally {
                        /* finally handler @ 0x4039D1 */
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        t74_351 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_352 = stack_storage->var_m5C;
                        t74_353 = *(uint32_t *)((uint32_t)t74_352);
                        *(int32_t *)((uint32_t)t74_352) = t74_353 + t74_351;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                    }
                    v775 = (int32_t)stack_storage->var_m4C;
                    __asm { fwait };
                    v776 = v775;
                    v777 = t238;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v779 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v779;
                    v776 = v779;
                    v777 = stack_storage->var_m5C;
                }

if ((uint32_t)v777!=expected) return 1;
if(mode==2) return stack_storage->var_m5C==expected+delta ? 0 : 2;
if(stack_storage->var_m4C!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        t74_359 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_360 = *(uint32_t *)((uint32_t)v777);
                        *(int32_t *)((uint32_t)v777) = t74_360 + t74_359;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A7E */
                        t74_362 = stack_storage->var_m5C;
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        t74_365 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_366 = *(uint32_t *)((uint32_t)t74_362);
                        *(int32_t *)((uint32_t)t74_362) = t74_366 + t74_365;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                    }
                    v786 = (int32_t)stack_storage->var_m4C;
                    __asm { fwait };
                    v787 = v786;
                    v788 = v777;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v790;
                    v787 = v790;
                    v788 = stack_storage->var_m5C;
                }

if(stack_storage->var_m4C!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t74_372 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_373 = *(uint32_t *)((uint32_t)v788);
                        *(int32_t *)((uint32_t)v788) = t74_373 + t74_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B17 */
                        t74_375 = stack_storage->var_m5C;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B40 */
                            t74_380 = stack_storage->var_m4C;
                            if (t74_380) {
                                stack_storage->var_m4C = t74_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        t74_377 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_378 = *(uint32_t *)((uint32_t)t74_375);
                        *(int32_t *)((uint32_t)t74_375) = t74_378 + t74_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v800 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v800;
                    v801 = v800;
                    goto L_403B66;
                }
                v801 = (int32_t)stack_storage->var_m4C;
L_403B66:
                ;

if(stack_storage->var_m4C!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m4C,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_1(uint32_t delta,int mode) {
    struct frame_401530 {
        uint8_t gap0[12];
        int32_t var_m114;
        int32_t var_m110;
        uint32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        int64_t var_mF8;
        uint8_t var_mF0[16];
        uint64_t var_mE0;
        uint8_t gap48[40];
        uint32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        int32_t var_mA4;
        int32_t var_mA0;
        int32_t var_m9C;
        int32_t var_m98;
        int32_t var_m94;
        int32_t var_m90;
        uint8_t gap94[8];
        int32_t var_m84;
        uint8_t gapA0[8];
        uint32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        int32_t var_m60;
        int32_t var_m5C;
        int32_t var_m58;
        int32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint8_t var_m48[64];
        int32_t var_m8;
        uint8_t gap11C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t238;
uint32_t t74_351;
int32_t t74_352;
uint32_t t74_353;
uint32_t t74_359;
uint32_t t74_360;
int32_t t74_362;
uint32_t t74_365;
uint32_t t74_366;
uint32_t t74_372;
uint32_t t74_373;
int32_t t74_375;
uint32_t t74_377;
uint32_t t74_378;
uint32_t t74_380;
int32_t v775;
int32_t v776;
int32_t v777;
uint32_t v779;
int32_t v786;
int32_t v787;
int32_t v788;
uint32_t v790;
uint32_t v800;
int32_t v801;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m4C;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m5C;
stack_storage->var_m5C=expected;
stack_storage->var_m58=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        __asm { fwait };
                        t238 = stack_storage->var_m5C;
                    } __finally {
                        /* finally handler @ 0x4039D1 */
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        t74_351 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_352 = stack_storage->var_m5C;
                        t74_353 = *(uint32_t *)((uint32_t)t74_352);
                        *(int32_t *)((uint32_t)t74_352) = t74_353 + t74_351;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                    }
                    v775 = (int32_t)stack_storage->var_m4C;
                    __asm { fwait };
                    v776 = v775;
                    v777 = t238;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v779 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v779;
                    v776 = v779;
                    v777 = stack_storage->var_m5C;
                }

if ((uint32_t)v777!=expected) return 1;
if(mode==2) return stack_storage->var_m5C==expected+delta ? 0 : 2;
if(stack_storage->var_m4C!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        t74_359 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_360 = *(uint32_t *)((uint32_t)v777);
                        *(int32_t *)((uint32_t)v777) = t74_360 + t74_359;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A7E */
                        t74_362 = stack_storage->var_m5C;
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        t74_365 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_366 = *(uint32_t *)((uint32_t)t74_362);
                        *(int32_t *)((uint32_t)t74_362) = t74_366 + t74_365;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                    }
                    v786 = (int32_t)stack_storage->var_m4C;
                    __asm { fwait };
                    v787 = v786;
                    v788 = v777;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v790;
                    v787 = v790;
                    v788 = stack_storage->var_m5C;
                }

if(stack_storage->var_m4C!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t74_372 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_373 = *(uint32_t *)((uint32_t)v788);
                        *(int32_t *)((uint32_t)v788) = t74_373 + t74_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B17 */
                        t74_375 = stack_storage->var_m5C;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B40 */
                            t74_380 = stack_storage->var_m4C;
                            if (t74_380) {
                                stack_storage->var_m4C = t74_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        t74_377 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_378 = *(uint32_t *)((uint32_t)t74_375);
                        *(int32_t *)((uint32_t)t74_375) = t74_378 + t74_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v800 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v800;
                    v801 = v800;
                    goto L_403B66;
                }
                v801 = (int32_t)stack_storage->var_m4C;
L_403B66:
                ;

if(stack_storage->var_m4C!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m4C,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_2(uint32_t delta,int mode) {
    struct frame_401530 {
        uint8_t gap0[12];
        int32_t var_m114;
        int32_t var_m110;
        uint32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        int64_t var_mF8;
        uint8_t var_mF0[16];
        uint64_t var_mE0;
        uint8_t gap48[40];
        uint32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        int32_t var_mA4;
        int32_t var_mA0;
        int32_t var_m9C;
        int32_t var_m98;
        int32_t var_m94;
        int32_t var_m90;
        uint8_t gap94[8];
        int32_t var_m84;
        uint8_t gapA0[8];
        uint32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        int32_t var_m60;
        int32_t var_m5C;
        int32_t var_m58;
        int32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint8_t var_m48[64];
        int32_t var_m8;
        uint8_t gap11C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t238;
uint32_t t74_351;
int32_t t74_352;
uint32_t t74_353;
uint32_t t74_359;
uint32_t t74_360;
int32_t t74_362;
uint32_t t74_365;
uint32_t t74_366;
uint32_t t74_372;
uint32_t t74_373;
int32_t t74_375;
uint32_t t74_377;
uint32_t t74_378;
uint32_t t74_380;
int32_t v775;
int32_t v776;
int32_t v777;
uint32_t v779;
int32_t v786;
int32_t v787;
int32_t v788;
uint32_t v790;
uint32_t v800;
int32_t v801;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m4C;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m5C;
stack_storage->var_m5C=expected;
stack_storage->var_m58=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        __asm { fwait };
                        t238 = stack_storage->var_m5C;
                    } __finally {
                        /* finally handler @ 0x4039D1 */
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        t74_351 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_352 = stack_storage->var_m5C;
                        t74_353 = *(uint32_t *)((uint32_t)t74_352);
                        *(int32_t *)((uint32_t)t74_352) = t74_353 + t74_351;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                    }
                    v775 = (int32_t)stack_storage->var_m4C;
                    __asm { fwait };
                    v776 = v775;
                    v777 = t238;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v779 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v779;
                    v776 = v779;
                    v777 = stack_storage->var_m5C;
                }

if ((uint32_t)v777!=expected) return 1;
if(mode==2) return stack_storage->var_m5C==expected+delta ? 0 : 2;
if(stack_storage->var_m4C!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        t74_359 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_360 = *(uint32_t *)((uint32_t)v777);
                        *(int32_t *)((uint32_t)v777) = t74_360 + t74_359;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A7E */
                        t74_362 = stack_storage->var_m5C;
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        t74_365 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_366 = *(uint32_t *)((uint32_t)t74_362);
                        *(int32_t *)((uint32_t)t74_362) = t74_366 + t74_365;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                    }
                    v786 = (int32_t)stack_storage->var_m4C;
                    __asm { fwait };
                    v787 = v786;
                    v788 = v777;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v790;
                    v787 = v790;
                    v788 = stack_storage->var_m5C;
                }

if(stack_storage->var_m4C!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t74_372 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_373 = *(uint32_t *)((uint32_t)v788);
                        *(int32_t *)((uint32_t)v788) = t74_373 + t74_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B17 */
                        t74_375 = stack_storage->var_m5C;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B40 */
                            t74_380 = stack_storage->var_m4C;
                            if (t74_380) {
                                stack_storage->var_m4C = t74_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        t74_377 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_378 = *(uint32_t *)((uint32_t)t74_375);
                        *(int32_t *)((uint32_t)t74_375) = t74_378 + t74_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v800 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v800;
                    v801 = v800;
                    goto L_403B66;
                }
                v801 = (int32_t)stack_storage->var_m4C;
L_403B66:
                ;

if(stack_storage->var_m4C!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m4C,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_3(uint32_t delta,int mode) {
    struct frame_401530 {
        uint8_t gap0[12];
        int32_t var_m114;
        int32_t var_m110;
        uint32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        int64_t var_mF8;
        uint8_t var_mF0[16];
        uint64_t var_mE0;
        uint8_t gap48[40];
        uint32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        int32_t var_mA4;
        int32_t var_mA0;
        int32_t var_m9C;
        int32_t var_m98;
        int32_t var_m94;
        int32_t var_m90;
        uint8_t gap94[8];
        int32_t var_m84;
        uint8_t gapA0[8];
        uint32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        int32_t var_m60;
        int32_t var_m5C;
        int32_t var_m58;
        int32_t var_m54;
        uint32_t var_m50;
        uint32_t var_m4C;
        uint8_t var_m48[64];
        int32_t var_m8;
        uint8_t gap11C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t238;
uint32_t t74_351;
int32_t t74_352;
uint32_t t74_353;
uint32_t t74_359;
uint32_t t74_360;
int32_t t74_362;
uint32_t t74_365;
uint32_t t74_366;
uint32_t t74_372;
uint32_t t74_373;
int32_t t74_375;
uint32_t t74_377;
uint32_t t74_378;
uint32_t t74_380;
int32_t v775;
int32_t v776;
int32_t v777;
uint32_t v779;
int32_t v786;
int32_t v787;
int32_t v788;
uint32_t v790;
uint32_t v800;
int32_t v801;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m4C;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m5C;
stack_storage->var_m5C=expected;
stack_storage->var_m58=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        __asm { fwait };
                        t238 = stack_storage->var_m5C;
                    } __finally {
                        /* finally handler @ 0x4039D1 */
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        t74_351 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_352 = stack_storage->var_m5C;
                        t74_353 = *(uint32_t *)((uint32_t)t74_352);
                        *(int32_t *)((uint32_t)t74_352) = t74_353 + t74_351;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                    }
                    v775 = (int32_t)stack_storage->var_m4C;
                    __asm { fwait };
                    v776 = v775;
                    v777 = t238;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v779 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v779;
                    v776 = v779;
                    v777 = stack_storage->var_m5C;
                }

if ((uint32_t)v777!=expected) return 1;
if(mode==2) return stack_storage->var_m5C==expected+delta ? 0 : 2;
if(stack_storage->var_m4C!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m4C = 1;
                        t74_359 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_360 = *(uint32_t *)((uint32_t)v777);
                        *(int32_t *)((uint32_t)v777) = t74_360 + t74_359;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A7E */
                        t74_362 = stack_storage->var_m5C;
                        stack_storage->var_m4C = stack_storage->var_m4C + 3;
                        t74_365 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_366 = *(uint32_t *)((uint32_t)t74_362);
                        *(int32_t *)((uint32_t)t74_362) = t74_366 + t74_365;
                        stack_storage->var_m4C = stack_storage->var_m4C + 0xD;
                    }
                    v786 = (int32_t)stack_storage->var_m4C;
                    __asm { fwait };
                    v787 = v786;
                    v788 = v777;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage->var_m4C + 6;
                    stack_storage->var_m4C = v790;
                    v787 = v790;
                    v788 = stack_storage->var_m5C;
                }

if(stack_storage->var_m4C!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t74_372 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_373 = *(uint32_t *)((uint32_t)v788);
                        *(int32_t *)((uint32_t)v788) = t74_373 + t74_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B17 */
                        t74_375 = stack_storage->var_m5C;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B40 */
                            t74_380 = stack_storage->var_m4C;
                            if (t74_380) {
                                stack_storage->var_m4C = t74_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        t74_377 = *(uint32_t *)((uint32_t)(stack_storage->var_m58));
                        t74_378 = *(uint32_t *)((uint32_t)t74_375);
                        *(int32_t *)((uint32_t)t74_375) = t74_378 + t74_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v800 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v800;
                    v801 = v800;
                    goto L_403B66;
                }
                v801 = (int32_t)stack_storage->var_m4C;
L_403B66:
                ;

if(stack_storage->var_m4C!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m4C,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_4(uint32_t delta,int mode) {
    struct frame_4014B0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        uint32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014B0) + 15];
    struct frame_4014B0 *const stack_storage = (struct frame_4014B0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014B0 __neverd_frame;
    struct frame_4014B0 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_348;
int32_t t57_349;
uint32_t t57_350;
uint32_t t57_356;
uint32_t t57_357;
int32_t t57_359;
uint32_t t57_362;
uint32_t t57_363;
uint32_t t57_369;
uint32_t t57_370;
int32_t t57_372;
uint32_t t57_374;
uint32_t t57_375;
uint32_t t57_377;
int32_t v769;
int32_t v770;
int32_t v771;
uint32_t v773;
int32_t v780;
int32_t v781;
int32_t v782;
uint32_t v784;
uint32_t v794;
int32_t v795;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4038D1 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_348 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_349 = stack_storage->var_m18;
                        t57_350 = *(uint32_t *)((uint32_t)t57_349);
                        *(int32_t *)((uint32_t)t57_349) = t57_350 + t57_348;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v769 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v770 = v769;
                    v771 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v773 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v773;
                    v770 = v773;
                    v771 = stack_storage->var_m18;
                }

if ((uint32_t)v771!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_356 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_357 = *(uint32_t *)((uint32_t)v771);
                        *(int32_t *)((uint32_t)v771) = t57_357 + t57_356;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40397E */
                        t57_359 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_362 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_363 = *(uint32_t *)((uint32_t)t57_359);
                        *(int32_t *)((uint32_t)t57_359) = t57_363 + t57_362;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v780 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v781 = v780;
                    v782 = v771;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v784 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v784;
                    v781 = v784;
                    v782 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_369 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_370 = *(uint32_t *)((uint32_t)v782);
                        *(int32_t *)((uint32_t)v782) = t57_370 + t57_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A17 */
                        t57_372 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A40 */
                            t57_377 = stack_storage->var_m8;
                            if (t57_377) {
                                stack_storage->var_m8 = t57_377 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_374 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_375 = *(uint32_t *)((uint32_t)t57_372);
                        *(int32_t *)((uint32_t)t57_372) = t57_375 + t57_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v794 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v794;
                    v795 = v794;
                    goto L_403A66;
                }
                v795 = (int32_t)stack_storage->var_m8;
L_403A66:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_5(uint32_t delta,int mode) {
    struct frame_4014B0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        uint32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014B0) + 15];
    struct frame_4014B0 *const stack_storage = (struct frame_4014B0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014B0 __neverd_frame;
    struct frame_4014B0 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_348;
int32_t t57_349;
uint32_t t57_350;
uint32_t t57_356;
uint32_t t57_357;
int32_t t57_359;
uint32_t t57_362;
uint32_t t57_363;
uint32_t t57_369;
uint32_t t57_370;
int32_t t57_372;
uint32_t t57_374;
uint32_t t57_375;
uint32_t t57_377;
int32_t v769;
int32_t v770;
int32_t v771;
uint32_t v773;
int32_t v780;
int32_t v781;
int32_t v782;
uint32_t v784;
uint32_t v794;
int32_t v795;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4038D1 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_348 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_349 = stack_storage->var_m18;
                        t57_350 = *(uint32_t *)((uint32_t)t57_349);
                        *(int32_t *)((uint32_t)t57_349) = t57_350 + t57_348;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v769 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v770 = v769;
                    v771 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v773 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v773;
                    v770 = v773;
                    v771 = stack_storage->var_m18;
                }

if ((uint32_t)v771!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_356 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_357 = *(uint32_t *)((uint32_t)v771);
                        *(int32_t *)((uint32_t)v771) = t57_357 + t57_356;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40397E */
                        t57_359 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_362 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_363 = *(uint32_t *)((uint32_t)t57_359);
                        *(int32_t *)((uint32_t)t57_359) = t57_363 + t57_362;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v780 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v781 = v780;
                    v782 = v771;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v784 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v784;
                    v781 = v784;
                    v782 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_369 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_370 = *(uint32_t *)((uint32_t)v782);
                        *(int32_t *)((uint32_t)v782) = t57_370 + t57_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A17 */
                        t57_372 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A40 */
                            t57_377 = stack_storage->var_m8;
                            if (t57_377) {
                                stack_storage->var_m8 = t57_377 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_374 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_375 = *(uint32_t *)((uint32_t)t57_372);
                        *(int32_t *)((uint32_t)t57_372) = t57_375 + t57_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v794 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v794;
                    v795 = v794;
                    goto L_403A66;
                }
                v795 = (int32_t)stack_storage->var_m8;
L_403A66:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_6(uint32_t delta,int mode) {
    struct frame_4014B0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        uint32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014B0) + 15];
    struct frame_4014B0 *const stack_storage = (struct frame_4014B0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014B0 __neverd_frame;
    struct frame_4014B0 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_348;
int32_t t57_349;
uint32_t t57_350;
uint32_t t57_356;
uint32_t t57_357;
int32_t t57_359;
uint32_t t57_362;
uint32_t t57_363;
uint32_t t57_369;
uint32_t t57_370;
int32_t t57_372;
uint32_t t57_374;
uint32_t t57_375;
uint32_t t57_377;
int32_t v769;
int32_t v770;
int32_t v771;
uint32_t v773;
int32_t v780;
int32_t v781;
int32_t v782;
uint32_t v784;
uint32_t v794;
int32_t v795;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4038D1 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_348 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_349 = stack_storage->var_m18;
                        t57_350 = *(uint32_t *)((uint32_t)t57_349);
                        *(int32_t *)((uint32_t)t57_349) = t57_350 + t57_348;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v769 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v770 = v769;
                    v771 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v773 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v773;
                    v770 = v773;
                    v771 = stack_storage->var_m18;
                }

if ((uint32_t)v771!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_356 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_357 = *(uint32_t *)((uint32_t)v771);
                        *(int32_t *)((uint32_t)v771) = t57_357 + t57_356;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40397E */
                        t57_359 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_362 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_363 = *(uint32_t *)((uint32_t)t57_359);
                        *(int32_t *)((uint32_t)t57_359) = t57_363 + t57_362;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v780 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v781 = v780;
                    v782 = v771;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v784 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v784;
                    v781 = v784;
                    v782 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_369 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_370 = *(uint32_t *)((uint32_t)v782);
                        *(int32_t *)((uint32_t)v782) = t57_370 + t57_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A17 */
                        t57_372 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A40 */
                            t57_377 = stack_storage->var_m8;
                            if (t57_377) {
                                stack_storage->var_m8 = t57_377 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_374 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_375 = *(uint32_t *)((uint32_t)t57_372);
                        *(int32_t *)((uint32_t)t57_372) = t57_375 + t57_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v794 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v794;
                    v795 = v794;
                    goto L_403A66;
                }
                v795 = (int32_t)stack_storage->var_m8;
L_403A66:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_7(uint32_t delta,int mode) {
    struct frame_4014B0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        uint32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014B0) + 15];
    struct frame_4014B0 *const stack_storage = (struct frame_4014B0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014B0 __neverd_frame;
    struct frame_4014B0 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_348;
int32_t t57_349;
uint32_t t57_350;
uint32_t t57_356;
uint32_t t57_357;
int32_t t57_359;
uint32_t t57_362;
uint32_t t57_363;
uint32_t t57_369;
uint32_t t57_370;
int32_t t57_372;
uint32_t t57_374;
uint32_t t57_375;
uint32_t t57_377;
int32_t v769;
int32_t v770;
int32_t v771;
uint32_t v773;
int32_t v780;
int32_t v781;
int32_t v782;
uint32_t v784;
uint32_t v794;
int32_t v795;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4038D1 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_348 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_349 = stack_storage->var_m18;
                        t57_350 = *(uint32_t *)((uint32_t)t57_349);
                        *(int32_t *)((uint32_t)t57_349) = t57_350 + t57_348;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v769 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v770 = v769;
                    v771 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v773 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v773;
                    v770 = v773;
                    v771 = stack_storage->var_m18;
                }

if ((uint32_t)v771!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_356 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_357 = *(uint32_t *)((uint32_t)v771);
                        *(int32_t *)((uint32_t)v771) = t57_357 + t57_356;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40397E */
                        t57_359 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_362 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_363 = *(uint32_t *)((uint32_t)t57_359);
                        *(int32_t *)((uint32_t)t57_359) = t57_363 + t57_362;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v780 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v781 = v780;
                    v782 = v771;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v784 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v784;
                    v781 = v784;
                    v782 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_369 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_370 = *(uint32_t *)((uint32_t)v782);
                        *(int32_t *)((uint32_t)v782) = t57_370 + t57_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A17 */
                        t57_372 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A40 */
                            t57_377 = stack_storage->var_m8;
                            if (t57_377) {
                                stack_storage->var_m8 = t57_377 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_374 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_375 = *(uint32_t *)((uint32_t)t57_372);
                        *(int32_t *)((uint32_t)t57_372) = t57_375 + t57_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v794 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v794;
                    v795 = v794;
                    goto L_403A66;
                }
                v795 = (int32_t)stack_storage->var_m8;
L_403A66:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_8(uint32_t delta,int mode) {
    struct frame_401530 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[16];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_351;
int32_t t57_352;
uint32_t t57_353;
uint32_t t57_359;
uint32_t t57_360;
int32_t t57_362;
uint32_t t57_365;
uint32_t t57_366;
uint32_t t57_372;
uint32_t t57_373;
int32_t t57_375;
uint32_t t57_377;
uint32_t t57_378;
uint32_t t57_380;
int32_t v773;
int32_t v774;
int32_t v775;
uint32_t v777;
int32_t v784;
int32_t v785;
int32_t v786;
uint32_t v788;
uint32_t v798;
int32_t v799;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4039C5 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_351 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_352 = stack_storage->var_m18;
                        t57_353 = *(uint32_t *)((uint32_t)t57_352);
                        *(int32_t *)((uint32_t)t57_352) = t57_353 + t57_351;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v773 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v774 = v773;
                    v775 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v777 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v777;
                    v774 = v777;
                    v775 = stack_storage->var_m18;
                }

if ((uint32_t)v775!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_359 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_360 = *(uint32_t *)((uint32_t)v775);
                        *(int32_t *)((uint32_t)v775) = t57_360 + t57_359;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A72 */
                        t57_362 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_365 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_366 = *(uint32_t *)((uint32_t)t57_362);
                        *(int32_t *)((uint32_t)t57_362) = t57_366 + t57_365;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v784 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v785 = v784;
                    v786 = v775;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v788 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v788;
                    v785 = v788;
                    v786 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_372 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_373 = *(uint32_t *)((uint32_t)v786);
                        *(int32_t *)((uint32_t)v786) = t57_373 + t57_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B0B */
                        t57_375 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B34 */
                            t57_380 = stack_storage->var_m8;
                            if (t57_380) {
                                stack_storage->var_m8 = t57_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_377 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_378 = *(uint32_t *)((uint32_t)t57_375);
                        *(int32_t *)((uint32_t)t57_375) = t57_378 + t57_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v798 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v798;
                    v799 = v798;
                    goto L_403B5A;
                }
                v799 = (int32_t)stack_storage->var_m8;
L_403B5A:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_9(uint32_t delta,int mode) {
    struct frame_401530 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[16];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_351;
int32_t t57_352;
uint32_t t57_353;
uint32_t t57_359;
uint32_t t57_360;
int32_t t57_362;
uint32_t t57_365;
uint32_t t57_366;
uint32_t t57_372;
uint32_t t57_373;
int32_t t57_375;
uint32_t t57_377;
uint32_t t57_378;
uint32_t t57_380;
int32_t v773;
int32_t v774;
int32_t v775;
uint32_t v777;
int32_t v784;
int32_t v785;
int32_t v786;
uint32_t v788;
uint32_t v798;
int32_t v799;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4039C5 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_351 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_352 = stack_storage->var_m18;
                        t57_353 = *(uint32_t *)((uint32_t)t57_352);
                        *(int32_t *)((uint32_t)t57_352) = t57_353 + t57_351;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v773 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v774 = v773;
                    v775 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v777 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v777;
                    v774 = v777;
                    v775 = stack_storage->var_m18;
                }

if ((uint32_t)v775!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_359 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_360 = *(uint32_t *)((uint32_t)v775);
                        *(int32_t *)((uint32_t)v775) = t57_360 + t57_359;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A72 */
                        t57_362 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_365 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_366 = *(uint32_t *)((uint32_t)t57_362);
                        *(int32_t *)((uint32_t)t57_362) = t57_366 + t57_365;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v784 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v785 = v784;
                    v786 = v775;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v788 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v788;
                    v785 = v788;
                    v786 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_372 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_373 = *(uint32_t *)((uint32_t)v786);
                        *(int32_t *)((uint32_t)v786) = t57_373 + t57_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B0B */
                        t57_375 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B34 */
                            t57_380 = stack_storage->var_m8;
                            if (t57_380) {
                                stack_storage->var_m8 = t57_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_377 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_378 = *(uint32_t *)((uint32_t)t57_375);
                        *(int32_t *)((uint32_t)t57_375) = t57_378 + t57_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v798 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v798;
                    v799 = v798;
                    goto L_403B5A;
                }
                v799 = (int32_t)stack_storage->var_m8;
L_403B5A:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_10(uint32_t delta,int mode) {
    struct frame_401530 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[16];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_351;
int32_t t57_352;
uint32_t t57_353;
uint32_t t57_359;
uint32_t t57_360;
int32_t t57_362;
uint32_t t57_365;
uint32_t t57_366;
uint32_t t57_372;
uint32_t t57_373;
int32_t t57_375;
uint32_t t57_377;
uint32_t t57_378;
uint32_t t57_380;
int32_t v773;
int32_t v774;
int32_t v775;
uint32_t v777;
int32_t v784;
int32_t v785;
int32_t v786;
uint32_t v788;
uint32_t v798;
int32_t v799;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4039C5 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_351 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_352 = stack_storage->var_m18;
                        t57_353 = *(uint32_t *)((uint32_t)t57_352);
                        *(int32_t *)((uint32_t)t57_352) = t57_353 + t57_351;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v773 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v774 = v773;
                    v775 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v777 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v777;
                    v774 = v777;
                    v775 = stack_storage->var_m18;
                }

if ((uint32_t)v775!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_359 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_360 = *(uint32_t *)((uint32_t)v775);
                        *(int32_t *)((uint32_t)v775) = t57_360 + t57_359;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A72 */
                        t57_362 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_365 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_366 = *(uint32_t *)((uint32_t)t57_362);
                        *(int32_t *)((uint32_t)t57_362) = t57_366 + t57_365;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v784 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v785 = v784;
                    v786 = v775;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v788 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v788;
                    v785 = v788;
                    v786 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_372 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_373 = *(uint32_t *)((uint32_t)v786);
                        *(int32_t *)((uint32_t)v786) = t57_373 + t57_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B0B */
                        t57_375 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B34 */
                            t57_380 = stack_storage->var_m8;
                            if (t57_380) {
                                stack_storage->var_m8 = t57_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_377 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_378 = *(uint32_t *)((uint32_t)t57_375);
                        *(int32_t *)((uint32_t)t57_375) = t57_378 + t57_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v798 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v798;
                    v799 = v798;
                    goto L_403B5A;
                }
                v799 = (int32_t)stack_storage->var_m8;
L_403B5A:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_11(uint32_t delta,int mode) {
    struct frame_401530 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[16];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_351;
int32_t t57_352;
uint32_t t57_353;
uint32_t t57_359;
uint32_t t57_360;
int32_t t57_362;
uint32_t t57_365;
uint32_t t57_366;
uint32_t t57_372;
uint32_t t57_373;
int32_t t57_375;
uint32_t t57_377;
uint32_t t57_378;
uint32_t t57_380;
int32_t v773;
int32_t v774;
int32_t v775;
uint32_t v777;
int32_t v784;
int32_t v785;
int32_t v786;
uint32_t v788;
uint32_t v798;
int32_t v799;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4039C5 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_351 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_352 = stack_storage->var_m18;
                        t57_353 = *(uint32_t *)((uint32_t)t57_352);
                        *(int32_t *)((uint32_t)t57_352) = t57_353 + t57_351;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v773 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v774 = v773;
                    v775 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v777 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v777;
                    v774 = v777;
                    v775 = stack_storage->var_m18;
                }

if ((uint32_t)v775!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_359 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_360 = *(uint32_t *)((uint32_t)v775);
                        *(int32_t *)((uint32_t)v775) = t57_360 + t57_359;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A72 */
                        t57_362 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_365 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_366 = *(uint32_t *)((uint32_t)t57_362);
                        *(int32_t *)((uint32_t)t57_362) = t57_366 + t57_365;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v784 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v785 = v784;
                    v786 = v775;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v788 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v788;
                    v785 = v788;
                    v786 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_372 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_373 = *(uint32_t *)((uint32_t)v786);
                        *(int32_t *)((uint32_t)v786) = t57_373 + t57_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B0B */
                        t57_375 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B34 */
                            t57_380 = stack_storage->var_m8;
                            if (t57_380) {
                                stack_storage->var_m8 = t57_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_377 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_378 = *(uint32_t *)((uint32_t)t57_375);
                        *(int32_t *)((uint32_t)t57_375) = t57_378 + t57_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v798 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v798;
                    v799 = v798;
                    goto L_403B5A;
                }
                v799 = (int32_t)stack_storage->var_m8;
L_403B5A:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_12(uint32_t delta,int mode) {
    struct frame_4014C0 {
        uint8_t gap0[8];
        int32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        int32_t var_mF0;
        uint8_t var_mEC[8];
        uint8_t var_mE4[12];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
int32_t t220;
uint32_t t56_348;
int32_t t56_349;
uint32_t t56_350;
uint32_t t56_356;
uint32_t t56_357;
int32_t t56_359;
uint32_t t56_362;
uint32_t t56_363;
uint32_t t56_369;
uint32_t t56_370;
int32_t t56_372;
uint32_t t56_374;
uint32_t t56_375;
uint32_t t56_377;
int32_t v767;
int32_t v768;
int32_t v769;
uint32_t v771;
int32_t v778;
int32_t v779;
int32_t v780;
uint32_t v782;
uint32_t v792;
int32_t v793;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t220 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4038DE */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t56_348 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_349 = stack_storage->var_m18;
                        t56_350 = *(uint32_t *)((uint32_t)t56_349);
                        *(int32_t *)((uint32_t)t56_349) = t56_350 + t56_348;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v767 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v768 = v767;
                    v769 = t220;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v771 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v771;
                    v768 = v771;
                    v769 = stack_storage->var_m18;
                }

if ((uint32_t)v769!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t56_356 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_357 = *(uint32_t *)((uint32_t)v769);
                        *(int32_t *)((uint32_t)v769) = t56_357 + t56_356;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40398B */
                        t56_359 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t56_362 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_363 = *(uint32_t *)((uint32_t)t56_359);
                        *(int32_t *)((uint32_t)t56_359) = t56_363 + t56_362;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v778 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v779 = v778;
                    v780 = v769;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v782 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v782;
                    v779 = v782;
                    v780 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t56_369 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_370 = *(uint32_t *)((uint32_t)v780);
                        *(int32_t *)((uint32_t)v780) = t56_370 + t56_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A24 */
                        t56_372 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A4D */
                            t56_377 = stack_storage->var_m8;
                            if (t56_377) {
                                stack_storage->var_m8 = t56_377 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t56_374 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_375 = *(uint32_t *)((uint32_t)t56_372);
                        *(int32_t *)((uint32_t)t56_372) = t56_375 + t56_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v792 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v792;
                    v793 = v792;
                    goto L_403A73;
                }
                v793 = (int32_t)stack_storage->var_m8;
L_403A73:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_13(uint32_t delta,int mode) {
    struct frame_4014C0 {
        uint8_t gap0[8];
        int32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        int32_t var_mF0;
        uint8_t var_mEC[8];
        uint8_t var_mE4[12];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
int32_t t220;
uint32_t t56_348;
int32_t t56_349;
uint32_t t56_350;
uint32_t t56_356;
uint32_t t56_357;
int32_t t56_359;
uint32_t t56_362;
uint32_t t56_363;
uint32_t t56_369;
uint32_t t56_370;
int32_t t56_372;
uint32_t t56_374;
uint32_t t56_375;
uint32_t t56_377;
int32_t v767;
int32_t v768;
int32_t v769;
uint32_t v771;
int32_t v778;
int32_t v779;
int32_t v780;
uint32_t v782;
uint32_t v792;
int32_t v793;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t220 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4038DE */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t56_348 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_349 = stack_storage->var_m18;
                        t56_350 = *(uint32_t *)((uint32_t)t56_349);
                        *(int32_t *)((uint32_t)t56_349) = t56_350 + t56_348;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v767 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v768 = v767;
                    v769 = t220;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v771 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v771;
                    v768 = v771;
                    v769 = stack_storage->var_m18;
                }

if ((uint32_t)v769!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t56_356 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_357 = *(uint32_t *)((uint32_t)v769);
                        *(int32_t *)((uint32_t)v769) = t56_357 + t56_356;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40398B */
                        t56_359 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t56_362 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_363 = *(uint32_t *)((uint32_t)t56_359);
                        *(int32_t *)((uint32_t)t56_359) = t56_363 + t56_362;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v778 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v779 = v778;
                    v780 = v769;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v782 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v782;
                    v779 = v782;
                    v780 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t56_369 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_370 = *(uint32_t *)((uint32_t)v780);
                        *(int32_t *)((uint32_t)v780) = t56_370 + t56_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A24 */
                        t56_372 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A4D */
                            t56_377 = stack_storage->var_m8;
                            if (t56_377) {
                                stack_storage->var_m8 = t56_377 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t56_374 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_375 = *(uint32_t *)((uint32_t)t56_372);
                        *(int32_t *)((uint32_t)t56_372) = t56_375 + t56_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v792 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v792;
                    v793 = v792;
                    goto L_403A73;
                }
                v793 = (int32_t)stack_storage->var_m8;
L_403A73:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_14(uint32_t delta,int mode) {
    struct frame_4014C0 {
        uint8_t gap0[8];
        int32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        int32_t var_mF0;
        uint8_t var_mEC[8];
        uint8_t var_mE4[12];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
int32_t t220;
uint32_t t56_348;
int32_t t56_349;
uint32_t t56_350;
uint32_t t56_356;
uint32_t t56_357;
int32_t t56_359;
uint32_t t56_362;
uint32_t t56_363;
uint32_t t56_369;
uint32_t t56_370;
int32_t t56_372;
uint32_t t56_374;
uint32_t t56_375;
uint32_t t56_377;
int32_t v767;
int32_t v768;
int32_t v769;
uint32_t v771;
int32_t v778;
int32_t v779;
int32_t v780;
uint32_t v782;
uint32_t v792;
int32_t v793;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t220 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4038DE */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t56_348 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_349 = stack_storage->var_m18;
                        t56_350 = *(uint32_t *)((uint32_t)t56_349);
                        *(int32_t *)((uint32_t)t56_349) = t56_350 + t56_348;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v767 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v768 = v767;
                    v769 = t220;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v771 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v771;
                    v768 = v771;
                    v769 = stack_storage->var_m18;
                }

if ((uint32_t)v769!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t56_356 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_357 = *(uint32_t *)((uint32_t)v769);
                        *(int32_t *)((uint32_t)v769) = t56_357 + t56_356;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40398B */
                        t56_359 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t56_362 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_363 = *(uint32_t *)((uint32_t)t56_359);
                        *(int32_t *)((uint32_t)t56_359) = t56_363 + t56_362;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v778 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v779 = v778;
                    v780 = v769;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v782 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v782;
                    v779 = v782;
                    v780 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t56_369 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_370 = *(uint32_t *)((uint32_t)v780);
                        *(int32_t *)((uint32_t)v780) = t56_370 + t56_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A24 */
                        t56_372 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A4D */
                            t56_377 = stack_storage->var_m8;
                            if (t56_377) {
                                stack_storage->var_m8 = t56_377 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t56_374 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_375 = *(uint32_t *)((uint32_t)t56_372);
                        *(int32_t *)((uint32_t)t56_372) = t56_375 + t56_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v792 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v792;
                    v793 = v792;
                    goto L_403A73;
                }
                v793 = (int32_t)stack_storage->var_m8;
L_403A73:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_15(uint32_t delta,int mode) {
    struct frame_4014C0 {
        uint8_t gap0[8];
        int32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        int32_t var_mFC;
        uint32_t var_mF8;
        uint32_t var_mF4;
        int32_t var_mF0;
        uint8_t var_mEC[8];
        uint8_t var_mE4[12];
        uint8_t var_mD8[64];
        uint64_t var_m98;
        uint8_t gap80[12];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[36];
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        int32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
int32_t t220;
uint32_t t56_348;
int32_t t56_349;
uint32_t t56_350;
uint32_t t56_356;
uint32_t t56_357;
int32_t t56_359;
uint32_t t56_362;
uint32_t t56_363;
uint32_t t56_369;
uint32_t t56_370;
int32_t t56_372;
uint32_t t56_374;
uint32_t t56_375;
uint32_t t56_377;
int32_t v767;
int32_t v768;
int32_t v769;
uint32_t v771;
int32_t v778;
int32_t v779;
int32_t v780;
uint32_t v782;
uint32_t v792;
int32_t v793;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t220 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4038DE */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t56_348 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_349 = stack_storage->var_m18;
                        t56_350 = *(uint32_t *)((uint32_t)t56_349);
                        *(int32_t *)((uint32_t)t56_349) = t56_350 + t56_348;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v767 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v768 = v767;
                    v769 = t220;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v771 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v771;
                    v768 = v771;
                    v769 = stack_storage->var_m18;
                }

if ((uint32_t)v769!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t56_356 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_357 = *(uint32_t *)((uint32_t)v769);
                        *(int32_t *)((uint32_t)v769) = t56_357 + t56_356;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40398B */
                        t56_359 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t56_362 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_363 = *(uint32_t *)((uint32_t)t56_359);
                        *(int32_t *)((uint32_t)t56_359) = t56_363 + t56_362;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v778 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v779 = v778;
                    v780 = v769;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v782 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v782;
                    v779 = v782;
                    v780 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t56_369 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_370 = *(uint32_t *)((uint32_t)v780);
                        *(int32_t *)((uint32_t)v780) = t56_370 + t56_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A24 */
                        t56_372 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A4D */
                            t56_377 = stack_storage->var_m8;
                            if (t56_377) {
                                stack_storage->var_m8 = t56_377 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t56_374 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t56_375 = *(uint32_t *)((uint32_t)t56_372);
                        *(int32_t *)((uint32_t)t56_372) = t56_375 + t56_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v792 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v792;
                    v793 = v792;
                    goto L_403A73;
                }
                v793 = (int32_t)stack_storage->var_m8;
L_403A73:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_16(uint32_t delta,int mode) {
    struct frame_401530 {
        int32_t var_m110;
        int32_t var_m10C;
        uint32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        int32_t var_mF8;
        uint8_t var_mF4[8];
        uint8_t var_mEC[16];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t223;
uint32_t t58_350;
int32_t t58_351;
uint32_t t58_352;
uint32_t t58_358;
uint32_t t58_359;
int32_t t58_361;
uint32_t t58_364;
uint32_t t58_365;
uint32_t t58_371;
uint32_t t58_372;
int32_t t58_374;
uint32_t t58_376;
uint32_t t58_377;
uint32_t t58_379;
int32_t v771;
int32_t v772;
int32_t v773;
uint32_t v775;
int32_t v782;
int32_t v783;
int32_t v784;
uint32_t v786;
uint32_t v796;
int32_t v797;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t223 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4039F7 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t58_350 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_351 = stack_storage->var_m18;
                        t58_352 = *(uint32_t *)((uint32_t)t58_351);
                        *(int32_t *)((uint32_t)t58_351) = t58_352 + t58_350;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v771 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v772 = v771;
                    v773 = t223;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v775 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v775;
                    v772 = v775;
                    v773 = stack_storage->var_m18;
                }

if ((uint32_t)v773!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t58_358 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_359 = *(uint32_t *)((uint32_t)v773);
                        *(int32_t *)((uint32_t)v773) = t58_359 + t58_358;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AA4 */
                        t58_361 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t58_364 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_365 = *(uint32_t *)((uint32_t)t58_361);
                        *(int32_t *)((uint32_t)t58_361) = t58_365 + t58_364;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v782 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v783 = v782;
                    v784 = v773;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v786 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v786;
                    v783 = v786;
                    v784 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t58_371 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_372 = *(uint32_t *)((uint32_t)v784);
                        *(int32_t *)((uint32_t)v784) = t58_372 + t58_371;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B3D */
                        t58_374 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B66 */
                            t58_379 = stack_storage->var_m8;
                            if (t58_379) {
                                stack_storage->var_m8 = t58_379 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t58_376 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_377 = *(uint32_t *)((uint32_t)t58_374);
                        *(int32_t *)((uint32_t)t58_374) = t58_377 + t58_376;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v796 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v796;
                    v797 = v796;
                    goto L_403B8C;
                }
                v797 = (int32_t)stack_storage->var_m8;
L_403B8C:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_17(uint32_t delta,int mode) {
    struct frame_401530 {
        int32_t var_m110;
        int32_t var_m10C;
        uint32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        int32_t var_mF8;
        uint8_t var_mF4[8];
        uint8_t var_mEC[16];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t223;
uint32_t t58_350;
int32_t t58_351;
uint32_t t58_352;
uint32_t t58_358;
uint32_t t58_359;
int32_t t58_361;
uint32_t t58_364;
uint32_t t58_365;
uint32_t t58_371;
uint32_t t58_372;
int32_t t58_374;
uint32_t t58_376;
uint32_t t58_377;
uint32_t t58_379;
int32_t v771;
int32_t v772;
int32_t v773;
uint32_t v775;
int32_t v782;
int32_t v783;
int32_t v784;
uint32_t v786;
uint32_t v796;
int32_t v797;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t223 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4039F7 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t58_350 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_351 = stack_storage->var_m18;
                        t58_352 = *(uint32_t *)((uint32_t)t58_351);
                        *(int32_t *)((uint32_t)t58_351) = t58_352 + t58_350;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v771 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v772 = v771;
                    v773 = t223;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v775 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v775;
                    v772 = v775;
                    v773 = stack_storage->var_m18;
                }

if ((uint32_t)v773!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t58_358 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_359 = *(uint32_t *)((uint32_t)v773);
                        *(int32_t *)((uint32_t)v773) = t58_359 + t58_358;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AA4 */
                        t58_361 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t58_364 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_365 = *(uint32_t *)((uint32_t)t58_361);
                        *(int32_t *)((uint32_t)t58_361) = t58_365 + t58_364;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v782 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v783 = v782;
                    v784 = v773;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v786 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v786;
                    v783 = v786;
                    v784 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t58_371 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_372 = *(uint32_t *)((uint32_t)v784);
                        *(int32_t *)((uint32_t)v784) = t58_372 + t58_371;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B3D */
                        t58_374 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B66 */
                            t58_379 = stack_storage->var_m8;
                            if (t58_379) {
                                stack_storage->var_m8 = t58_379 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t58_376 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_377 = *(uint32_t *)((uint32_t)t58_374);
                        *(int32_t *)((uint32_t)t58_374) = t58_377 + t58_376;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v796 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v796;
                    v797 = v796;
                    goto L_403B8C;
                }
                v797 = (int32_t)stack_storage->var_m8;
L_403B8C:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_18(uint32_t delta,int mode) {
    struct frame_401530 {
        int32_t var_m110;
        int32_t var_m10C;
        uint32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        int32_t var_mF8;
        uint8_t var_mF4[8];
        uint8_t var_mEC[16];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t223;
uint32_t t58_350;
int32_t t58_351;
uint32_t t58_352;
uint32_t t58_358;
uint32_t t58_359;
int32_t t58_361;
uint32_t t58_364;
uint32_t t58_365;
uint32_t t58_371;
uint32_t t58_372;
int32_t t58_374;
uint32_t t58_376;
uint32_t t58_377;
uint32_t t58_379;
int32_t v771;
int32_t v772;
int32_t v773;
uint32_t v775;
int32_t v782;
int32_t v783;
int32_t v784;
uint32_t v786;
uint32_t v796;
int32_t v797;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t223 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4039F7 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t58_350 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_351 = stack_storage->var_m18;
                        t58_352 = *(uint32_t *)((uint32_t)t58_351);
                        *(int32_t *)((uint32_t)t58_351) = t58_352 + t58_350;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v771 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v772 = v771;
                    v773 = t223;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v775 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v775;
                    v772 = v775;
                    v773 = stack_storage->var_m18;
                }

if ((uint32_t)v773!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t58_358 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_359 = *(uint32_t *)((uint32_t)v773);
                        *(int32_t *)((uint32_t)v773) = t58_359 + t58_358;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AA4 */
                        t58_361 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t58_364 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_365 = *(uint32_t *)((uint32_t)t58_361);
                        *(int32_t *)((uint32_t)t58_361) = t58_365 + t58_364;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v782 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v783 = v782;
                    v784 = v773;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v786 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v786;
                    v783 = v786;
                    v784 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t58_371 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_372 = *(uint32_t *)((uint32_t)v784);
                        *(int32_t *)((uint32_t)v784) = t58_372 + t58_371;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B3D */
                        t58_374 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B66 */
                            t58_379 = stack_storage->var_m8;
                            if (t58_379) {
                                stack_storage->var_m8 = t58_379 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t58_376 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_377 = *(uint32_t *)((uint32_t)t58_374);
                        *(int32_t *)((uint32_t)t58_374) = t58_377 + t58_376;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v796 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v796;
                    v797 = v796;
                    goto L_403B8C;
                }
                v797 = (int32_t)stack_storage->var_m8;
L_403B8C:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_19(uint32_t delta,int mode) {
    struct frame_401530 {
        int32_t var_m110;
        int32_t var_m10C;
        uint32_t var_m108;
        int32_t var_m104;
        uint32_t var_m100;
        uint32_t var_mFC;
        int32_t var_mF8;
        uint8_t var_mF4[8];
        uint8_t var_mEC[16];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401530) + 15];
    struct frame_401530 *const stack_storage = (struct frame_401530 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401530 __neverd_frame;
    struct frame_401530 *const stack_storage = &__neverd_frame;
#endif
int32_t t223;
uint32_t t58_350;
int32_t t58_351;
uint32_t t58_352;
uint32_t t58_358;
uint32_t t58_359;
int32_t t58_361;
uint32_t t58_364;
uint32_t t58_365;
uint32_t t58_371;
uint32_t t58_372;
int32_t t58_374;
uint32_t t58_376;
uint32_t t58_377;
uint32_t t58_379;
int32_t v771;
int32_t v772;
int32_t v773;
uint32_t v775;
int32_t v782;
int32_t v783;
int32_t v784;
uint32_t v786;
uint32_t v796;
int32_t v797;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t223 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x4039F7 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t58_350 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_351 = stack_storage->var_m18;
                        t58_352 = *(uint32_t *)((uint32_t)t58_351);
                        *(int32_t *)((uint32_t)t58_351) = t58_352 + t58_350;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v771 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v772 = v771;
                    v773 = t223;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v775 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v775;
                    v772 = v775;
                    v773 = stack_storage->var_m18;
                }

if ((uint32_t)v773!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t58_358 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_359 = *(uint32_t *)((uint32_t)v773);
                        *(int32_t *)((uint32_t)v773) = t58_359 + t58_358;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AA4 */
                        t58_361 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t58_364 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_365 = *(uint32_t *)((uint32_t)t58_361);
                        *(int32_t *)((uint32_t)t58_361) = t58_365 + t58_364;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v782 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v783 = v782;
                    v784 = v773;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v786 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v786;
                    v783 = v786;
                    v784 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t58_371 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_372 = *(uint32_t *)((uint32_t)v784);
                        *(int32_t *)((uint32_t)v784) = t58_372 + t58_371;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B3D */
                        t58_374 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B66 */
                            t58_379 = stack_storage->var_m8;
                            if (t58_379) {
                                stack_storage->var_m8 = t58_379 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t58_376 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t58_377 = *(uint32_t *)((uint32_t)t58_374);
                        *(int32_t *)((uint32_t)t58_374) = t58_377 + t58_376;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v796 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v796;
                    v797 = v796;
                    goto L_403B8C;
                }
                v797 = (int32_t)stack_storage->var_m8;
L_403B8C:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_20(uint32_t delta,int mode) {
    struct frame_4014C0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_347;
int32_t t57_348;
uint32_t t57_349;
uint32_t t57_355;
uint32_t t57_356;
int32_t t57_358;
uint32_t t57_361;
uint32_t t57_362;
uint32_t t57_368;
uint32_t t57_369;
int32_t t57_371;
uint32_t t57_373;
uint32_t t57_374;
uint32_t t57_376;
int32_t v765;
int32_t v766;
int32_t v767;
uint32_t v769;
int32_t v776;
int32_t v777;
int32_t v778;
uint32_t v780;
uint32_t v790;
int32_t v791;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x403908 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_347 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_348 = stack_storage->var_m18;
                        t57_349 = *(uint32_t *)((uint32_t)t57_348);
                        *(int32_t *)((uint32_t)t57_348) = t57_349 + t57_347;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v765 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v766 = v765;
                    v767 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v769 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v769;
                    v766 = v769;
                    v767 = stack_storage->var_m18;
                }

if ((uint32_t)v767!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_355 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_356 = *(uint32_t *)((uint32_t)v767);
                        *(int32_t *)((uint32_t)v767) = t57_356 + t57_355;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4039B5 */
                        t57_358 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_361 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_362 = *(uint32_t *)((uint32_t)t57_358);
                        *(int32_t *)((uint32_t)t57_358) = t57_362 + t57_361;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v776 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v777 = v776;
                    v778 = v767;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v780 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v780;
                    v777 = v780;
                    v778 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_368 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_369 = *(uint32_t *)((uint32_t)v778);
                        *(int32_t *)((uint32_t)v778) = t57_369 + t57_368;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A4E */
                        t57_371 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A77 */
                            t57_376 = stack_storage->var_m8;
                            if (t57_376) {
                                stack_storage->var_m8 = t57_376 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_373 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_374 = *(uint32_t *)((uint32_t)t57_371);
                        *(int32_t *)((uint32_t)t57_371) = t57_374 + t57_373;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v790;
                    v791 = v790;
                    goto L_403A9D;
                }
                v791 = (int32_t)stack_storage->var_m8;
L_403A9D:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_21(uint32_t delta,int mode) {
    struct frame_4014C0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_347;
int32_t t57_348;
uint32_t t57_349;
uint32_t t57_355;
uint32_t t57_356;
int32_t t57_358;
uint32_t t57_361;
uint32_t t57_362;
uint32_t t57_368;
uint32_t t57_369;
int32_t t57_371;
uint32_t t57_373;
uint32_t t57_374;
uint32_t t57_376;
int32_t v765;
int32_t v766;
int32_t v767;
uint32_t v769;
int32_t v776;
int32_t v777;
int32_t v778;
uint32_t v780;
uint32_t v790;
int32_t v791;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x403908 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_347 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_348 = stack_storage->var_m18;
                        t57_349 = *(uint32_t *)((uint32_t)t57_348);
                        *(int32_t *)((uint32_t)t57_348) = t57_349 + t57_347;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v765 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v766 = v765;
                    v767 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v769 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v769;
                    v766 = v769;
                    v767 = stack_storage->var_m18;
                }

if ((uint32_t)v767!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_355 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_356 = *(uint32_t *)((uint32_t)v767);
                        *(int32_t *)((uint32_t)v767) = t57_356 + t57_355;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4039B5 */
                        t57_358 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_361 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_362 = *(uint32_t *)((uint32_t)t57_358);
                        *(int32_t *)((uint32_t)t57_358) = t57_362 + t57_361;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v776 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v777 = v776;
                    v778 = v767;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v780 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v780;
                    v777 = v780;
                    v778 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_368 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_369 = *(uint32_t *)((uint32_t)v778);
                        *(int32_t *)((uint32_t)v778) = t57_369 + t57_368;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A4E */
                        t57_371 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A77 */
                            t57_376 = stack_storage->var_m8;
                            if (t57_376) {
                                stack_storage->var_m8 = t57_376 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_373 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_374 = *(uint32_t *)((uint32_t)t57_371);
                        *(int32_t *)((uint32_t)t57_371) = t57_374 + t57_373;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v790;
                    v791 = v790;
                    goto L_403A9D;
                }
                v791 = (int32_t)stack_storage->var_m8;
L_403A9D:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_22(uint32_t delta,int mode) {
    struct frame_4014C0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_347;
int32_t t57_348;
uint32_t t57_349;
uint32_t t57_355;
uint32_t t57_356;
int32_t t57_358;
uint32_t t57_361;
uint32_t t57_362;
uint32_t t57_368;
uint32_t t57_369;
int32_t t57_371;
uint32_t t57_373;
uint32_t t57_374;
uint32_t t57_376;
int32_t v765;
int32_t v766;
int32_t v767;
uint32_t v769;
int32_t v776;
int32_t v777;
int32_t v778;
uint32_t v780;
uint32_t v790;
int32_t v791;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x403908 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_347 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_348 = stack_storage->var_m18;
                        t57_349 = *(uint32_t *)((uint32_t)t57_348);
                        *(int32_t *)((uint32_t)t57_348) = t57_349 + t57_347;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v765 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v766 = v765;
                    v767 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v769 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v769;
                    v766 = v769;
                    v767 = stack_storage->var_m18;
                }

if ((uint32_t)v767!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_355 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_356 = *(uint32_t *)((uint32_t)v767);
                        *(int32_t *)((uint32_t)v767) = t57_356 + t57_355;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4039B5 */
                        t57_358 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_361 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_362 = *(uint32_t *)((uint32_t)t57_358);
                        *(int32_t *)((uint32_t)t57_358) = t57_362 + t57_361;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v776 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v777 = v776;
                    v778 = v767;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v780 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v780;
                    v777 = v780;
                    v778 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_368 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_369 = *(uint32_t *)((uint32_t)v778);
                        *(int32_t *)((uint32_t)v778) = t57_369 + t57_368;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A4E */
                        t57_371 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A77 */
                            t57_376 = stack_storage->var_m8;
                            if (t57_376) {
                                stack_storage->var_m8 = t57_376 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_373 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_374 = *(uint32_t *)((uint32_t)t57_371);
                        *(int32_t *)((uint32_t)t57_371) = t57_374 + t57_373;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v790;
                    v791 = v790;
                    goto L_403A9D;
                }
                v791 = (int32_t)stack_storage->var_m8;
L_403A9D:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_23(uint32_t delta,int mode) {
    struct frame_4014C0 {
        uint8_t gap0[4];
        int32_t var_m10C;
        int32_t var_m108;
        uint32_t var_m104;
        int32_t var_m100;
        uint32_t var_mFC;
        uint32_t var_mF8;
        int32_t var_mF4;
        int64_t var_mF0;
        uint8_t var_mE8[12];
        uint8_t var_mDC[64];
        uint8_t var_m9C[8];
        uint8_t gap7C[16];
        int32_t var_m84;
        uint8_t gap90[8];
        uint32_t var_m78;
        uint8_t gap9C[32];
        int32_t var_m54;
        int32_t var_m50;
        int32_t var_m4C;
        int32_t var_m48;
        int32_t var_m44;
        int32_t var_m40;
        int32_t var_m3C;
        int32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        int32_t var_m24;
        uint32_t var_m20;
        int32_t var_m1C;
        int32_t var_m18;
        int32_t var_m14;
        int32_t var_m10;
        uint32_t var_mC;
        uint32_t var_m8;
        uint8_t gap10C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4014C0) + 15];
    struct frame_4014C0 *const stack_storage = (struct frame_4014C0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4014C0 __neverd_frame;
    struct frame_4014C0 *const stack_storage = &__neverd_frame;
#endif
int32_t t221;
uint32_t t57_347;
int32_t t57_348;
uint32_t t57_349;
uint32_t t57_355;
uint32_t t57_356;
int32_t t57_358;
uint32_t t57_361;
uint32_t t57_362;
uint32_t t57_368;
uint32_t t57_369;
int32_t t57_371;
uint32_t t57_373;
uint32_t t57_374;
uint32_t t57_376;
int32_t v765;
int32_t v766;
int32_t v767;
uint32_t v769;
int32_t v776;
int32_t v777;
int32_t v778;
uint32_t v780;
uint32_t v790;
int32_t v791;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m18;
stack_storage->var_m18=expected;
stack_storage->var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        __asm { fwait };
                        t221 = stack_storage->var_m18;
                    } __finally {
                        /* finally handler @ 0x403908 */
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_347 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_348 = stack_storage->var_m18;
                        t57_349 = *(uint32_t *)((uint32_t)t57_348);
                        *(int32_t *)((uint32_t)t57_348) = t57_349 + t57_347;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v765 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v766 = v765;
                    v767 = t221;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v769 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v769;
                    v766 = v769;
                    v767 = stack_storage->var_m18;
                }

if ((uint32_t)v767!=expected) return 1;
if(mode==2) return stack_storage->var_m18==expected+delta ? 0 : 2;
if(stack_storage->var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage->var_m8 = 1;
                        t57_355 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_356 = *(uint32_t *)((uint32_t)v767);
                        *(int32_t *)((uint32_t)v767) = t57_356 + t57_355;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4039B5 */
                        t57_358 = stack_storage->var_m18;
                        stack_storage->var_m8 = stack_storage->var_m8 + 3;
                        t57_361 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_362 = *(uint32_t *)((uint32_t)t57_358);
                        *(int32_t *)((uint32_t)t57_358) = t57_362 + t57_361;
                        stack_storage->var_m8 = stack_storage->var_m8 + 0xD;
                    }
                    v776 = (int32_t)stack_storage->var_m8;
                    __asm { fwait };
                    v777 = v776;
                    v778 = v767;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v780 = stack_storage->var_m8 + 6;
                    stack_storage->var_m8 = v780;
                    v777 = v780;
                    v778 = stack_storage->var_m18;
                }

if(stack_storage->var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_368 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_369 = *(uint32_t *)((uint32_t)v778);
                        *(int32_t *)((uint32_t)v778) = t57_369 + t57_368;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A4E */
                        t57_371 = stack_storage->var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A77 */
                            t57_376 = stack_storage->var_m8;
                            if (t57_376) {
                                stack_storage->var_m8 = t57_376 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        t57_373 = *(uint32_t *)((uint32_t)(stack_storage->var_m14));
                        t57_374 = *(uint32_t *)((uint32_t)t57_371);
                        *(int32_t *)((uint32_t)t57_371) = t57_374 + t57_373;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v790;
                    v791 = v790;
                    goto L_403A9D;
                }
                v791 = (int32_t)stack_storage->var_m8;
L_403A9D:
                ;

if(stack_storage->var_m8!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m8,fault?2u:1u+delta);return 5;}
return 0;}
int main(void) { int rc; unsigned tests=0;
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 0 mode %d\n",mode);fflush(0);} rc=site_0(j+1,mode); if(rc){printf("sample 153-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 1 mode %d\n",mode);fflush(0);} rc=site_1(j+1,mode); if(rc){printf("sample 153-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 2 mode %d\n",mode);fflush(0);} rc=site_2(j+1,mode); if(rc){printf("sample 153-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 3 mode %d\n",mode);fflush(0);} rc=site_3(j+1,mode); if(rc){printf("sample 153-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 4 mode %d\n",mode);fflush(0);} rc=site_4(j+1,mode); if(rc){printf("sample 165-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 5 mode %d\n",mode);fflush(0);} rc=site_5(j+1,mode); if(rc){printf("sample 165-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 6 mode %d\n",mode);fflush(0);} rc=site_6(j+1,mode); if(rc){printf("sample 165-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 7 mode %d\n",mode);fflush(0);} rc=site_7(j+1,mode); if(rc){printf("sample 165-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 8 mode %d\n",mode);fflush(0);} rc=site_8(j+1,mode); if(rc){printf("sample 249-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 9 mode %d\n",mode);fflush(0);} rc=site_9(j+1,mode); if(rc){printf("sample 249-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 10 mode %d\n",mode);fflush(0);} rc=site_10(j+1,mode); if(rc){printf("sample 249-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 11 mode %d\n",mode);fflush(0);} rc=site_11(j+1,mode); if(rc){printf("sample 249-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 12 mode %d\n",mode);fflush(0);} rc=site_12(j+1,mode); if(rc){printf("sample 261-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 13 mode %d\n",mode);fflush(0);} rc=site_13(j+1,mode); if(rc){printf("sample 261-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 14 mode %d\n",mode);fflush(0);} rc=site_14(j+1,mode); if(rc){printf("sample 261-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 15 mode %d\n",mode);fflush(0);} rc=site_15(j+1,mode); if(rc){printf("sample 261-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 16 mode %d\n",mode);fflush(0);} rc=site_16(j+1,mode); if(rc){printf("sample 321-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 17 mode %d\n",mode);fflush(0);} rc=site_17(j+1,mode); if(rc){printf("sample 321-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 18 mode %d\n",mode);fflush(0);} rc=site_18(j+1,mode); if(rc){printf("sample 321-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 19 mode %d\n",mode);fflush(0);} rc=site_19(j+1,mode); if(rc){printf("sample 321-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 20 mode %d\n",mode);fflush(0);} rc=site_20(j+1,mode); if(rc){printf("sample 333-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 21 mode %d\n",mode);fflush(0);} rc=site_21(j+1,mode); if(rc){printf("sample 333-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 22 mode %d\n",mode);fflush(0);} rc=site_22(j+1,mode); if(rc){printf("sample 333-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 23 mode %d\n",mode);fflush(0);} rc=site_23(j+1,mode); if(rc){printf("sample 333-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
printf("I386 OK %u checks\n",tests);return 0;}
