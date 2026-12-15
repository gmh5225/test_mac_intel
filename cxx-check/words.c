// Win64 test43 at the shared return label. Excerpts of MIT NeverSight/testbins xcpt4.
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
static unsigned calls, actual;
static char text[128];
static __declspec(noinline) uint64_t record(uintptr_t fmt,uint32_t value,...) {
    ++calls;actual=value;
    return snprintf(text,sizeof(text),(const char*)fmt,(int)value);
}
static char unk_140001000[0x7000];
#define sub_140002F40(fmt,...) record((uintptr_t)(fmt),__VA_ARGS__)
#define sub_140002F30(fmt,...) record((uintptr_t)(fmt),__VA_ARGS__)

static __declspec(noinline) void site_0(uint32_t count){
struct { uint32_t var_m1F8; } stack_storage = { count };
int64_t v622;
L_1400023BC:
            ;
            v622 = stack_storage.var_m1F8;
            if ((int32_t)v622 != 0xB) {
                sub_140002F40((int64_t)(uintptr_t)("failed, count = %d\n"), v622, 0, 0);
            } else {
                sub_140002F40((int64_t)(uintptr_t)("succeeded\n"), v622, 0, 0);
            }
    return;
}
static __declspec(noinline) void site_1(uint32_t count){
struct { uint32_t var_m1F8; } stack_storage = { count };
int64_t v622;
L_1400023BC:
            ;
            v622 = stack_storage.var_m1F8;
            if ((int32_t)v622 != 0xB) {
                sub_140002F40("failed, count = %d\n", v622);
            } else {
                sub_140002F40("succeeded\n", v622);
            }
    return;
}
static __declspec(noinline) void site_2(uint32_t count){
struct { uint32_t var_m1F8; } stack_storage = { count };
int64_t v622;
L_1400023BC:
            ;
            v622 = stack_storage.var_m1F8;
            if ((int32_t)v622 != 0xB) {
                sub_140002F40((int64_t)(uintptr_t)("failed, count = %d\n"), v622, 0, 0);
            } else {
                sub_140002F40((int64_t)(uintptr_t)("succeeded\n"), v622, 0, 0);
            }
    return;
}
static __declspec(noinline) void site_3(uint32_t count){
struct { uint32_t var_m1F8; } stack_storage = { count };
int64_t v622;
L_1400023BC:
            ;
            v622 = stack_storage.var_m1F8;
            if ((int32_t)v622 != 0xB) {
                sub_140002F40("failed, count = %d\n", v622);
            } else {
                sub_140002F40("succeeded\n", v622);
            }
    return;
}
static __declspec(noinline) void site_4(uint32_t count){
uint64_t call9700436;
uint32_t ld9668435;
void *memptr9355419=&count;

L_bb_307:
    ld9668435 = *(uint32_t *)memptr9355419;
    call9700436 = sub_140002F40((((unsigned)ld9668435 == 0xB) ? (uint64_t)(uintptr_t)("succeeded\n") : (uint64_t)(uintptr_t)("failed, count = %d\n")), (uint64_t)((uint32_t)(ld9668435)), 0, 0);
    return;
}
static __declspec(noinline) void site_5(uint32_t count){
uint64_t call9801336;
uint64_t call9819337;
uint32_t ld9789_pr609=count;
strcpy(unk_140001000+0x6270,"failed, count = %d\n");
strcpy(unk_140001000+0x6288,"succeeded\n");

L_bb_306:
    if (((unsigned)ld9789_pr609 == 0xB)) {
        goto L_bb_308;
    } else {
        goto L_bb_307;
    }
L_bb_307:
    call9801336 = sub_140002F40((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x6270ULL), (uint64_t)((uint32_t)(ld9789_pr609)));
    goto L_bb_309;
L_bb_308:
    call9819337 = sub_140002F40((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x6288ULL), 0xB);
    goto L_bb_309;
L_bb_309:
    return;
}
static __declspec(noinline) void site_6(uint32_t count){
uint64_t call9681990;
uint64_t call9700991;
uint32_t ld9668988;
uint64_t zext9669989;
uint32_t stack[10]={0}; stack[8]=count;
uintptr_t RSP_71_0942=(uintptr_t)stack;

L_bb_307:
    ld9668988 = *(uint32_t *)((void*)(RSP_71_0942 + 0x20));
    zext9669989 = (uint64_t)((uint32_t)(ld9668988));
    if (((unsigned)ld9668988 == 0xB)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    call9681990 = sub_140002F40((uint64_t)(uintptr_t)("failed, count = %d\n"), zext9669989, 0, 0);
    goto L_bb_310;
L_bb_309:
    call9700991 = sub_140002F40((uint64_t)(uintptr_t)("succeeded\n"), zext9669989, 0, 0);
    goto L_bb_310;
L_bb_310:
    return;
}
static __declspec(noinline) void site_7(uint32_t count){
uint64_t call9801990;
uint64_t call9819991;
uint32_t ld9789988;
uint64_t zext9790989;
uint32_t stack[10]={0}; stack[8]=count;
uintptr_t RSP_71_0942=(uintptr_t)stack;
strcpy(unk_140001000+0x6270,"failed, count = %d\n");
strcpy(unk_140001000+0x6288,"succeeded\n");

L_bb_306:
    ld9789988 = *(uint32_t *)((void*)(RSP_71_0942 + 0x20));
    zext9790989 = (uint64_t)((uint32_t)(ld9789988));
    if (((unsigned)ld9789988 == 0xB)) {
        goto L_bb_308;
    } else {
        goto L_bb_307;
    }
L_bb_307:
    call9801990 = sub_140002F40((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x6270ULL), zext9790989);
    goto L_bb_309;
L_bb_308:
    call9819991 = sub_140002F40((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x6288ULL), zext9790989);
    goto L_bb_309;
L_bb_309:
    return;
}
static __declspec(noinline) void site_8(uint32_t count){
struct { uint32_t var_m1E8; } stack_storage = { count };
int64_t v620;
L_1400023AC:
            ;
            v620 = stack_storage.var_m1E8;
            if ((int32_t)v620 != 0xB) {
                sub_140002F30((int64_t)(uintptr_t)("failed, count = %d\n"), v620, 0, 0);
            } else {
                sub_140002F30((int64_t)(uintptr_t)("succeeded\n"), v620, 0, 0);
            }
    return;
}
static __declspec(noinline) void site_9(uint32_t count){
struct { uint32_t var_m1E8; } stack_storage = { count };
int64_t v620;
L_1400023AC:
            ;
            v620 = stack_storage.var_m1E8;
            if ((int32_t)v620 != 0xB) {
                sub_140002F30("failed, count = %d\n", v620);
            } else {
                sub_140002F30("succeeded\n", v620);
            }
    return;
}
static __declspec(noinline) void site_10(uint32_t count){
struct { uint32_t var_m1E8; } stack_storage = { count };
int64_t v620;
L_1400023AC:
            ;
            v620 = stack_storage.var_m1E8;
            if ((int32_t)v620 != 0xB) {
                sub_140002F30((int64_t)(uintptr_t)("failed, count = %d\n"), v620, 0, 0);
            } else {
                sub_140002F30((int64_t)(uintptr_t)("succeeded\n"), v620, 0, 0);
            }
    return;
}
static __declspec(noinline) void site_11(uint32_t count){
struct { uint32_t var_m1E8; } stack_storage = { count };
int64_t v620;
L_1400023AC:
            ;
            v620 = stack_storage.var_m1E8;
            if ((int32_t)v620 != 0xB) {
                sub_140002F30("failed, count = %d\n", v620);
            } else {
                sub_140002F30("succeeded\n", v620);
            }
    return;
}
static __declspec(noinline) void site_12(uint32_t count){
uint64_t call9703435;
uint32_t ld9671434;
void *memptr9357418=&count;

L_bb_307:
    ld9671434 = *(uint32_t *)memptr9357418;
    call9703435 = sub_140002F30((((unsigned)ld9671434 == 0xB) ? (uint64_t)(uintptr_t)("succeeded\n") : (uint64_t)(uintptr_t)("failed, count = %d\n")), (uint64_t)((uint32_t)(ld9671434)), 0, 0);
    return;
}
static __declspec(noinline) void site_13(uint32_t count){
uint64_t call9805335;
uint64_t call9823336;
uint32_t ld9793_pr606=count;
strcpy(unk_140001000+0x5270,"failed, count = %d\n");
strcpy(unk_140001000+0x5288,"succeeded\n");

L_bb_306:
    if (((unsigned)ld9793_pr606 == 0xB)) {
        goto L_bb_308;
    } else {
        goto L_bb_307;
    }
L_bb_307:
    call9805335 = sub_140002F30((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x5270ULL), (uint64_t)((uint32_t)(ld9793_pr606)));
    goto L_bb_309;
L_bb_308:
    call9823336 = sub_140002F30((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x5288ULL), 0xB);
    goto L_bb_309;
L_bb_309:
    return;
}
static __declspec(noinline) void site_14(uint32_t count){
uint64_t call9684989;
uint64_t call9703990;
uint32_t ld9671987;
uint64_t zext9672988;
uint32_t stack[10]={0}; stack[8]=count;
uintptr_t RSP_71_0941=(uintptr_t)stack;

L_bb_307:
    ld9671987 = *(uint32_t *)((void*)(RSP_71_0941 + 0x20));
    zext9672988 = (uint64_t)((uint32_t)(ld9671987));
    if (((unsigned)ld9671987 == 0xB)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    call9684989 = sub_140002F30((uint64_t)(uintptr_t)("failed, count = %d\n"), zext9672988, 0, 0);
    goto L_bb_310;
L_bb_309:
    call9703990 = sub_140002F30((uint64_t)(uintptr_t)("succeeded\n"), zext9672988, 0, 0);
    goto L_bb_310;
L_bb_310:
    return;
}
static __declspec(noinline) void site_15(uint32_t count){
uint64_t call9805989;
uint64_t call9823990;
uint32_t ld9793987;
uint64_t zext9794988;
uint32_t stack[10]={0}; stack[8]=count;
uintptr_t RSP_71_0941=(uintptr_t)stack;
strcpy(unk_140001000+0x5270,"failed, count = %d\n");
strcpy(unk_140001000+0x5288,"succeeded\n");

L_bb_306:
    ld9793987 = *(uint32_t *)((void*)(RSP_71_0941 + 0x20));
    zext9794988 = (uint64_t)((uint32_t)(ld9793987));
    if (((unsigned)ld9793987 == 0xB)) {
        goto L_bb_308;
    } else {
        goto L_bb_307;
    }
L_bb_307:
    call9805989 = sub_140002F30((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x5270ULL), zext9794988);
    goto L_bb_309;
L_bb_308:
    call9823990 = sub_140002F30((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x5288ULL), zext9794988);
    goto L_bb_309;
L_bb_309:
    return;
}
static __declspec(noinline) void site_16(uint32_t count){
struct { uint32_t var_m1F8; } stack_storage = { count };
int64_t v622;
L_1400023BC:
            ;
            v622 = stack_storage.var_m1F8;
            if ((int32_t)v622 != 0xB) {
                sub_140002F40((int64_t)(uintptr_t)("failed, count = %d\n"), v622, 0, 0);
            } else {
                sub_140002F40((int64_t)(uintptr_t)("succeeded\n"), v622, 0, 0);
            }
    return;
}
static __declspec(noinline) void site_17(uint32_t count){
struct { uint32_t var_m1F8; } stack_storage = { count };
int64_t v622;
L_1400023BC:
            ;
            v622 = stack_storage.var_m1F8;
            if ((int32_t)v622 != 0xB) {
                sub_140002F40("failed, count = %d\n", v622);
            } else {
                sub_140002F40("succeeded\n", v622);
            }
    return;
}
static __declspec(noinline) void site_18(uint32_t count){
struct { uint32_t var_m1F8; } stack_storage = { count };
int64_t v622;
L_1400023BC:
            ;
            v622 = stack_storage.var_m1F8;
            if ((int32_t)v622 != 0xB) {
                sub_140002F40((int64_t)(uintptr_t)("failed, count = %d\n"), v622, 0, 0);
            } else {
                sub_140002F40((int64_t)(uintptr_t)("succeeded\n"), v622, 0, 0);
            }
    return;
}
static __declspec(noinline) void site_19(uint32_t count){
struct { uint32_t var_m1F8; } stack_storage = { count };
int64_t v622;
L_1400023BC:
            ;
            v622 = stack_storage.var_m1F8;
            if ((int32_t)v622 != 0xB) {
                sub_140002F40("failed, count = %d\n", v622);
            } else {
                sub_140002F40("succeeded\n", v622);
            }
    return;
}
static __declspec(noinline) void site_20(uint32_t count){
uint64_t call9700436;
uint32_t ld9668435;
void *memptr9355419=&count;

L_bb_307:
    ld9668435 = *(uint32_t *)memptr9355419;
    call9700436 = sub_140002F40((((unsigned)ld9668435 == 0xB) ? (uint64_t)(uintptr_t)("succeeded\n") : (uint64_t)(uintptr_t)("failed, count = %d\n")), (uint64_t)((uint32_t)(ld9668435)), 0, 0);
    return;
}
static __declspec(noinline) void site_21(uint32_t count){
uint64_t call9801336;
uint64_t call9819337;
uint32_t ld9789_pr609=count;
strcpy(unk_140001000+0x6270,"failed, count = %d\n");
strcpy(unk_140001000+0x6288,"succeeded\n");

L_bb_306:
    if (((unsigned)ld9789_pr609 == 0xB)) {
        goto L_bb_308;
    } else {
        goto L_bb_307;
    }
L_bb_307:
    call9801336 = sub_140002F40((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x6270ULL), (uint64_t)((uint32_t)(ld9789_pr609)));
    goto L_bb_309;
L_bb_308:
    call9819337 = sub_140002F40((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x6288ULL), 0xB);
    goto L_bb_309;
L_bb_309:
    return;
}
static __declspec(noinline) void site_22(uint32_t count){
uint64_t call9681990;
uint64_t call9700991;
uint32_t ld9668988;
uint64_t zext9669989;
uint32_t stack[10]={0}; stack[8]=count;
uintptr_t RSP_71_0942=(uintptr_t)stack;

L_bb_307:
    ld9668988 = *(uint32_t *)((void*)(RSP_71_0942 + 0x20));
    zext9669989 = (uint64_t)((uint32_t)(ld9668988));
    if (((unsigned)ld9668988 == 0xB)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    call9681990 = sub_140002F40((uint64_t)(uintptr_t)("failed, count = %d\n"), zext9669989, 0, 0);
    goto L_bb_310;
L_bb_309:
    call9700991 = sub_140002F40((uint64_t)(uintptr_t)("succeeded\n"), zext9669989, 0, 0);
    goto L_bb_310;
L_bb_310:
    return;
}
static __declspec(noinline) void site_23(uint32_t count){
uint64_t call9801990;
uint64_t call9819991;
uint32_t ld9789988;
uint64_t zext9790989;
uint32_t stack[10]={0}; stack[8]=count;
uintptr_t RSP_71_0942=(uintptr_t)stack;
strcpy(unk_140001000+0x6270,"failed, count = %d\n");
strcpy(unk_140001000+0x6288,"succeeded\n");

L_bb_306:
    ld9789988 = *(uint32_t *)((void*)(RSP_71_0942 + 0x20));
    zext9790989 = (uint64_t)((uint32_t)(ld9789988));
    if (((unsigned)ld9789988 == 0xB)) {
        goto L_bb_308;
    } else {
        goto L_bb_307;
    }
L_bb_307:
    call9801990 = sub_140002F40((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x6270ULL), zext9790989);
    goto L_bb_309;
L_bb_308:
    call9819991 = sub_140002F40((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x6288ULL), zext9790989);
    goto L_bb_309;
L_bb_309:
    return;
}
static __declspec(noinline) void site_24(uint32_t count){
struct { uint32_t var_m1E8; } stack_storage = { count };
int64_t v620;
L_1400023AC:
            ;
            v620 = stack_storage.var_m1E8;
            if ((int32_t)v620 != 0xB) {
                sub_140002F30((int64_t)(uintptr_t)("failed, count = %d\n"), v620, 0, 0);
            } else {
                sub_140002F30((int64_t)(uintptr_t)("succeeded\n"), v620, 0, 0);
            }
    return;
}
static __declspec(noinline) void site_25(uint32_t count){
struct { uint32_t var_m1E8; } stack_storage = { count };
int64_t v620;
L_1400023AC:
            ;
            v620 = stack_storage.var_m1E8;
            if ((int32_t)v620 != 0xB) {
                sub_140002F30("failed, count = %d\n", v620);
            } else {
                sub_140002F30("succeeded\n", v620);
            }
    return;
}
static __declspec(noinline) void site_26(uint32_t count){
struct { uint32_t var_m1E8; } stack_storage = { count };
int64_t v620;
L_1400023AC:
            ;
            v620 = stack_storage.var_m1E8;
            if ((int32_t)v620 != 0xB) {
                sub_140002F30((int64_t)(uintptr_t)("failed, count = %d\n"), v620, 0, 0);
            } else {
                sub_140002F30((int64_t)(uintptr_t)("succeeded\n"), v620, 0, 0);
            }
    return;
}
static __declspec(noinline) void site_27(uint32_t count){
struct { uint32_t var_m1E8; } stack_storage = { count };
int64_t v620;
L_1400023AC:
            ;
            v620 = stack_storage.var_m1E8;
            if ((int32_t)v620 != 0xB) {
                sub_140002F30("failed, count = %d\n", v620);
            } else {
                sub_140002F30("succeeded\n", v620);
            }
    return;
}
static __declspec(noinline) void site_28(uint32_t count){
uint64_t call9703435;
uint32_t ld9671434;
void *memptr9357418=&count;

L_bb_307:
    ld9671434 = *(uint32_t *)memptr9357418;
    call9703435 = sub_140002F30((((unsigned)ld9671434 == 0xB) ? (uint64_t)(uintptr_t)("succeeded\n") : (uint64_t)(uintptr_t)("failed, count = %d\n")), (uint64_t)((uint32_t)(ld9671434)), 0, 0);
    return;
}
static __declspec(noinline) void site_29(uint32_t count){
uint64_t call9805335;
uint64_t call9823336;
uint32_t ld9793_pr606=count;
strcpy(unk_140001000+0x5270,"failed, count = %d\n");
strcpy(unk_140001000+0x5288,"succeeded\n");

L_bb_306:
    if (((unsigned)ld9793_pr606 == 0xB)) {
        goto L_bb_308;
    } else {
        goto L_bb_307;
    }
L_bb_307:
    call9805335 = sub_140002F30((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x5270ULL), (uint64_t)((uint32_t)(ld9793_pr606)));
    goto L_bb_309;
L_bb_308:
    call9823336 = sub_140002F30((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x5288ULL), 0xB);
    goto L_bb_309;
L_bb_309:
    return;
}
static __declspec(noinline) void site_30(uint32_t count){
uint64_t call9684989;
uint64_t call9703990;
uint32_t ld9671987;
uint64_t zext9672988;
uint32_t stack[10]={0}; stack[8]=count;
uintptr_t RSP_71_0941=(uintptr_t)stack;

L_bb_307:
    ld9671987 = *(uint32_t *)((void*)(RSP_71_0941 + 0x20));
    zext9672988 = (uint64_t)((uint32_t)(ld9671987));
    if (((unsigned)ld9671987 == 0xB)) {
        goto L_bb_309;
    } else {
        goto L_bb_308;
    }
L_bb_308:
    call9684989 = sub_140002F30((uint64_t)(uintptr_t)("failed, count = %d\n"), zext9672988, 0, 0);
    goto L_bb_310;
L_bb_309:
    call9703990 = sub_140002F30((uint64_t)(uintptr_t)("succeeded\n"), zext9672988, 0, 0);
    goto L_bb_310;
L_bb_310:
    return;
}
static __declspec(noinline) void site_31(uint32_t count){
uint64_t call9805989;
uint64_t call9823990;
uint32_t ld9793987;
uint64_t zext9794988;
uint32_t stack[10]={0}; stack[8]=count;
uintptr_t RSP_71_0941=(uintptr_t)stack;
strcpy(unk_140001000+0x5270,"failed, count = %d\n");
strcpy(unk_140001000+0x5288,"succeeded\n");

L_bb_306:
    ld9793987 = *(uint32_t *)((void*)(RSP_71_0941 + 0x20));
    zext9794988 = (uint64_t)((uint32_t)(ld9793987));
    if (((unsigned)ld9793987 == 0xB)) {
        goto L_bb_308;
    } else {
        goto L_bb_307;
    }
L_bb_307:
    call9805989 = sub_140002F30((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x5270ULL), zext9794988);
    goto L_bb_309;
L_bb_308:
    call9823990 = sub_140002F30((uint64_t)(void*)(void*)(uintptr_t)((uint64_t)(uintptr_t)(unk_140001000) + 0x5288ULL), zext9794988);
    goto L_bb_309;
L_bb_309:
    return;
}
int main(void) {
    static const uint32_t values[]={11,0,1,3,6,10,12,42,127,255,65535,0x80000000u,0xffffffffu,0x7fffffffu,0xcafebabeu,0x22334455u};
    for(int i=0;i<16;i++) {
        uint32_t count=values[i];
        char ref[128];snprintf(ref,sizeof(ref),count==11?"succeeded\n":"failed, count = %d\n",(int)count);

calls=0; site_0(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 273-hc-opt-module %u %s\n",count,text);return 1;}
calls=0; site_1(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 273-hc-opt-single %u %s\n",count,text);return 1;}
calls=0; site_2(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 273-hc-raw-module %u %s\n",count,text);return 1;}
calls=0; site_3(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 273-hc-raw-single %u %s\n",count,text);return 1;}
calls=0; site_4(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 273-llvm-opt-module %u %s\n",count,text);return 1;}
calls=0; site_5(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 273-llvm-opt-single %u %s\n",count,text);return 1;}
calls=0; site_6(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 273-llvm-raw-module %u %s\n",count,text);return 1;}
calls=0; site_7(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 273-llvm-raw-single %u %s\n",count,text);return 1;}
calls=0; site_8(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 285-hc-opt-module %u %s\n",count,text);return 1;}
calls=0; site_9(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 285-hc-opt-single %u %s\n",count,text);return 1;}
calls=0; site_10(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 285-hc-raw-module %u %s\n",count,text);return 1;}
calls=0; site_11(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 285-hc-raw-single %u %s\n",count,text);return 1;}
calls=0; site_12(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 285-llvm-opt-module %u %s\n",count,text);return 1;}
calls=0; site_13(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 285-llvm-opt-single %u %s\n",count,text);return 1;}
calls=0; site_14(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 285-llvm-raw-module %u %s\n",count,text);return 1;}
calls=0; site_15(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 285-llvm-raw-single %u %s\n",count,text);return 1;}
calls=0; site_16(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 297-hc-opt-module %u %s\n",count,text);return 1;}
calls=0; site_17(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 297-hc-opt-single %u %s\n",count,text);return 1;}
calls=0; site_18(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 297-hc-raw-module %u %s\n",count,text);return 1;}
calls=0; site_19(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 297-hc-raw-single %u %s\n",count,text);return 1;}
calls=0; site_20(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 297-llvm-opt-module %u %s\n",count,text);return 1;}
calls=0; site_21(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 297-llvm-opt-single %u %s\n",count,text);return 1;}
calls=0; site_22(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 297-llvm-raw-module %u %s\n",count,text);return 1;}
calls=0; site_23(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 297-llvm-raw-single %u %s\n",count,text);return 1;}
calls=0; site_24(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 309-hc-opt-module %u %s\n",count,text);return 1;}
calls=0; site_25(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 309-hc-opt-single %u %s\n",count,text);return 1;}
calls=0; site_26(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 309-hc-raw-module %u %s\n",count,text);return 1;}
calls=0; site_27(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 309-hc-raw-single %u %s\n",count,text);return 1;}
calls=0; site_28(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 309-llvm-opt-module %u %s\n",count,text);return 1;}
calls=0; site_29(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 309-llvm-opt-single %u %s\n",count,text);return 1;}
calls=0; site_30(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 309-llvm-raw-module %u %s\n",count,text);return 1;}
calls=0; site_31(count); if(calls!=1||actual!=count||strcmp(text,ref)){printf("FAIL 309-llvm-raw-single %u %s\n",count,text);return 1;}
}puts("WIN64 OK 512 checks");return 0;}
