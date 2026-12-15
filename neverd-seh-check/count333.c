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
 uint32_t ld11016652,ld11057844,ld11057_normal650,ld11088846,ld11088_nested843,ld11088_normal845,ld11088_normal_normal651;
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
seh_cleanup1099:
            goto seh_cleanup1100;
seh_cleanup1100:
            if (((unsigned)frame0.var_mD8 != 0)) {
                goto seh_cleanup1101;
            } else {
                goto seh_cleanup1103;
            }
seh_cleanup1101:
            goto seh_cleanup1102;
seh_cleanup1102:
            goto seh_cleanup_done1110;
seh_cleanup1103:
            
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
            volatile unsigned char seh_inner_normal1112 = 0;
            __try {
                frame0.var_mDC = 1;
                ld11057844 = *((uint32_t volatile*)(&frame0.var_m20));
                frame0.var_m20 = (ld11057844 + 3);
                
#if __has_builtin(__builtin_ia32_fwait)
__builtin_ia32_fwait();
#else
__asm__ volatile("fwait" ::: "memory");
#endif
                seh_inner_normal1112 = 1;
            } __finally {
                if (!seh_inner_normal1112) {
seh_cleanup1113:
                    goto seh_cleanup1114;
seh_cleanup1114:
                    ld11088_nested843 = frame0.var_m20;
                    if (((unsigned)frame0.var_mDC != 0)) {
                        goto seh_cleanup1115;
                    } else {
                        goto seh_cleanup1117;
                    }
seh_cleanup1115:
                    goto seh_cleanup1116;
seh_cleanup1116:
                    goto seh_cleanup_done1118;
seh_cleanup1117:
                    frame0.var_m20 = (ld11088_nested843 + 5);
                    goto seh_cleanup1116;
seh_cleanup_done1118:;
                }
            }
            goto seh_cleanup1104;
seh_cleanup1104:
            frame0.var_mDC = 0;
            goto seh_cleanup1105;
seh_cleanup1105:
            ld11088_normal845 = frame0.var_m20;
            if (((unsigned)frame0.var_mDC != 0)) {
                goto seh_cleanup1106;
            } else {
                goto seh_cleanup1109;
            }
seh_cleanup1106:
            goto seh_cleanup1107;
seh_cleanup1107:
            goto seh_cleanup1108;
seh_cleanup1108:
            goto seh_cleanup1102;
seh_cleanup1109:
            frame0.var_m20 = (ld11088_normal845 + 5);
            goto seh_cleanup1107;
seh_cleanup_done1110:;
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
        ld11057_normal650 = *((uint32_t volatile*)(&frame0.var_m20));
        frame0.var_m20 = (ld11057_normal650 + 3);
        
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
seh_cleanup1121:
            goto seh_cleanup1122;
seh_cleanup1122:
            ld11088846 = frame0.var_m20;
            if (((unsigned)frame0.var_mDC != 0)) {
                goto seh_cleanup1123;
            } else {
                goto seh_cleanup1125;
            }
seh_cleanup1123:
            goto seh_cleanup1124;
seh_cleanup1124:
            goto seh_cleanup_done1126;
seh_cleanup1125:
            frame0.var_m20 = (ld11088846 + 5);
            goto seh_cleanup1124;
seh_cleanup_done1126:;
        }
    }
L_bb_670_normal:
    frame0.var_mDC = 0;
    goto L_bb_671_normal_normal;
L_bb_671_normal_normal:
    ld11088_normal_normal651 = frame0.var_m20;
    if (((unsigned)frame0.var_mDC != 0)) {
        goto L_bb_664_finally_after;
    } else {
        goto L_bb_672_normal_normal;
    }
L_bb_672_normal_normal:
    frame0.var_m20 = (ld11088_normal_normal651 + 5);
    goto L_bb_664_finally_after;
L_bb_664_finally_after:
    ld11016652 = frame0.var_m20;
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
 