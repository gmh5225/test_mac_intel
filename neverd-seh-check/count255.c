#include <stdint.h>
#define GetExceptionInformation() ((void*)__exception_info())
#define GetExceptionCode() __exception_code()
#define AbnormalTermination() __abnormal_termination()
__declspec(dllimport) void* __stdcall LoadLibraryA(const char*);
__declspec(dllimport) void* __stdcall GetProcAddress(void*,const char*);
__declspec(dllimport) void __stdcall RaiseException(unsigned,unsigned,unsigned,void*);
__declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned);
static uint8_t unk_400000[65536];

 __attribute__((optnone)) __declspec(noinline) int check(int mode) {
 volatile unsigned char neverd_seh_normal;
 volatile struct {unsigned var_mD8,var_mDC,var_m20;}frame0={0,0,0};
 volatile unsigned caught=0;
 uint32_t ld13564515,ld13601652,ld13601_normal516;
 __try {
 neverd_seh_normal = 0;
    __try {
        frame0.var_mD8 = 1;
        ld13564515 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13564515 + 1);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_803;
L_bb_803:
        if(mode==1) RaiseException(0xe0421001,0,0,0);
 frame0.var_mD8 = 0;
 if(mode==2) RaiseException(0xe0421001,0,0,0);
        neverd_seh_normal = 1;
        goto L_bb_804_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1063:
            goto seh_cleanup1064;
seh_cleanup1064:
            if (((unsigned)frame0.var_mD8 != 0)) {
                goto seh_cleanup1065;
            } else {
                goto seh_cleanup1067;
            }
seh_cleanup1065:
            goto seh_cleanup1066;
seh_cleanup1066:
            goto seh_cleanup_done1074;
seh_cleanup1067:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            volatile unsigned char seh_inner_normal1076 = 0;
            __try {
                frame0.var_mDC = 1;
                ld13601652 = *((uint32_t volatile*)(&frame0.var_m20));
                frame0.var_m20 = (ld13601652 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal1076 = 1;
            } __finally {
                if (!seh_inner_normal1076) {
seh_cleanup1077:
                    goto seh_cleanup1078;
seh_cleanup1078:
                    if (((unsigned)frame0.var_mDC != 0)) {
                        goto seh_cleanup1079;
                    } else {
                        goto seh_cleanup1081;
                    }
seh_cleanup1079:
                    goto seh_cleanup1080;
seh_cleanup1080:
                    goto seh_cleanup_done1082;
seh_cleanup1081:
                    frame0.var_m20 += 5;
                    goto seh_cleanup1080;
seh_cleanup_done1082:;
                }
            }
            goto seh_cleanup1068;
seh_cleanup1068:
            frame0.var_mDC = 0;
            goto seh_cleanup1069;
seh_cleanup1069:
            if (((unsigned)frame0.var_mDC != 0)) {
                goto seh_cleanup1070;
            } else {
                goto seh_cleanup1073;
            }
seh_cleanup1070:
            goto seh_cleanup1071;
seh_cleanup1071:
            goto seh_cleanup1072;
seh_cleanup1072:
            goto seh_cleanup1066;
seh_cleanup1073:
            frame0.var_m20 += 5;
            goto seh_cleanup1071;
seh_cleanup_done1074:;
        }
    }
L_bb_804_normal:
    if (((unsigned)frame0.var_mD8 != 0)) {
        goto L_bb_812;
    } else {
        goto L_bb_805_normal;
    }
L_bb_805_normal:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_806_normal;
L_bb_806_normal:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mDC = 1;
        ld13601_normal516 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld13601_normal516 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        if(mode==3) RaiseException(0xe0421001,0,0,0);
neverd_seh_normal = 1;
        goto L_bb_807_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1087:
            goto seh_cleanup1088;
seh_cleanup1088:
            if (((unsigned)frame0.var_mDC != 0)) {
                goto seh_cleanup1089;
            } else {
                goto seh_cleanup1091;
            }
seh_cleanup1089:
            goto seh_cleanup1090;
seh_cleanup1090:
            goto seh_cleanup_done1092;
seh_cleanup1091:
            frame0.var_m20 += 5;
            goto seh_cleanup1090;
seh_cleanup_done1092:;
        }
    }
L_bb_807_normal:
    frame0.var_mDC = 0;
    goto L_bb_808_normal_normal;
L_bb_808_normal_normal:
    if (((unsigned)frame0.var_mDC != 0)) {
        goto L_bb_812;
    } else {
        goto L_bb_809_normal_normal;
    }
L_bb_809_normal_normal:
    frame0.var_m20 += 5;
    goto L_bb_812;
L_bb_812:
    ;
 } __except(1) { caught=1; }
 if (caught!=(mode!=0))return 10+mode;
 if (frame0.var_m20!=(mode==1?1:mode==3?4:9))return 20+mode;
 if (frame0.var_mD8!=(mode==1) || frame0.var_mDC!=(mode==3))return 30+mode;
 return 0;
 }
 void mainCRTStartup(void) {
 for(unsigned j=0;j<64;j++)for(unsigned k=0;k<4;k++){
 int r=check(k); if(r) ExitProcess(r);
 }
 ExitProcess(0);
 }
 