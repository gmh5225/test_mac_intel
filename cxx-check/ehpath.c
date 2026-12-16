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
    _Alignas(16) struct frame_401530 {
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
    } stack_storage;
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
uint32_t expected = (uintptr_t)&stack_storage.var_m4C;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m5C;
stack_storage.var_m5C=expected;
stack_storage.var_m58=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m4C = 1;
                        __asm { fwait };
                        t238 = stack_storage.var_m5C;
                    } __finally {
                        /* finally handler @ 0x4039D1 */
                        stack_storage.var_m4C = stack_storage.var_m4C + 3;
                        t74_351 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_352 = stack_storage.var_m5C;
                        t74_353 = *(uint32_t *)((uint32_t)t74_352);
                        *(int32_t *)((uint32_t)t74_352) = t74_353 + t74_351;
                        stack_storage.var_m4C = stack_storage.var_m4C + 0xD;
                    }
                    v775 = (int32_t)stack_storage.var_m4C;
                    __asm { fwait };
                    v776 = v775;
                    v777 = t238;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v779 = stack_storage.var_m4C + 6;
                    stack_storage.var_m4C = v779;
                    v776 = v779;
                    v777 = stack_storage.var_m5C;
                }

if ((uint32_t)v777!=expected) return 1;
if(mode==2) return stack_storage.var_m5C==expected+delta ? 0 : 2;
if(stack_storage.var_m4C!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m4C = 1;
                        t74_359 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_360 = *(uint32_t *)((uint32_t)v777);
                        *(int32_t *)((uint32_t)v777) = t74_360 + t74_359;
                        stack_storage.var_m4C = stack_storage.var_m4C + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A7E */
                        t74_362 = stack_storage.var_m5C;
                        stack_storage.var_m4C = stack_storage.var_m4C + 3;
                        t74_365 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_366 = *(uint32_t *)((uint32_t)t74_362);
                        *(int32_t *)((uint32_t)t74_362) = t74_366 + t74_365;
                        stack_storage.var_m4C = stack_storage.var_m4C + 0xD;
                    }
                    v786 = (int32_t)stack_storage.var_m4C;
                    __asm { fwait };
                    v787 = v786;
                    v788 = v777;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v790 = stack_storage.var_m4C + 6;
                    stack_storage.var_m4C = v790;
                    v787 = v790;
                    v788 = stack_storage.var_m5C;
                }

if(stack_storage.var_m4C!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t74_372 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_373 = *(uint32_t *)((uint32_t)v788);
                        *(int32_t *)((uint32_t)v788) = t74_373 + t74_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B17 */
                        t74_375 = stack_storage.var_m5C;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m4C = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B40 */
                            t74_380 = stack_storage.var_m4C;
                            if (t74_380) {
                                stack_storage.var_m4C = t74_380 + 1;
                            }
                        }
                        stack_storage.var_m4C = stack_storage.var_m4C + 1;
                        t74_377 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_378 = *(uint32_t *)((uint32_t)t74_375);
                        *(int32_t *)((uint32_t)t74_375) = t74_378 + t74_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v800 = stack_storage.var_m4C + 1;
                    stack_storage.var_m4C = v800;
                    v801 = v800;
                    goto L_403B66;
                }
                v801 = (int32_t)stack_storage.var_m4C;
L_403B66:
                ;

if(stack_storage.var_m4C!=(fault?2u:1u+delta)){printf("observed %u expected %u\n",(unsigned)stack_storage.var_m4C,fault?2u:1u+delta);return 5;}
return 0;}
int main(void) {
  for(unsigned j=1;j<=16;++j) for(int mode=0;mode<3;++mode){
    int result=site_0(j,mode);
    if(result){printf("failed %u %d %d\n",j,mode,result);return result;}
  }
  printf("OK 48\n");return 0;
}
