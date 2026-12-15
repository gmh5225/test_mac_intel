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
 uint32_t ld10907642,ld10948835,ld10948_normal640,ld10979837,ld10979_nested834,ld10979_normal836,ld10979_normal_normal641;
 __try {
 neverd_seh_normal = 0;
    __try {
        frame0.var_mD8 = 1;
        frame0.var_m20 = 1;
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        goto L_bb_664;
L_bb_664:
        if(mode==1) RaiseException(0xe0421001,0,0,0);
 frame0.var_mD8 = 0;
 if(mode==2) RaiseException(0xe0421001,0,0,0);
        neverd_seh_normal = 1;
        goto L_bb_667_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1092:
            goto seh_cleanup1093;
seh_cleanup1093:
            if (((unsigned)frame0.var_mD8 != 0)) {
                goto seh_cleanup1094;
            } else {
                goto seh_cleanup1096;
            }
seh_cleanup1094:
            goto seh_cleanup1095;
seh_cleanup1095:
            goto seh_cleanup_done1103;
seh_cleanup1096:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            volatile unsigned char seh_inner_normal1105 = 0;
            __try {
                frame0.var_mDC = 1;
                ld10948835 = *((uint32_t volatile*)(&frame0.var_m20));
                frame0.var_m20 = (ld10948835 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal1105 = 1;
            } __finally {
                if (!seh_inner_normal1105) {
seh_cleanup1106:
                    goto seh_cleanup1107;
seh_cleanup1107:
                    ld10979_nested834 = frame0.var_m20;
                    if (((unsigned)frame0.var_mDC != 0)) {
                        goto seh_cleanup1108;
                    } else {
                        goto seh_cleanup1110;
                    }
seh_cleanup1108:
                    goto seh_cleanup1109;
seh_cleanup1109:
                    goto seh_cleanup_done1111;
seh_cleanup1110:
                    frame0.var_m20 = (ld10979_nested834 + 5);
                    goto seh_cleanup1109;
seh_cleanup_done1111:;
                }
            }
            goto seh_cleanup1097;
seh_cleanup1097:
            frame0.var_mDC = 0;
            goto seh_cleanup1098;
seh_cleanup1098:
            ld10979_normal836 = frame0.var_m20;
            if (((unsigned)frame0.var_mDC != 0)) {
                goto seh_cleanup1099;
            } else {
                goto seh_cleanup1102;
            }
seh_cleanup1099:
            goto seh_cleanup1100;
seh_cleanup1100:
            goto seh_cleanup1101;
seh_cleanup1101:
            goto seh_cleanup1095;
seh_cleanup1102:
            frame0.var_m20 = (ld10979_normal836 + 5);
            goto seh_cleanup1100;
seh_cleanup_done1103:;
        }
    }
L_bb_667_normal:
    if (((unsigned)frame0.var_mD8 != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_668_normal;
    }
L_bb_668_normal:
    
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
    goto L_bb_669_normal;
L_bb_669_normal:
    neverd_seh_normal = 0;
    __try {
        frame0.var_mDC = 1;
        ld10948_normal640 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld10948_normal640 + 3);
        
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
        if(mode==3) RaiseException(0xe0421001,0,0,0);
neverd_seh_normal = 1;
        goto L_bb_670_normal;
    } __finally {
        if (!neverd_seh_normal) {
seh_cleanup1114:
            goto seh_cleanup1115;
seh_cleanup1115:
            ld10979837 = frame0.var_m20;
            if (((unsigned)frame0.var_mDC != 0)) {
                goto seh_cleanup1116;
            } else {
                goto seh_cleanup1118;
            }
seh_cleanup1116:
            goto seh_cleanup1117;
seh_cleanup1117:
            goto seh_cleanup_done1119;
seh_cleanup1118:
            frame0.var_m20 = (ld10979837 + 5);
            goto seh_cleanup1117;
seh_cleanup_done1119:;
        }
    }
L_bb_670_normal:
    frame0.var_mDC = 0;
    goto L_bb_671_normal_normal;
L_bb_671_normal_normal:
    ld10979_normal_normal641 = frame0.var_m20;
    if (((unsigned)frame0.var_mDC != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_672_normal_normal;
    }
L_bb_672_normal_normal:
    frame0.var_m20 = (ld10979_normal_normal641 + 5);
    goto L_bb_664_finally_after;
L_bb_664_finally_after:
    ld10907642 = frame0.var_m20;
    goto L_bb_665;
L_bb_665:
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
 