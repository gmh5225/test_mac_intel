// Public NeverSight/testbins MIT xcpt4. Extracted HighC test57 and test68.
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


#ifdef LOCAL
void __stdcall RaiseException(unsigned long,unsigned long,unsigned long,const unsigned long *);
#elif !defined(__clang__)
// The Win32 SDK declares the last RaiseException parameter as const ULONG_PTR *.
#define __typeof__(expr) unsigned long
#endif
#define _imp__RaiseException RaiseException
ATTR static int site_0(void) {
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
uint32_t t74_315;
uint32_t t74_384;
int32_t v667;
uint32_t v821;
int32_t v822;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_mA8 = 1;
                    stack_storage->var_m4C = 1;
                    __asm { fwait };
                    stack_storage->var_mA8 = 0;
                } __finally {
                    /* finally handler @ 0x403591 */
                    if (stack_storage->var_mA8 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_mAC = 1;
                            stack_storage->var_m4C = stack_storage->var_m4C + 3;
                            __asm { fwait };
                            stack_storage->var_mAC = 0;
                        } __finally {
                            /* finally handler @ 0x4035C0 */
                            t74_315 = stack_storage->var_m4C;
                            if (stack_storage->var_mAC == 0) {
                                stack_storage->var_m4C = t74_315 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v667 = (int32_t)stack_storage->var_m4C;

if (v667 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        stack_storage->var_m100 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BD0 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403C00 */
                            t74_384 = stack_storage->var_m4C;
                            if (t74_384) {
                                stack_storage->var_m4C = t74_384 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v821 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v821;
                    v822 = v821;
                    goto L_403C23;
                }
                v822 = (int32_t)stack_storage->var_m4C;
L_403C23:
                ;

if (v822 != 2) return 68;
return 0;}
ATTR static int site_1(void) {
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
uint32_t t74_315;
uint32_t t74_384;
int32_t v667;
uint32_t v821;
int32_t v822;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_mA8 = 1;
                    stack_storage->var_m4C = 1;
                    __asm { fwait };
                    stack_storage->var_mA8 = 0;
                } __finally {
                    /* finally handler @ 0x403591 */
                    if (stack_storage->var_mA8 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_mAC = 1;
                            stack_storage->var_m4C = stack_storage->var_m4C + 3;
                            __asm { fwait };
                            stack_storage->var_mAC = 0;
                        } __finally {
                            /* finally handler @ 0x4035C0 */
                            t74_315 = stack_storage->var_m4C;
                            if (stack_storage->var_mAC == 0) {
                                stack_storage->var_m4C = t74_315 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v667 = (int32_t)stack_storage->var_m4C;

if (v667 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        stack_storage->var_m100 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BD0 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403C00 */
                            t74_384 = stack_storage->var_m4C;
                            if (t74_384) {
                                stack_storage->var_m4C = t74_384 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v821 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v821;
                    v822 = v821;
                    goto L_403C23;
                }
                v822 = (int32_t)stack_storage->var_m4C;
L_403C23:
                ;

if (v822 != 2) return 68;
return 0;}
ATTR static int site_2(void) {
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
uint32_t t74_315;
uint32_t t74_384;
int32_t v667;
uint32_t v821;
int32_t v822;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_mA8 = 1;
                    stack_storage->var_m4C = 1;
                    __asm { fwait };
                    stack_storage->var_mA8 = 0;
                } __finally {
                    /* finally handler @ 0x403591 */
                    if (stack_storage->var_mA8 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_mAC = 1;
                            stack_storage->var_m4C = stack_storage->var_m4C + 3;
                            __asm { fwait };
                            stack_storage->var_mAC = 0;
                        } __finally {
                            /* finally handler @ 0x4035C0 */
                            t74_315 = stack_storage->var_m4C;
                            if (stack_storage->var_mAC == 0) {
                                stack_storage->var_m4C = t74_315 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v667 = (int32_t)stack_storage->var_m4C;

if (v667 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        stack_storage->var_m100 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BD0 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403C00 */
                            t74_384 = stack_storage->var_m4C;
                            if (t74_384) {
                                stack_storage->var_m4C = t74_384 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v821 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v821;
                    v822 = v821;
                    goto L_403C23;
                }
                v822 = (int32_t)stack_storage->var_m4C;
L_403C23:
                ;

if (v822 != 2) return 68;
return 0;}
ATTR static int site_3(void) {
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
uint32_t t74_315;
uint32_t t74_384;
int32_t v667;
uint32_t v821;
int32_t v822;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m4C = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_mA8 = 1;
                    stack_storage->var_m4C = 1;
                    __asm { fwait };
                    stack_storage->var_mA8 = 0;
                } __finally {
                    /* finally handler @ 0x403591 */
                    if (stack_storage->var_mA8 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_mAC = 1;
                            stack_storage->var_m4C = stack_storage->var_m4C + 3;
                            __asm { fwait };
                            stack_storage->var_mAC = 0;
                        } __finally {
                            /* finally handler @ 0x4035C0 */
                            t74_315 = stack_storage->var_m4C;
                            if (stack_storage->var_mAC == 0) {
                                stack_storage->var_m4C = t74_315 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v667 = (int32_t)stack_storage->var_m4C;

if (v667 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        stack_storage->var_m100 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BD0 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403C00 */
                            t74_384 = stack_storage->var_m4C;
                            if (t74_384) {
                                stack_storage->var_m4C = t74_384 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m4C = stack_storage->var_m4C + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF8 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0;
                        RaiseException(0xC0000095, stack_storage->var_mFC, *(int32_t *)&stack_storage->var_mF8, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF8 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v821 = stack_storage->var_m4C + 1;
                    stack_storage->var_m4C = v821;
                    v822 = v821;
                    goto L_403C23;
                }
                v822 = (int32_t)stack_storage->var_m4C;
L_403C23:
                ;

if (v822 != 2) return 68;
return 0;}
ATTR static int site_4(void) {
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
uint32_t t57_312;
uint32_t t57_381;
int32_t v661;
uint32_t v815;
int32_t v816;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x403491 */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4034C0 */
                            t57_312 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t57_312 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v661 = (int32_t)stack_storage->var_m8;

if (v661 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AD0 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B00 */
                            t57_381 = stack_storage->var_m8;
                            if (t57_381) {
                                stack_storage->var_m8 = t57_381 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v815 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v815;
                    v816 = v815;
                    goto L_403B23;
                }
                v816 = (int32_t)stack_storage->var_m8;
L_403B23:
                ;

if (v816 != 2) return 68;
return 0;}
ATTR static int site_5(void) {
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
uint32_t t57_312;
uint32_t t57_381;
int32_t v661;
uint32_t v815;
int32_t v816;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x403491 */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4034C0 */
                            t57_312 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t57_312 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v661 = (int32_t)stack_storage->var_m8;

if (v661 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AD0 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B00 */
                            t57_381 = stack_storage->var_m8;
                            if (t57_381) {
                                stack_storage->var_m8 = t57_381 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v815 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v815;
                    v816 = v815;
                    goto L_403B23;
                }
                v816 = (int32_t)stack_storage->var_m8;
L_403B23:
                ;

if (v816 != 2) return 68;
return 0;}
ATTR static int site_6(void) {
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
uint32_t t57_312;
uint32_t t57_381;
int32_t v661;
uint32_t v815;
int32_t v816;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x403491 */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4034C0 */
                            t57_312 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t57_312 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v661 = (int32_t)stack_storage->var_m8;

if (v661 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AD0 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B00 */
                            t57_381 = stack_storage->var_m8;
                            if (t57_381) {
                                stack_storage->var_m8 = t57_381 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v815 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v815;
                    v816 = v815;
                    goto L_403B23;
                }
                v816 = (int32_t)stack_storage->var_m8;
L_403B23:
                ;

if (v816 != 2) return 68;
return 0;}
ATTR static int site_7(void) {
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
uint32_t t57_312;
uint32_t t57_381;
int32_t v661;
uint32_t v815;
int32_t v816;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x403491 */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4034C0 */
                            t57_312 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t57_312 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v661 = (int32_t)stack_storage->var_m8;

if (v661 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AD0 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B00 */
                            t57_381 = stack_storage->var_m8;
                            if (t57_381) {
                                stack_storage->var_m8 = t57_381 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v815 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v815;
                    v816 = v815;
                    goto L_403B23;
                }
                v816 = (int32_t)stack_storage->var_m8;
L_403B23:
                ;

if (v816 != 2) return 68;
return 0;}
ATTR static int site_8(void) {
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
uint32_t t57_315;
uint32_t t57_384;
int32_t v665;
uint32_t v819;
int32_t v820;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x403585 */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4035B4 */
                            t57_315 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t57_315 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v665 = (int32_t)stack_storage->var_m8;

if (v665 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BC4 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403BF4 */
                            t57_384 = stack_storage->var_m8;
                            if (t57_384) {
                                stack_storage->var_m8 = t57_384 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v819 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v819;
                    v820 = v819;
                    goto L_403C17;
                }
                v820 = (int32_t)stack_storage->var_m8;
L_403C17:
                ;

if (v820 != 2) return 68;
return 0;}
ATTR static int site_9(void) {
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
uint32_t t57_315;
uint32_t t57_384;
int32_t v665;
uint32_t v819;
int32_t v820;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x403585 */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4035B4 */
                            t57_315 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t57_315 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v665 = (int32_t)stack_storage->var_m8;

if (v665 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BC4 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403BF4 */
                            t57_384 = stack_storage->var_m8;
                            if (t57_384) {
                                stack_storage->var_m8 = t57_384 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v819 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v819;
                    v820 = v819;
                    goto L_403C17;
                }
                v820 = (int32_t)stack_storage->var_m8;
L_403C17:
                ;

if (v820 != 2) return 68;
return 0;}
ATTR static int site_10(void) {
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
uint32_t t57_315;
uint32_t t57_384;
int32_t v665;
uint32_t v819;
int32_t v820;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x403585 */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4035B4 */
                            t57_315 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t57_315 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v665 = (int32_t)stack_storage->var_m8;

if (v665 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BC4 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403BF4 */
                            t57_384 = stack_storage->var_m8;
                            if (t57_384) {
                                stack_storage->var_m8 = t57_384 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v819 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v819;
                    v820 = v819;
                    goto L_403C17;
                }
                v820 = (int32_t)stack_storage->var_m8;
L_403C17:
                ;

if (v820 != 2) return 68;
return 0;}
ATTR static int site_11(void) {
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
uint32_t t57_315;
uint32_t t57_384;
int32_t v665;
uint32_t v819;
int32_t v820;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x403585 */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4035B4 */
                            t57_315 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t57_315 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v665 = (int32_t)stack_storage->var_m8;

if (v665 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BC4 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403BF4 */
                            t57_384 = stack_storage->var_m8;
                            if (t57_384) {
                                stack_storage->var_m8 = t57_384 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v819 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v819;
                    v820 = v819;
                    goto L_403C17;
                }
                v820 = (int32_t)stack_storage->var_m8;
L_403C17:
                ;

if (v820 != 2) return 68;
return 0;}
ATTR static int site_12(void) {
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
uint32_t t56_312;
uint32_t t56_381;
int32_t v659;
uint32_t v813;
int32_t v814;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x40349E */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4034CD */
                            t56_312 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t56_312 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v659 = (int32_t)stack_storage->var_m8;

if (v659 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403ADD */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B0D */
                            t56_381 = stack_storage->var_m8;
                            if (t56_381) {
                                stack_storage->var_m8 = t56_381 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v813 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v813;
                    v814 = v813;
                    goto L_403B30;
                }
                v814 = (int32_t)stack_storage->var_m8;
L_403B30:
                ;

if (v814 != 2) return 68;
return 0;}
ATTR static int site_13(void) {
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
uint32_t t56_312;
uint32_t t56_381;
int32_t v659;
uint32_t v813;
int32_t v814;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x40349E */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4034CD */
                            t56_312 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t56_312 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v659 = (int32_t)stack_storage->var_m8;

if (v659 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403ADD */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B0D */
                            t56_381 = stack_storage->var_m8;
                            if (t56_381) {
                                stack_storage->var_m8 = t56_381 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v813 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v813;
                    v814 = v813;
                    goto L_403B30;
                }
                v814 = (int32_t)stack_storage->var_m8;
L_403B30:
                ;

if (v814 != 2) return 68;
return 0;}
ATTR static int site_14(void) {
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
uint32_t t56_312;
uint32_t t56_381;
int32_t v659;
uint32_t v813;
int32_t v814;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x40349E */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4034CD */
                            t56_312 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t56_312 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v659 = (int32_t)stack_storage->var_m8;

if (v659 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403ADD */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B0D */
                            t56_381 = stack_storage->var_m8;
                            if (t56_381) {
                                stack_storage->var_m8 = t56_381 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v813 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v813;
                    v814 = v813;
                    goto L_403B30;
                }
                v814 = (int32_t)stack_storage->var_m8;
L_403B30:
                ;

if (v814 != 2) return 68;
return 0;}
ATTR static int site_15(void) {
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
uint32_t t56_312;
uint32_t t56_381;
int32_t v659;
uint32_t v813;
int32_t v814;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m4C = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m4C = 0;
                } __finally {
                    /* finally handler @ 0x40349E */
                    if (stack_storage->var_m4C == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m50 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m50 = 0;
                        } __finally {
                            /* finally handler @ 0x4034CD */
                            t56_312 = stack_storage->var_m8;
                            if (stack_storage->var_m50 == 0) {
                                stack_storage->var_m8 = t56_312 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v659 = (int32_t)stack_storage->var_m8;

if (v659 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403ADD */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B0D */
                            t56_381 = stack_storage->var_m8;
                            if (t56_381) {
                                stack_storage->var_m8 = t56_381 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mEC[4] = 0;
                        *(uint32_t *)&stack_storage->var_mEC = 0;
                        stack_storage->var_mF0 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF0, *(int32_t *)&stack_storage->var_mEC, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mEC[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v813 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v813;
                    v814 = v813;
                    goto L_403B30;
                }
                v814 = (int32_t)stack_storage->var_m8;
L_403B30:
                ;

if (v814 != 2) return 68;
return 0;}
ATTR static int site_16(void) {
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
uint32_t t58_314;
uint32_t t58_383;
int32_t v663;
uint32_t v817;
int32_t v818;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m50 = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m50 = 0;
                } __finally {
                    /* finally handler @ 0x4035B7 */
                    if (stack_storage->var_m50 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m54 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m54 = 0;
                        } __finally {
                            /* finally handler @ 0x4035E6 */
                            t58_314 = stack_storage->var_m8;
                            if (stack_storage->var_m54 == 0) {
                                stack_storage->var_m8 = t58_314 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v663 = (int32_t)stack_storage->var_m8;

if (v663 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BF6 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403C26 */
                            t58_383 = stack_storage->var_m8;
                            if (t58_383) {
                                stack_storage->var_m8 = t58_383 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v817 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v817;
                    v818 = v817;
                    goto L_403C49;
                }
                v818 = (int32_t)stack_storage->var_m8;
L_403C49:
                ;

if (v818 != 2) return 68;
return 0;}
ATTR static int site_17(void) {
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
uint32_t t58_314;
uint32_t t58_383;
int32_t v663;
uint32_t v817;
int32_t v818;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m50 = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m50 = 0;
                } __finally {
                    /* finally handler @ 0x4035B7 */
                    if (stack_storage->var_m50 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m54 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m54 = 0;
                        } __finally {
                            /* finally handler @ 0x4035E6 */
                            t58_314 = stack_storage->var_m8;
                            if (stack_storage->var_m54 == 0) {
                                stack_storage->var_m8 = t58_314 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v663 = (int32_t)stack_storage->var_m8;

if (v663 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BF6 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403C26 */
                            t58_383 = stack_storage->var_m8;
                            if (t58_383) {
                                stack_storage->var_m8 = t58_383 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v817 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v817;
                    v818 = v817;
                    goto L_403C49;
                }
                v818 = (int32_t)stack_storage->var_m8;
L_403C49:
                ;

if (v818 != 2) return 68;
return 0;}
ATTR static int site_18(void) {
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
uint32_t t58_314;
uint32_t t58_383;
int32_t v663;
uint32_t v817;
int32_t v818;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m50 = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m50 = 0;
                } __finally {
                    /* finally handler @ 0x4035B7 */
                    if (stack_storage->var_m50 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m54 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m54 = 0;
                        } __finally {
                            /* finally handler @ 0x4035E6 */
                            t58_314 = stack_storage->var_m8;
                            if (stack_storage->var_m54 == 0) {
                                stack_storage->var_m8 = t58_314 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v663 = (int32_t)stack_storage->var_m8;

if (v663 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BF6 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403C26 */
                            t58_383 = stack_storage->var_m8;
                            if (t58_383) {
                                stack_storage->var_m8 = t58_383 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v817 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v817;
                    v818 = v817;
                    goto L_403C49;
                }
                v818 = (int32_t)stack_storage->var_m8;
L_403C49:
                ;

if (v818 != 2) return 68;
return 0;}
ATTR static int site_19(void) {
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
uint32_t t58_314;
uint32_t t58_383;
int32_t v663;
uint32_t v817;
int32_t v818;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m50 = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m50 = 0;
                } __finally {
                    /* finally handler @ 0x4035B7 */
                    if (stack_storage->var_m50 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m54 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m54 = 0;
                        } __finally {
                            /* finally handler @ 0x4035E6 */
                            t58_314 = stack_storage->var_m8;
                            if (stack_storage->var_m54 == 0) {
                                stack_storage->var_m8 = t58_314 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v663 = (int32_t)stack_storage->var_m8;

if (v663 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        stack_storage->var_mFC = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403BF6 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403C26 */
                            t58_383 = stack_storage->var_m8;
                            if (t58_383) {
                                stack_storage->var_m8 = t58_383 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)&stack_storage->var_mF4[4] = 0;
                        *(uint32_t *)&stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF8, *(int32_t *)&stack_storage->var_mF4, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)&stack_storage->var_mF4[4]);
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v817 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v817;
                    v818 = v817;
                    goto L_403C49;
                }
                v818 = (int32_t)stack_storage->var_m8;
L_403C49:
                ;

if (v818 != 2) return 68;
return 0;}
ATTR static int site_20(void) {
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
uint32_t t57_311;
uint32_t t57_380;
int32_t v657;
uint32_t v811;
int32_t v812;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m50 = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m50 = 0;
                } __finally {
                    /* finally handler @ 0x4034C8 */
                    if (stack_storage->var_m50 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m54 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m54 = 0;
                        } __finally {
                            /* finally handler @ 0x4034F7 */
                            t57_311 = stack_storage->var_m8;
                            if (stack_storage->var_m54 == 0) {
                                stack_storage->var_m8 = t57_311 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v657 = (int32_t)stack_storage->var_m8;

if (v657 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B07 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B37 */
                            t57_380 = stack_storage->var_m8;
                            if (t57_380) {
                                stack_storage->var_m8 = t57_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v811 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v811;
                    v812 = v811;
                    goto L_403B5A;
                }
                v812 = (int32_t)stack_storage->var_m8;
L_403B5A:
                ;

if (v812 != 2) return 68;
return 0;}
ATTR static int site_21(void) {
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
uint32_t t57_311;
uint32_t t57_380;
int32_t v657;
uint32_t v811;
int32_t v812;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m50 = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m50 = 0;
                } __finally {
                    /* finally handler @ 0x4034C8 */
                    if (stack_storage->var_m50 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m54 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m54 = 0;
                        } __finally {
                            /* finally handler @ 0x4034F7 */
                            t57_311 = stack_storage->var_m8;
                            if (stack_storage->var_m54 == 0) {
                                stack_storage->var_m8 = t57_311 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v657 = (int32_t)stack_storage->var_m8;

if (v657 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B07 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B37 */
                            t57_380 = stack_storage->var_m8;
                            if (t57_380) {
                                stack_storage->var_m8 = t57_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v811 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v811;
                    v812 = v811;
                    goto L_403B5A;
                }
                v812 = (int32_t)stack_storage->var_m8;
L_403B5A:
                ;

if (v812 != 2) return 68;
return 0;}
ATTR static int site_22(void) {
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
uint32_t t57_311;
uint32_t t57_380;
int32_t v657;
uint32_t v811;
int32_t v812;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m50 = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m50 = 0;
                } __finally {
                    /* finally handler @ 0x4034C8 */
                    if (stack_storage->var_m50 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m54 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m54 = 0;
                        } __finally {
                            /* finally handler @ 0x4034F7 */
                            t57_311 = stack_storage->var_m8;
                            if (stack_storage->var_m54 == 0) {
                                stack_storage->var_m8 = t57_311 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v657 = (int32_t)stack_storage->var_m8;

if (v657 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B07 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B37 */
                            t57_380 = stack_storage->var_m8;
                            if (t57_380) {
                                stack_storage->var_m8 = t57_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v811 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v811;
                    v812 = v811;
                    goto L_403B5A;
                }
                v812 = (int32_t)stack_storage->var_m8;
L_403B5A:
                ;

if (v812 != 2) return 68;
return 0;}
ATTR static int site_23(void) {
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
uint32_t t57_311;
uint32_t t57_380;
int32_t v657;
uint32_t v811;
int32_t v812;
if((uintptr_t)stack_storage & 15) return 6;
                stack_storage->var_m8 = 0;
                __asm { fwait };
                __try {
                    stack_storage->var_m50 = 1;
                    stack_storage->var_m8 = 1;
                    __asm { fwait };
                    stack_storage->var_m50 = 0;
                } __finally {
                    /* finally handler @ 0x4034C8 */
                    if (stack_storage->var_m50 == 0) {
                        __asm { fwait };
                        __try {
                            stack_storage->var_m54 = 1;
                            stack_storage->var_m8 = stack_storage->var_m8 + 3;
                            __asm { fwait };
                            stack_storage->var_m54 = 0;
                        } __finally {
                            /* finally handler @ 0x4034F7 */
                            t57_311 = stack_storage->var_m8;
                            if (stack_storage->var_m54 == 0) {
                                stack_storage->var_m8 = t57_311 + 5;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                    }
                }
                v657 = (int32_t)stack_storage->var_m8;

if (v657 != 9) return 57;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        stack_storage->var_mF8 = 0xC0000095;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B07 */
                        __asm { fwait };
                        __try {
                            stack_storage->var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B37 */
                            t57_380 = stack_storage->var_m8;
                            if (t57_380) {
                                stack_storage->var_m8 = t57_380 + 1;
                            }
                        }
#if defined(__clang__) && defined(_MSC_VER)
                        __asm__ __volatile__("" ::: "memory");
#endif
                        stack_storage->var_m8 = stack_storage->var_m8 + 1;
                        *(uint32_t *)((uint8_t *)&stack_storage->var_mF0 + 4) = 0;
                        *(uint32_t *)&stack_storage->var_mF0 = 0;
                        stack_storage->var_mF4 = 0;
                        RaiseException(0xC0000095, stack_storage->var_mF4, *(int32_t *)&stack_storage->var_mF0, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_mF0 + 4));
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v811 = stack_storage->var_m8 + 1;
                    stack_storage->var_m8 = v811;
                    v812 = v811;
                    goto L_403B5A;
                }
                v812 = (int32_t)stack_storage->var_m8;
L_403B5A:
                ;

if (v812 != 2) return 68;
return 0;}
ATTR static int site_24(void) {
    struct frame_4015F0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015F0) + 15];
    struct frame_4015F0 *const stack_storage = (struct frame_4015F0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015F0 __neverd_frame;
    struct frame_4015F0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F4A */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F87 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404625 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404643 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_25(void) {
    struct frame_4015F0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015F0) + 15];
    struct frame_4015F0 *const stack_storage = (struct frame_4015F0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015F0 __neverd_frame;
    struct frame_4015F0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F4A */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F87 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404625 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404643 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_26(void) {
    struct frame_4015F0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015F0) + 15];
    struct frame_4015F0 *const stack_storage = (struct frame_4015F0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015F0 __neverd_frame;
    struct frame_4015F0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F4A */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F87 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404625 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404643 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_27(void) {
    struct frame_4015F0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015F0) + 15];
    struct frame_4015F0 *const stack_storage = (struct frame_4015F0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015F0 __neverd_frame;
    struct frame_4015F0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F4A */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F87 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404625 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404643 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_28(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DEF */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E2C */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044CA */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044E8 */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_29(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DEF */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E2C */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044CA */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044E8 */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_30(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DEF */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E2C */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044CA */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044E8 */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_31(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DEF */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E2C */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044CA */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044E8 */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_32(void) {
    struct frame_4015E0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015E0) + 15];
    struct frame_4015E0 *const stack_storage = (struct frame_4015E0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015E0 __neverd_frame;
    struct frame_4015E0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F46 */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F83 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404628 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404646 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_33(void) {
    struct frame_4015E0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015E0) + 15];
    struct frame_4015E0 *const stack_storage = (struct frame_4015E0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015E0 __neverd_frame;
    struct frame_4015E0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F46 */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F83 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404628 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404646 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_34(void) {
    struct frame_4015E0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015E0) + 15];
    struct frame_4015E0 *const stack_storage = (struct frame_4015E0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015E0 __neverd_frame;
    struct frame_4015E0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F46 */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F83 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404628 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404646 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_35(void) {
    struct frame_4015E0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015E0) + 15];
    struct frame_4015E0 *const stack_storage = (struct frame_4015E0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015E0 __neverd_frame;
    struct frame_4015E0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F46 */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F83 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404628 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404646 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_36(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DFB */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E38 */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044DD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044FB */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_37(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DFB */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E38 */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044DD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044FB */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_38(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DFB */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E38 */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044DD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044FB */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_39(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DFB */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E38 */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044DD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044FB */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_40(void) {
    struct frame_4015E0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015E0) + 15];
    struct frame_4015E0 *const stack_storage = (struct frame_4015E0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015E0 __neverd_frame;
    struct frame_4015E0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F46 */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F83 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404628 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404646 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_41(void) {
    struct frame_4015E0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015E0) + 15];
    struct frame_4015E0 *const stack_storage = (struct frame_4015E0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015E0 __neverd_frame;
    struct frame_4015E0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F46 */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F83 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404628 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404646 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_42(void) {
    struct frame_4015E0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015E0) + 15];
    struct frame_4015E0 *const stack_storage = (struct frame_4015E0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015E0 __neverd_frame;
    struct frame_4015E0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F46 */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F83 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404628 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404646 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_43(void) {
    struct frame_4015E0 {
        uint8_t gap0[40];
        uint32_t var_m148;
        int32_t var_m144;
        int64_t var_m140;
        uint8_t gap38[16];
        uint64_t var_m128;
        int32_t var_m120;
        int32_t var_m11C;
        int32_t var_m118;
        int32_t var_m114;
        int32_t var_m110;
        int32_t var_m10C;
        int32_t var_m108;
        int32_t var_m104;
        int32_t var_m100;
        int32_t var_mFC;
        int32_t var_mF8;
        int32_t var_mF4;
        uint8_t gap80[40];
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        int32_t var_mB0;
        int32_t var_mAC;
        int32_t var_mA8;
        uint8_t gapCC[40];
        uint32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        uint32_t var_m68;
        uint32_t var_m64;
        uint8_t var_m60[64];
        int32_t var_m20;
        uint8_t gap154[8];
        int32_t var_m14;
        uint8_t gap160[8];
        int32_t var_m8;
        uint8_t var_m4[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_4015E0) + 15];
    struct frame_4015E0 *const stack_storage = (struct frame_4015E0 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_4015E0 __neverd_frame;
    struct frame_4015E0 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_m118 = 1;
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
        __asm { fwait };
        stack_storage->var_m118 = 0;
    } __finally {
        /* finally handler @ 0x403F46 */
        if (stack_storage->var_m118 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_m11C = 1;
                stack_storage->var_m64 = stack_storage->var_m64 + 3;
                __asm { fwait };
                stack_storage->var_m11C = 0;
            } __finally {
                /* finally handler @ 0x403F83 */
                if (stack_storage->var_m11C == 0) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m64 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            stack_storage->var_m148 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404628 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404646 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m140 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m140 = 0;
            stack_storage->var_m144 = 0;
            RaiseException(0xC0000095, stack_storage->var_m144, *(int32_t *)&stack_storage->var_m140, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m140 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if ((int32_t)stack_storage->var_m64 != 2) return 68;
return 0;}
ATTR static int site_44(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DFB */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E38 */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044DD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044FB */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_45(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DFB */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E38 */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044DD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044FB */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_46(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DFB */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E38 */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044DD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044FB */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            _imp__RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
ATTR static int site_47(void) {
    struct frame_401580 {
        uint8_t gap0[32];
        uint32_t var_m140;
        int32_t var_m13C;
        int64_t var_m138;
        uint8_t gap30[12];
        uint8_t var_m124[64];
        uint8_t var_mE4[8];
        int32_t var_mDC;
        int32_t var_mD8;
        int32_t var_mD4;
        int32_t var_mD0;
        int32_t var_mCC;
        int32_t var_mC8;
        int32_t var_mC4;
        int32_t var_mC0;
        int32_t var_mBC;
        int32_t var_mB8;
        int32_t var_mB4;
        uint8_t gapB0[40];
        int32_t var_m88;
        int32_t var_m84;
        int32_t var_m80;
        int32_t var_m7C;
        int32_t var_m78;
        int32_t var_m74;
        int32_t var_m70;
        int32_t var_m6C;
        int32_t var_m68;
        int32_t var_m64;
        uint8_t gap100[40];
        uint32_t var_m38;
        int32_t var_m34;
        int32_t var_m30;
        int32_t var_m2C;
        int32_t var_m28;
        uint32_t var_m24;
        uint32_t var_m20;
        uint8_t gap144[8];
        int32_t var_m14;
        uint8_t gap150[8];
        int32_t var_m8;
        uint8_t gap15C[20];
    };
#if defined(__clang__) && defined(_MSC_VER)
    uint8_t __neverd_frame[sizeof(struct frame_401580) + 15];
    struct frame_401580 *const stack_storage = (struct frame_401580 *)(((uintptr_t)__neverd_frame + 15) & ~(uintptr_t)15);
#else
    _Alignas(16) struct frame_401580 __neverd_frame;
    struct frame_401580 *const stack_storage = &__neverd_frame;
#endif
if((uintptr_t)stack_storage & 15) return 6;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        stack_storage->var_mD8 = 1;
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
        __asm { fwait };
        stack_storage->var_mD8 = 0;
    } __finally {
        /* finally handler @ 0x403DFB */
        if (stack_storage->var_mD8 == 0) {
            __asm { fwait };
            __try {
                stack_storage->var_mDC = 1;
                stack_storage->var_m20 = stack_storage->var_m20 + 3;
                __asm { fwait };
                stack_storage->var_mDC = 0;
            } __finally {
                /* finally handler @ 0x403E38 */
                if (stack_storage->var_mDC == 0) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 5;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
        }
    }

if ((int32_t)stack_storage->var_m20 != 9) return 57;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            stack_storage->var_m140 = 0xC0000095;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044DD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x4044FB */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            *(uint32_t *)((uint8_t *)&stack_storage->var_m138 + 4) = 0;
            *(uint32_t *)&stack_storage->var_m138 = 0;
            stack_storage->var_m13C = 0;
            RaiseException(0xC0000095, stack_storage->var_m13C, *(int32_t *)&stack_storage->var_m138, (void*)(uintptr_t)(const __typeof__(__builtin_choose_expr(sizeof(unsigned long) == 4, (unsigned long)0, (uint32_t)0)) *)(uintptr_t)*(int32_t *)((uint8_t *)&stack_storage->var_m138 + 4));
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if ((int32_t)stack_storage->var_m20 != 2) return 68;
return 0;}
int main(void){unsigned tests=0;int rc;
rc=site_0(); if(rc){printf("sample 153-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_1(); if(rc){printf("sample 153-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_2(); if(rc){printf("sample 153-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_3(); if(rc){printf("sample 153-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_4(); if(rc){printf("sample 165-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_5(); if(rc){printf("sample 165-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_6(); if(rc){printf("sample 165-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_7(); if(rc){printf("sample 165-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_8(); if(rc){printf("sample 249-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_9(); if(rc){printf("sample 249-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_10(); if(rc){printf("sample 249-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_11(); if(rc){printf("sample 249-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_12(); if(rc){printf("sample 261-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_13(); if(rc){printf("sample 261-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_14(); if(rc){printf("sample 261-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_15(); if(rc){printf("sample 261-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_16(); if(rc){printf("sample 321-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_17(); if(rc){printf("sample 321-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_18(); if(rc){printf("sample 321-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_19(); if(rc){printf("sample 321-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_20(); if(rc){printf("sample 333-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_21(); if(rc){printf("sample 333-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_22(); if(rc){printf("sample 333-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_23(); if(rc){printf("sample 333-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_24(); if(rc){printf("sample 147-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_25(); if(rc){printf("sample 147-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_26(); if(rc){printf("sample 147-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_27(); if(rc){printf("sample 147-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_28(); if(rc){printf("sample 159-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_29(); if(rc){printf("sample 159-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_30(); if(rc){printf("sample 159-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_31(); if(rc){printf("sample 159-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_32(); if(rc){printf("sample 243-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_33(); if(rc){printf("sample 243-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_34(); if(rc){printf("sample 243-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_35(); if(rc){printf("sample 243-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_36(); if(rc){printf("sample 255-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_37(); if(rc){printf("sample 255-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_38(); if(rc){printf("sample 255-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_39(); if(rc){printf("sample 255-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_40(); if(rc){printf("sample 315-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_41(); if(rc){printf("sample 315-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_42(); if(rc){printf("sample 315-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_43(); if(rc){printf("sample 315-raw-single-hc step %d\n",rc);return rc;}++tests;
rc=site_44(); if(rc){printf("sample 327-opt-module-hc step %d\n",rc);return rc;}++tests;
rc=site_45(); if(rc){printf("sample 327-opt-single-hc step %d\n",rc);return rc;}++tests;
rc=site_46(); if(rc){printf("sample 327-raw-module-hc step %d\n",rc);return rc;}++tests;
rc=site_47(); if(rc){printf("sample 327-raw-single-hc step %d\n",rc);return rc;}++tests;
printf("I386 OK %u checks\n",tests);return 0;}
