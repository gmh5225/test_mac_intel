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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F3 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B2 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404558 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404576 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_1(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F3 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B2 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404558 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404576 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_2(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F3 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B2 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404558 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404576 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_3(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F3 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B2 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404558 */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404576 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_4(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404298 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404357 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043FD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40441B */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_5(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404298 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404357 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043FD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40441B */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_6(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404298 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404357 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043FD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40441B */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_7(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404298 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404357 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043FD */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40441B */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_8(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F5 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B4 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40455A */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404578 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_9(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F5 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B4 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40455A */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404578 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_10(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F5 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B4 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40455A */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404578 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_11(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F5 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B4 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40455A */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404578 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_12(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4042AA */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404369 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40440F */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40442D */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_13(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4042AA */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404369 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40440F */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40442D */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_14(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4042AA */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404369 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40440F */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40442D */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_15(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4042AA */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404369 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40440F */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40442D */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_16(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F5 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B4 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40455A */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404578 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_17(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F5 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B4 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40455A */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404578 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_18(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F5 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B4 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40455A */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404578 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_19(uint32_t delta,int mode) {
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
uint32_t t81_607;
uint32_t t81_609;
uint32_t t81_618;
uint32_t t81_620;
uint32_t t81_625;
uint32_t t81_627;
uint32_t t81_635;
uint32_t t81_637;
uint32_t t81_641;
uint32_t t81_643;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m64;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m6C;
stack_storage->var_m6C=expected;
stack_storage->var_m70=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4043F5 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_607 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_609 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_607 + t81_609;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(mode==2) return stack_storage->var_m6C==expected+delta ? 0 : 2;
if(stack_storage->var_m64!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m64 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_618 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_620 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_618 + t81_620;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4044B4 */
            stack_storage->var_m64 = stack_storage->var_m64 + 3;
            t81_625 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_627 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_625 + t81_627;
            stack_storage->var_m64 = stack_storage->var_m64 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 6;
    }

if(stack_storage->var_m64!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t81_635 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_637 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_635 + t81_637;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40455A */
            __asm { fwait };
            __try {
                stack_storage->var_m64 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x404578 */
                if ((int32_t)stack_storage->var_m64) {
                    stack_storage->var_m64 = stack_storage->var_m64 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m64 = stack_storage->var_m64 + 1;
            t81_641 = *(uint32_t *)((uint32_t)(stack_storage->var_m6C));
            t81_643 = *(uint32_t *)((uint32_t)(stack_storage->var_m70));
            *(int32_t *)((uint32_t)(stack_storage->var_m6C)) = t81_641 + t81_643;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m64 = stack_storage->var_m64 + 1;
    }

if(stack_storage->var_m64!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m64,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_20(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4042AA */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404369 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40440F */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40442D */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_21(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4042AA */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404369 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40440F */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40442D */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_22(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4042AA */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404369 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40440F */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40442D */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
ATTR static int site_23(uint32_t delta,int mode) {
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
uint32_t t79_604;
uint32_t t79_606;
uint32_t t79_615;
uint32_t t79_617;
uint32_t t79_622;
uint32_t t79_624;
uint32_t t79_632;
uint32_t t79_634;
uint32_t t79_638;
uint32_t t79_640;
if ((uintptr_t)stack_storage & 15) return 6;
uint32_t expected = (uintptr_t)&stack_storage->var_m20;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage->var_m28;
stack_storage->var_m28=expected;
stack_storage->var_m2C=fault?zero:(uintptr_t)&delta;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x4042AA */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_604 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_606 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_604 + t79_606;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(mode==2) return stack_storage->var_m28==expected+delta ? 0 : 2;
if(stack_storage->var_m20!=(fault?10u:17u+delta))return 3;
    stack_storage->var_m20 = 0;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_615 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_617 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_615 + t79_617;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x404369 */
            stack_storage->var_m20 = stack_storage->var_m20 + 3;
            t79_622 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_624 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_622 + t79_624;
            stack_storage->var_m20 = stack_storage->var_m20 + 0xD;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 6;
    }

if(stack_storage->var_m20!=(fault?10u:30u+2*delta))return 4;
    __asm { fwait };
    __try {
        __asm { fwait };
        __try {
            t79_632 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_634 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_632 + t79_634;
            __asm { fwait };
        } __finally {
            /* finally handler @ 0x40440F */
            __asm { fwait };
            __try {
                stack_storage->var_m20 = 0;
                __asm { fwait };
            } __finally {
                /* finally handler @ 0x40442D */
                if ((int32_t)stack_storage->var_m20) {
                    stack_storage->var_m20 = stack_storage->var_m20 + 1;
                }
            }
#if defined(__clang__) && defined(_MSC_VER)
            __asm__ __volatile__("" ::: "memory");
#endif
            stack_storage->var_m20 = stack_storage->var_m20 + 1;
            t79_638 = *(uint32_t *)((uint32_t)(stack_storage->var_m28));
            t79_640 = *(uint32_t *)((uint32_t)(stack_storage->var_m2C));
            *(int32_t *)((uint32_t)(stack_storage->var_m28)) = t79_638 + t79_640;
        }
        __asm { fwait };
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        stack_storage->var_m20 = stack_storage->var_m20 + 1;
    }

if(stack_storage->var_m20!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage->var_m20,fault?2u:1u+delta);return 5;}
return 0;}
int main(void) { int rc; unsigned tests=0;
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 0 mode %d\n",mode);fflush(0);} rc=site_0(j+1,mode); if(rc){printf("sample 147-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 1 mode %d\n",mode);fflush(0);} rc=site_1(j+1,mode); if(rc){printf("sample 147-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 2 mode %d\n",mode);fflush(0);} rc=site_2(j+1,mode); if(rc){printf("sample 147-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 3 mode %d\n",mode);fflush(0);} rc=site_3(j+1,mode); if(rc){printf("sample 147-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 4 mode %d\n",mode);fflush(0);} rc=site_4(j+1,mode); if(rc){printf("sample 159-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 5 mode %d\n",mode);fflush(0);} rc=site_5(j+1,mode); if(rc){printf("sample 159-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 6 mode %d\n",mode);fflush(0);} rc=site_6(j+1,mode); if(rc){printf("sample 159-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 7 mode %d\n",mode);fflush(0);} rc=site_7(j+1,mode); if(rc){printf("sample 159-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 8 mode %d\n",mode);fflush(0);} rc=site_8(j+1,mode); if(rc){printf("sample 243-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 9 mode %d\n",mode);fflush(0);} rc=site_9(j+1,mode); if(rc){printf("sample 243-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 10 mode %d\n",mode);fflush(0);} rc=site_10(j+1,mode); if(rc){printf("sample 243-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 11 mode %d\n",mode);fflush(0);} rc=site_11(j+1,mode); if(rc){printf("sample 243-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 12 mode %d\n",mode);fflush(0);} rc=site_12(j+1,mode); if(rc){printf("sample 255-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 13 mode %d\n",mode);fflush(0);} rc=site_13(j+1,mode); if(rc){printf("sample 255-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 14 mode %d\n",mode);fflush(0);} rc=site_14(j+1,mode); if(rc){printf("sample 255-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 15 mode %d\n",mode);fflush(0);} rc=site_15(j+1,mode); if(rc){printf("sample 255-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 16 mode %d\n",mode);fflush(0);} rc=site_16(j+1,mode); if(rc){printf("sample 315-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 17 mode %d\n",mode);fflush(0);} rc=site_17(j+1,mode); if(rc){printf("sample 315-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 18 mode %d\n",mode);fflush(0);} rc=site_18(j+1,mode); if(rc){printf("sample 315-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 19 mode %d\n",mode);fflush(0);} rc=site_19(j+1,mode); if(rc){printf("sample 315-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 20 mode %d\n",mode);fflush(0);} rc=site_20(j+1,mode); if(rc){printf("sample 327-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 21 mode %d\n",mode);fflush(0);} rc=site_21(j+1,mode); if(rc){printf("sample 327-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 22 mode %d\n",mode);fflush(0);} rc=site_22(j+1,mode); if(rc){printf("sample 327-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
if(!j){printf("trial 23 mode %d\n",mode);fflush(0);} rc=site_23(j+1,mode); if(rc){printf("sample 327-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
printf("I386 OK %u checks\n",tests);return 0;}
