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
struct { uint32_t var_m5C, var_m58, var_m4C; } stack_storage;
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
int32_t v774;
int32_t v776;
int32_t v777;
int32_t v778;
uint32_t v780;
int32_t v787;
int32_t v788;
int32_t v789;
uint32_t v791;
uint32_t v801;
int32_t v802;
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
                        v774 = stack_storage.var_m5C;
                    } __finally {
                        /* finally handler @ 0x4039D1 */
                        stack_storage.var_m4C = stack_storage.var_m4C + 3;
                        t74_351 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_352 = stack_storage.var_m5C;
                        t74_353 = *(uint32_t *)((uint32_t)t74_352);
                        *(int32_t *)((uint32_t)t74_352) = t74_353 + t74_351;
                        stack_storage.var_m4C = stack_storage.var_m4C + 0xD;
                    }
                    v776 = (int32_t)stack_storage.var_m4C;
                    __asm { fwait };
                    v777 = v776;
                    v778 = v774;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v780 = stack_storage.var_m4C + 6;
                    stack_storage.var_m4C = v780;
                    v777 = v780;
                    v778 = stack_storage.var_m5C;
                }

if ((uint32_t)v778!=expected) return 1;
if(mode==2) return stack_storage.var_m5C==expected+delta ? 0 : 2;
if(stack_storage.var_m4C!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m4C = 1;
                        t74_359 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_360 = *(uint32_t *)((uint32_t)v778);
                        *(int32_t *)((uint32_t)v778) = t74_360 + t74_359;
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
                    v787 = (int32_t)stack_storage.var_m4C;
                    __asm { fwait };
                    v788 = v787;
                    v789 = v778;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v791 = stack_storage.var_m4C + 6;
                    stack_storage.var_m4C = v791;
                    v788 = v791;
                    v789 = stack_storage.var_m5C;
                }

if(stack_storage.var_m4C!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t74_372 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_373 = *(uint32_t *)((uint32_t)v789);
                        *(int32_t *)((uint32_t)v789) = t74_373 + t74_372;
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
                    v801 = stack_storage.var_m4C + 1;
                    stack_storage.var_m4C = v801;
                    v802 = v801;
                    goto L_403B66;
                }
                v802 = (int32_t)stack_storage.var_m4C;
L_403B66:
                ;

if(stack_storage.var_m4C!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_1(uint32_t delta,int mode) {
struct { uint32_t var_m5C, var_m58, var_m4C; } stack_storage;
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
int32_t v774;
int32_t v776;
int32_t v777;
int32_t v778;
uint32_t v780;
int32_t v787;
int32_t v788;
int32_t v789;
uint32_t v791;
uint32_t v801;
int32_t v802;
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
                        v774 = stack_storage.var_m5C;
                    } __finally {
                        /* finally handler @ 0x4039D1 */
                        stack_storage.var_m4C = stack_storage.var_m4C + 3;
                        t74_351 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_352 = stack_storage.var_m5C;
                        t74_353 = *(uint32_t *)((uint32_t)t74_352);
                        *(int32_t *)((uint32_t)t74_352) = t74_353 + t74_351;
                        stack_storage.var_m4C = stack_storage.var_m4C + 0xD;
                    }
                    v776 = (int32_t)stack_storage.var_m4C;
                    __asm { fwait };
                    v777 = v776;
                    v778 = v774;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v780 = stack_storage.var_m4C + 6;
                    stack_storage.var_m4C = v780;
                    v777 = v780;
                    v778 = stack_storage.var_m5C;
                }

if ((uint32_t)v778!=expected) return 1;
if(mode==2) return stack_storage.var_m5C==expected+delta ? 0 : 2;
if(stack_storage.var_m4C!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m4C = 1;
                        t74_359 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_360 = *(uint32_t *)((uint32_t)v778);
                        *(int32_t *)((uint32_t)v778) = t74_360 + t74_359;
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
                    v787 = (int32_t)stack_storage.var_m4C;
                    __asm { fwait };
                    v788 = v787;
                    v789 = v778;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v791 = stack_storage.var_m4C + 6;
                    stack_storage.var_m4C = v791;
                    v788 = v791;
                    v789 = stack_storage.var_m5C;
                }

if(stack_storage.var_m4C!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t74_372 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_373 = *(uint32_t *)((uint32_t)v789);
                        *(int32_t *)((uint32_t)v789) = t74_373 + t74_372;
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
                    v801 = stack_storage.var_m4C + 1;
                    stack_storage.var_m4C = v801;
                    v802 = v801;
                    goto L_403B66;
                }
                v802 = (int32_t)stack_storage.var_m4C;
L_403B66:
                ;

if(stack_storage.var_m4C!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_2(uint32_t delta,int mode) {
struct { uint32_t var_m5C, var_m58, var_m4C; } stack_storage;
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
int32_t v774;
int32_t v776;
int32_t v777;
int32_t v778;
uint32_t v780;
int32_t v787;
int32_t v788;
int32_t v789;
uint32_t v791;
uint32_t v801;
int32_t v802;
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
                        v774 = stack_storage.var_m5C;
                    } __finally {
                        /* finally handler @ 0x4039D1 */
                        stack_storage.var_m4C = stack_storage.var_m4C + 3;
                        t74_351 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_352 = stack_storage.var_m5C;
                        t74_353 = *(uint32_t *)((uint32_t)t74_352);
                        *(int32_t *)((uint32_t)t74_352) = t74_353 + t74_351;
                        stack_storage.var_m4C = stack_storage.var_m4C + 0xD;
                    }
                    v776 = (int32_t)stack_storage.var_m4C;
                    __asm { fwait };
                    v777 = v776;
                    v778 = v774;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v780 = stack_storage.var_m4C + 6;
                    stack_storage.var_m4C = v780;
                    v777 = v780;
                    v778 = stack_storage.var_m5C;
                }

if ((uint32_t)v778!=expected) return 1;
if(mode==2) return stack_storage.var_m5C==expected+delta ? 0 : 2;
if(stack_storage.var_m4C!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m4C = 1;
                        t74_359 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_360 = *(uint32_t *)((uint32_t)v778);
                        *(int32_t *)((uint32_t)v778) = t74_360 + t74_359;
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
                    v787 = (int32_t)stack_storage.var_m4C;
                    __asm { fwait };
                    v788 = v787;
                    v789 = v778;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v791 = stack_storage.var_m4C + 6;
                    stack_storage.var_m4C = v791;
                    v788 = v791;
                    v789 = stack_storage.var_m5C;
                }

if(stack_storage.var_m4C!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t74_372 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_373 = *(uint32_t *)((uint32_t)v789);
                        *(int32_t *)((uint32_t)v789) = t74_373 + t74_372;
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
                    v801 = stack_storage.var_m4C + 1;
                    stack_storage.var_m4C = v801;
                    v802 = v801;
                    goto L_403B66;
                }
                v802 = (int32_t)stack_storage.var_m4C;
L_403B66:
                ;

if(stack_storage.var_m4C!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_3(uint32_t delta,int mode) {
struct { uint32_t var_m5C, var_m58, var_m4C; } stack_storage;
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
int32_t v774;
int32_t v776;
int32_t v777;
int32_t v778;
uint32_t v780;
int32_t v787;
int32_t v788;
int32_t v789;
uint32_t v791;
uint32_t v801;
int32_t v802;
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
                        v774 = stack_storage.var_m5C;
                    } __finally {
                        /* finally handler @ 0x4039D1 */
                        stack_storage.var_m4C = stack_storage.var_m4C + 3;
                        t74_351 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_352 = stack_storage.var_m5C;
                        t74_353 = *(uint32_t *)((uint32_t)t74_352);
                        *(int32_t *)((uint32_t)t74_352) = t74_353 + t74_351;
                        stack_storage.var_m4C = stack_storage.var_m4C + 0xD;
                    }
                    v776 = (int32_t)stack_storage.var_m4C;
                    __asm { fwait };
                    v777 = v776;
                    v778 = v774;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v780 = stack_storage.var_m4C + 6;
                    stack_storage.var_m4C = v780;
                    v777 = v780;
                    v778 = stack_storage.var_m5C;
                }

if ((uint32_t)v778!=expected) return 1;
if(mode==2) return stack_storage.var_m5C==expected+delta ? 0 : 2;
if(stack_storage.var_m4C!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m4C = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m4C = 1;
                        t74_359 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_360 = *(uint32_t *)((uint32_t)v778);
                        *(int32_t *)((uint32_t)v778) = t74_360 + t74_359;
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
                    v787 = (int32_t)stack_storage.var_m4C;
                    __asm { fwait };
                    v788 = v787;
                    v789 = v778;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v791 = stack_storage.var_m4C + 6;
                    stack_storage.var_m4C = v791;
                    v788 = v791;
                    v789 = stack_storage.var_m5C;
                }

if(stack_storage.var_m4C!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t74_372 = *(uint32_t *)((uint32_t)(stack_storage.var_m58));
                        t74_373 = *(uint32_t *)((uint32_t)v789);
                        *(int32_t *)((uint32_t)v789) = t74_373 + t74_372;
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
                    v801 = stack_storage.var_m4C + 1;
                    stack_storage.var_m4C = v801;
                    v802 = v801;
                    goto L_403B66;
                }
                v802 = (int32_t)stack_storage.var_m4C;
L_403B66:
                ;

if(stack_storage.var_m4C!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_4(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v768;
int32_t v770;
int32_t v771;
int32_t v772;
uint32_t v774;
int32_t v781;
int32_t v782;
int32_t v783;
uint32_t v785;
uint32_t v795;
int32_t v796;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v768 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4038D1 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_348 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_349 = stack_storage.var_m18;
                        t57_350 = *(uint32_t *)((uint32_t)t57_349);
                        *(int32_t *)((uint32_t)t57_349) = t57_350 + t57_348;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v770 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v771 = v770;
                    v772 = v768;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v774 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v774;
                    v771 = v774;
                    v772 = stack_storage.var_m18;
                }

if ((uint32_t)v772!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_356 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_357 = *(uint32_t *)((uint32_t)v772);
                        *(int32_t *)((uint32_t)v772) = t57_357 + t57_356;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40397E */
                        t57_359 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_362 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_363 = *(uint32_t *)((uint32_t)t57_359);
                        *(int32_t *)((uint32_t)t57_359) = t57_363 + t57_362;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v781 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v782 = v781;
                    v783 = v772;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v785 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v785;
                    v782 = v785;
                    v783 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_369 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_370 = *(uint32_t *)((uint32_t)v783);
                        *(int32_t *)((uint32_t)v783) = t57_370 + t57_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A17 */
                        t57_372 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A40 */
                            t57_377 = stack_storage.var_m8;
                            if (t57_377) {
                                stack_storage.var_m8 = t57_377 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_374 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_375 = *(uint32_t *)((uint32_t)t57_372);
                        *(int32_t *)((uint32_t)t57_372) = t57_375 + t57_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v795 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v795;
                    v796 = v795;
                    goto L_403A66;
                }
                v796 = (int32_t)stack_storage.var_m8;
L_403A66:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_5(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v768;
int32_t v770;
int32_t v771;
int32_t v772;
uint32_t v774;
int32_t v781;
int32_t v782;
int32_t v783;
uint32_t v785;
uint32_t v795;
int32_t v796;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v768 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4038D1 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_348 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_349 = stack_storage.var_m18;
                        t57_350 = *(uint32_t *)((uint32_t)t57_349);
                        *(int32_t *)((uint32_t)t57_349) = t57_350 + t57_348;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v770 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v771 = v770;
                    v772 = v768;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v774 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v774;
                    v771 = v774;
                    v772 = stack_storage.var_m18;
                }

if ((uint32_t)v772!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_356 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_357 = *(uint32_t *)((uint32_t)v772);
                        *(int32_t *)((uint32_t)v772) = t57_357 + t57_356;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40397E */
                        t57_359 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_362 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_363 = *(uint32_t *)((uint32_t)t57_359);
                        *(int32_t *)((uint32_t)t57_359) = t57_363 + t57_362;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v781 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v782 = v781;
                    v783 = v772;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v785 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v785;
                    v782 = v785;
                    v783 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_369 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_370 = *(uint32_t *)((uint32_t)v783);
                        *(int32_t *)((uint32_t)v783) = t57_370 + t57_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A17 */
                        t57_372 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A40 */
                            t57_377 = stack_storage.var_m8;
                            if (t57_377) {
                                stack_storage.var_m8 = t57_377 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_374 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_375 = *(uint32_t *)((uint32_t)t57_372);
                        *(int32_t *)((uint32_t)t57_372) = t57_375 + t57_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v795 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v795;
                    v796 = v795;
                    goto L_403A66;
                }
                v796 = (int32_t)stack_storage.var_m8;
L_403A66:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_6(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v768;
int32_t v770;
int32_t v771;
int32_t v772;
uint32_t v774;
int32_t v781;
int32_t v782;
int32_t v783;
uint32_t v785;
uint32_t v795;
int32_t v796;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v768 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4038D1 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_348 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_349 = stack_storage.var_m18;
                        t57_350 = *(uint32_t *)((uint32_t)t57_349);
                        *(int32_t *)((uint32_t)t57_349) = t57_350 + t57_348;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v770 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v771 = v770;
                    v772 = v768;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v774 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v774;
                    v771 = v774;
                    v772 = stack_storage.var_m18;
                }

if ((uint32_t)v772!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_356 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_357 = *(uint32_t *)((uint32_t)v772);
                        *(int32_t *)((uint32_t)v772) = t57_357 + t57_356;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40397E */
                        t57_359 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_362 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_363 = *(uint32_t *)((uint32_t)t57_359);
                        *(int32_t *)((uint32_t)t57_359) = t57_363 + t57_362;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v781 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v782 = v781;
                    v783 = v772;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v785 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v785;
                    v782 = v785;
                    v783 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_369 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_370 = *(uint32_t *)((uint32_t)v783);
                        *(int32_t *)((uint32_t)v783) = t57_370 + t57_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A17 */
                        t57_372 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A40 */
                            t57_377 = stack_storage.var_m8;
                            if (t57_377) {
                                stack_storage.var_m8 = t57_377 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_374 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_375 = *(uint32_t *)((uint32_t)t57_372);
                        *(int32_t *)((uint32_t)t57_372) = t57_375 + t57_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v795 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v795;
                    v796 = v795;
                    goto L_403A66;
                }
                v796 = (int32_t)stack_storage.var_m8;
L_403A66:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_7(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v768;
int32_t v770;
int32_t v771;
int32_t v772;
uint32_t v774;
int32_t v781;
int32_t v782;
int32_t v783;
uint32_t v785;
uint32_t v795;
int32_t v796;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v768 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4038D1 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_348 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_349 = stack_storage.var_m18;
                        t57_350 = *(uint32_t *)((uint32_t)t57_349);
                        *(int32_t *)((uint32_t)t57_349) = t57_350 + t57_348;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v770 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v771 = v770;
                    v772 = v768;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v774 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v774;
                    v771 = v774;
                    v772 = stack_storage.var_m18;
                }

if ((uint32_t)v772!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_356 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_357 = *(uint32_t *)((uint32_t)v772);
                        *(int32_t *)((uint32_t)v772) = t57_357 + t57_356;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40397E */
                        t57_359 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_362 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_363 = *(uint32_t *)((uint32_t)t57_359);
                        *(int32_t *)((uint32_t)t57_359) = t57_363 + t57_362;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v781 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v782 = v781;
                    v783 = v772;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v785 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v785;
                    v782 = v785;
                    v783 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_369 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_370 = *(uint32_t *)((uint32_t)v783);
                        *(int32_t *)((uint32_t)v783) = t57_370 + t57_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A17 */
                        t57_372 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A40 */
                            t57_377 = stack_storage.var_m8;
                            if (t57_377) {
                                stack_storage.var_m8 = t57_377 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_374 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_375 = *(uint32_t *)((uint32_t)t57_372);
                        *(int32_t *)((uint32_t)t57_372) = t57_375 + t57_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v795 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v795;
                    v796 = v795;
                    goto L_403A66;
                }
                v796 = (int32_t)stack_storage.var_m8;
L_403A66:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_8(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v772;
int32_t v774;
int32_t v775;
int32_t v776;
uint32_t v778;
int32_t v785;
int32_t v786;
int32_t v787;
uint32_t v789;
uint32_t v799;
int32_t v800;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v772 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4039C5 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_351 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_352 = stack_storage.var_m18;
                        t57_353 = *(uint32_t *)((uint32_t)t57_352);
                        *(int32_t *)((uint32_t)t57_352) = t57_353 + t57_351;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v774 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v775 = v774;
                    v776 = v772;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v778 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v778;
                    v775 = v778;
                    v776 = stack_storage.var_m18;
                }

if ((uint32_t)v776!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_359 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_360 = *(uint32_t *)((uint32_t)v776);
                        *(int32_t *)((uint32_t)v776) = t57_360 + t57_359;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A72 */
                        t57_362 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_365 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_366 = *(uint32_t *)((uint32_t)t57_362);
                        *(int32_t *)((uint32_t)t57_362) = t57_366 + t57_365;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v785 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v786 = v785;
                    v787 = v776;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v789 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v789;
                    v786 = v789;
                    v787 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_372 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_373 = *(uint32_t *)((uint32_t)v787);
                        *(int32_t *)((uint32_t)v787) = t57_373 + t57_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B0B */
                        t57_375 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B34 */
                            t57_380 = stack_storage.var_m8;
                            if (t57_380) {
                                stack_storage.var_m8 = t57_380 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_377 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_378 = *(uint32_t *)((uint32_t)t57_375);
                        *(int32_t *)((uint32_t)t57_375) = t57_378 + t57_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v799 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v799;
                    v800 = v799;
                    goto L_403B5A;
                }
                v800 = (int32_t)stack_storage.var_m8;
L_403B5A:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_9(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v772;
int32_t v774;
int32_t v775;
int32_t v776;
uint32_t v778;
int32_t v785;
int32_t v786;
int32_t v787;
uint32_t v789;
uint32_t v799;
int32_t v800;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v772 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4039C5 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_351 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_352 = stack_storage.var_m18;
                        t57_353 = *(uint32_t *)((uint32_t)t57_352);
                        *(int32_t *)((uint32_t)t57_352) = t57_353 + t57_351;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v774 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v775 = v774;
                    v776 = v772;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v778 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v778;
                    v775 = v778;
                    v776 = stack_storage.var_m18;
                }

if ((uint32_t)v776!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_359 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_360 = *(uint32_t *)((uint32_t)v776);
                        *(int32_t *)((uint32_t)v776) = t57_360 + t57_359;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A72 */
                        t57_362 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_365 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_366 = *(uint32_t *)((uint32_t)t57_362);
                        *(int32_t *)((uint32_t)t57_362) = t57_366 + t57_365;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v785 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v786 = v785;
                    v787 = v776;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v789 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v789;
                    v786 = v789;
                    v787 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_372 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_373 = *(uint32_t *)((uint32_t)v787);
                        *(int32_t *)((uint32_t)v787) = t57_373 + t57_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B0B */
                        t57_375 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B34 */
                            t57_380 = stack_storage.var_m8;
                            if (t57_380) {
                                stack_storage.var_m8 = t57_380 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_377 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_378 = *(uint32_t *)((uint32_t)t57_375);
                        *(int32_t *)((uint32_t)t57_375) = t57_378 + t57_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v799 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v799;
                    v800 = v799;
                    goto L_403B5A;
                }
                v800 = (int32_t)stack_storage.var_m8;
L_403B5A:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_10(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v772;
int32_t v774;
int32_t v775;
int32_t v776;
uint32_t v778;
int32_t v785;
int32_t v786;
int32_t v787;
uint32_t v789;
uint32_t v799;
int32_t v800;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v772 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4039C5 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_351 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_352 = stack_storage.var_m18;
                        t57_353 = *(uint32_t *)((uint32_t)t57_352);
                        *(int32_t *)((uint32_t)t57_352) = t57_353 + t57_351;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v774 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v775 = v774;
                    v776 = v772;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v778 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v778;
                    v775 = v778;
                    v776 = stack_storage.var_m18;
                }

if ((uint32_t)v776!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_359 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_360 = *(uint32_t *)((uint32_t)v776);
                        *(int32_t *)((uint32_t)v776) = t57_360 + t57_359;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A72 */
                        t57_362 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_365 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_366 = *(uint32_t *)((uint32_t)t57_362);
                        *(int32_t *)((uint32_t)t57_362) = t57_366 + t57_365;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v785 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v786 = v785;
                    v787 = v776;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v789 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v789;
                    v786 = v789;
                    v787 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_372 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_373 = *(uint32_t *)((uint32_t)v787);
                        *(int32_t *)((uint32_t)v787) = t57_373 + t57_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B0B */
                        t57_375 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B34 */
                            t57_380 = stack_storage.var_m8;
                            if (t57_380) {
                                stack_storage.var_m8 = t57_380 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_377 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_378 = *(uint32_t *)((uint32_t)t57_375);
                        *(int32_t *)((uint32_t)t57_375) = t57_378 + t57_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v799 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v799;
                    v800 = v799;
                    goto L_403B5A;
                }
                v800 = (int32_t)stack_storage.var_m8;
L_403B5A:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_11(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v772;
int32_t v774;
int32_t v775;
int32_t v776;
uint32_t v778;
int32_t v785;
int32_t v786;
int32_t v787;
uint32_t v789;
uint32_t v799;
int32_t v800;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v772 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4039C5 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_351 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_352 = stack_storage.var_m18;
                        t57_353 = *(uint32_t *)((uint32_t)t57_352);
                        *(int32_t *)((uint32_t)t57_352) = t57_353 + t57_351;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v774 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v775 = v774;
                    v776 = v772;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v778 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v778;
                    v775 = v778;
                    v776 = stack_storage.var_m18;
                }

if ((uint32_t)v776!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_359 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_360 = *(uint32_t *)((uint32_t)v776);
                        *(int32_t *)((uint32_t)v776) = t57_360 + t57_359;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A72 */
                        t57_362 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_365 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_366 = *(uint32_t *)((uint32_t)t57_362);
                        *(int32_t *)((uint32_t)t57_362) = t57_366 + t57_365;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v785 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v786 = v785;
                    v787 = v776;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v789 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v789;
                    v786 = v789;
                    v787 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_372 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_373 = *(uint32_t *)((uint32_t)v787);
                        *(int32_t *)((uint32_t)v787) = t57_373 + t57_372;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B0B */
                        t57_375 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B34 */
                            t57_380 = stack_storage.var_m8;
                            if (t57_380) {
                                stack_storage.var_m8 = t57_380 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_377 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_378 = *(uint32_t *)((uint32_t)t57_375);
                        *(int32_t *)((uint32_t)t57_375) = t57_378 + t57_377;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v799 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v799;
                    v800 = v799;
                    goto L_403B5A;
                }
                v800 = (int32_t)stack_storage.var_m8;
L_403B5A:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_12(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v766;
int32_t v768;
int32_t v769;
int32_t v770;
uint32_t v772;
int32_t v779;
int32_t v780;
int32_t v781;
uint32_t v783;
uint32_t v793;
int32_t v794;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v766 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4038DE */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t56_348 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_349 = stack_storage.var_m18;
                        t56_350 = *(uint32_t *)((uint32_t)t56_349);
                        *(int32_t *)((uint32_t)t56_349) = t56_350 + t56_348;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v768 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v769 = v768;
                    v770 = v766;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v772 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v772;
                    v769 = v772;
                    v770 = stack_storage.var_m18;
                }

if ((uint32_t)v770!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t56_356 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_357 = *(uint32_t *)((uint32_t)v770);
                        *(int32_t *)((uint32_t)v770) = t56_357 + t56_356;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40398B */
                        t56_359 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t56_362 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_363 = *(uint32_t *)((uint32_t)t56_359);
                        *(int32_t *)((uint32_t)t56_359) = t56_363 + t56_362;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v779 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v780 = v779;
                    v781 = v770;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v783 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v783;
                    v780 = v783;
                    v781 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t56_369 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_370 = *(uint32_t *)((uint32_t)v781);
                        *(int32_t *)((uint32_t)v781) = t56_370 + t56_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A24 */
                        t56_372 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A4D */
                            t56_377 = stack_storage.var_m8;
                            if (t56_377) {
                                stack_storage.var_m8 = t56_377 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t56_374 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_375 = *(uint32_t *)((uint32_t)t56_372);
                        *(int32_t *)((uint32_t)t56_372) = t56_375 + t56_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v793 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v793;
                    v794 = v793;
                    goto L_403A73;
                }
                v794 = (int32_t)stack_storage.var_m8;
L_403A73:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_13(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v766;
int32_t v768;
int32_t v769;
int32_t v770;
uint32_t v772;
int32_t v779;
int32_t v780;
int32_t v781;
uint32_t v783;
uint32_t v793;
int32_t v794;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v766 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4038DE */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t56_348 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_349 = stack_storage.var_m18;
                        t56_350 = *(uint32_t *)((uint32_t)t56_349);
                        *(int32_t *)((uint32_t)t56_349) = t56_350 + t56_348;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v768 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v769 = v768;
                    v770 = v766;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v772 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v772;
                    v769 = v772;
                    v770 = stack_storage.var_m18;
                }

if ((uint32_t)v770!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t56_356 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_357 = *(uint32_t *)((uint32_t)v770);
                        *(int32_t *)((uint32_t)v770) = t56_357 + t56_356;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40398B */
                        t56_359 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t56_362 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_363 = *(uint32_t *)((uint32_t)t56_359);
                        *(int32_t *)((uint32_t)t56_359) = t56_363 + t56_362;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v779 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v780 = v779;
                    v781 = v770;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v783 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v783;
                    v780 = v783;
                    v781 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t56_369 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_370 = *(uint32_t *)((uint32_t)v781);
                        *(int32_t *)((uint32_t)v781) = t56_370 + t56_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A24 */
                        t56_372 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A4D */
                            t56_377 = stack_storage.var_m8;
                            if (t56_377) {
                                stack_storage.var_m8 = t56_377 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t56_374 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_375 = *(uint32_t *)((uint32_t)t56_372);
                        *(int32_t *)((uint32_t)t56_372) = t56_375 + t56_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v793 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v793;
                    v794 = v793;
                    goto L_403A73;
                }
                v794 = (int32_t)stack_storage.var_m8;
L_403A73:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_14(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v766;
int32_t v768;
int32_t v769;
int32_t v770;
uint32_t v772;
int32_t v779;
int32_t v780;
int32_t v781;
uint32_t v783;
uint32_t v793;
int32_t v794;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v766 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4038DE */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t56_348 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_349 = stack_storage.var_m18;
                        t56_350 = *(uint32_t *)((uint32_t)t56_349);
                        *(int32_t *)((uint32_t)t56_349) = t56_350 + t56_348;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v768 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v769 = v768;
                    v770 = v766;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v772 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v772;
                    v769 = v772;
                    v770 = stack_storage.var_m18;
                }

if ((uint32_t)v770!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t56_356 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_357 = *(uint32_t *)((uint32_t)v770);
                        *(int32_t *)((uint32_t)v770) = t56_357 + t56_356;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40398B */
                        t56_359 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t56_362 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_363 = *(uint32_t *)((uint32_t)t56_359);
                        *(int32_t *)((uint32_t)t56_359) = t56_363 + t56_362;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v779 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v780 = v779;
                    v781 = v770;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v783 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v783;
                    v780 = v783;
                    v781 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t56_369 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_370 = *(uint32_t *)((uint32_t)v781);
                        *(int32_t *)((uint32_t)v781) = t56_370 + t56_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A24 */
                        t56_372 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A4D */
                            t56_377 = stack_storage.var_m8;
                            if (t56_377) {
                                stack_storage.var_m8 = t56_377 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t56_374 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_375 = *(uint32_t *)((uint32_t)t56_372);
                        *(int32_t *)((uint32_t)t56_372) = t56_375 + t56_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v793 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v793;
                    v794 = v793;
                    goto L_403A73;
                }
                v794 = (int32_t)stack_storage.var_m8;
L_403A73:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_15(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v766;
int32_t v768;
int32_t v769;
int32_t v770;
uint32_t v772;
int32_t v779;
int32_t v780;
int32_t v781;
uint32_t v783;
uint32_t v793;
int32_t v794;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v766 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4038DE */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t56_348 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_349 = stack_storage.var_m18;
                        t56_350 = *(uint32_t *)((uint32_t)t56_349);
                        *(int32_t *)((uint32_t)t56_349) = t56_350 + t56_348;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v768 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v769 = v768;
                    v770 = v766;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v772 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v772;
                    v769 = v772;
                    v770 = stack_storage.var_m18;
                }

if ((uint32_t)v770!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t56_356 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_357 = *(uint32_t *)((uint32_t)v770);
                        *(int32_t *)((uint32_t)v770) = t56_357 + t56_356;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x40398B */
                        t56_359 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t56_362 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_363 = *(uint32_t *)((uint32_t)t56_359);
                        *(int32_t *)((uint32_t)t56_359) = t56_363 + t56_362;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v779 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v780 = v779;
                    v781 = v770;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v783 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v783;
                    v780 = v783;
                    v781 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t56_369 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_370 = *(uint32_t *)((uint32_t)v781);
                        *(int32_t *)((uint32_t)v781) = t56_370 + t56_369;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A24 */
                        t56_372 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A4D */
                            t56_377 = stack_storage.var_m8;
                            if (t56_377) {
                                stack_storage.var_m8 = t56_377 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t56_374 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t56_375 = *(uint32_t *)((uint32_t)t56_372);
                        *(int32_t *)((uint32_t)t56_372) = t56_375 + t56_374;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v793 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v793;
                    v794 = v793;
                    goto L_403A73;
                }
                v794 = (int32_t)stack_storage.var_m8;
L_403A73:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_16(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v770;
int32_t v772;
int32_t v773;
int32_t v774;
uint32_t v776;
int32_t v783;
int32_t v784;
int32_t v785;
uint32_t v787;
uint32_t v797;
int32_t v798;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v770 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4039F7 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t58_350 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_351 = stack_storage.var_m18;
                        t58_352 = *(uint32_t *)((uint32_t)t58_351);
                        *(int32_t *)((uint32_t)t58_351) = t58_352 + t58_350;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v772 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v773 = v772;
                    v774 = v770;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v776 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v776;
                    v773 = v776;
                    v774 = stack_storage.var_m18;
                }

if ((uint32_t)v774!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t58_358 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_359 = *(uint32_t *)((uint32_t)v774);
                        *(int32_t *)((uint32_t)v774) = t58_359 + t58_358;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AA4 */
                        t58_361 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t58_364 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_365 = *(uint32_t *)((uint32_t)t58_361);
                        *(int32_t *)((uint32_t)t58_361) = t58_365 + t58_364;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v783 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v784 = v783;
                    v785 = v774;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v787 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v787;
                    v784 = v787;
                    v785 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t58_371 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_372 = *(uint32_t *)((uint32_t)v785);
                        *(int32_t *)((uint32_t)v785) = t58_372 + t58_371;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B3D */
                        t58_374 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B66 */
                            t58_379 = stack_storage.var_m8;
                            if (t58_379) {
                                stack_storage.var_m8 = t58_379 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t58_376 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_377 = *(uint32_t *)((uint32_t)t58_374);
                        *(int32_t *)((uint32_t)t58_374) = t58_377 + t58_376;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v797 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v797;
                    v798 = v797;
                    goto L_403B8C;
                }
                v798 = (int32_t)stack_storage.var_m8;
L_403B8C:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_17(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v770;
int32_t v772;
int32_t v773;
int32_t v774;
uint32_t v776;
int32_t v783;
int32_t v784;
int32_t v785;
uint32_t v787;
uint32_t v797;
int32_t v798;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v770 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4039F7 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t58_350 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_351 = stack_storage.var_m18;
                        t58_352 = *(uint32_t *)((uint32_t)t58_351);
                        *(int32_t *)((uint32_t)t58_351) = t58_352 + t58_350;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v772 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v773 = v772;
                    v774 = v770;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v776 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v776;
                    v773 = v776;
                    v774 = stack_storage.var_m18;
                }

if ((uint32_t)v774!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t58_358 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_359 = *(uint32_t *)((uint32_t)v774);
                        *(int32_t *)((uint32_t)v774) = t58_359 + t58_358;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AA4 */
                        t58_361 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t58_364 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_365 = *(uint32_t *)((uint32_t)t58_361);
                        *(int32_t *)((uint32_t)t58_361) = t58_365 + t58_364;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v783 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v784 = v783;
                    v785 = v774;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v787 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v787;
                    v784 = v787;
                    v785 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t58_371 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_372 = *(uint32_t *)((uint32_t)v785);
                        *(int32_t *)((uint32_t)v785) = t58_372 + t58_371;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B3D */
                        t58_374 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B66 */
                            t58_379 = stack_storage.var_m8;
                            if (t58_379) {
                                stack_storage.var_m8 = t58_379 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t58_376 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_377 = *(uint32_t *)((uint32_t)t58_374);
                        *(int32_t *)((uint32_t)t58_374) = t58_377 + t58_376;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v797 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v797;
                    v798 = v797;
                    goto L_403B8C;
                }
                v798 = (int32_t)stack_storage.var_m8;
L_403B8C:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_18(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v770;
int32_t v772;
int32_t v773;
int32_t v774;
uint32_t v776;
int32_t v783;
int32_t v784;
int32_t v785;
uint32_t v787;
uint32_t v797;
int32_t v798;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v770 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4039F7 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t58_350 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_351 = stack_storage.var_m18;
                        t58_352 = *(uint32_t *)((uint32_t)t58_351);
                        *(int32_t *)((uint32_t)t58_351) = t58_352 + t58_350;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v772 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v773 = v772;
                    v774 = v770;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v776 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v776;
                    v773 = v776;
                    v774 = stack_storage.var_m18;
                }

if ((uint32_t)v774!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t58_358 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_359 = *(uint32_t *)((uint32_t)v774);
                        *(int32_t *)((uint32_t)v774) = t58_359 + t58_358;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AA4 */
                        t58_361 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t58_364 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_365 = *(uint32_t *)((uint32_t)t58_361);
                        *(int32_t *)((uint32_t)t58_361) = t58_365 + t58_364;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v783 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v784 = v783;
                    v785 = v774;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v787 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v787;
                    v784 = v787;
                    v785 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t58_371 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_372 = *(uint32_t *)((uint32_t)v785);
                        *(int32_t *)((uint32_t)v785) = t58_372 + t58_371;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B3D */
                        t58_374 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B66 */
                            t58_379 = stack_storage.var_m8;
                            if (t58_379) {
                                stack_storage.var_m8 = t58_379 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t58_376 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_377 = *(uint32_t *)((uint32_t)t58_374);
                        *(int32_t *)((uint32_t)t58_374) = t58_377 + t58_376;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v797 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v797;
                    v798 = v797;
                    goto L_403B8C;
                }
                v798 = (int32_t)stack_storage.var_m8;
L_403B8C:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_19(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v770;
int32_t v772;
int32_t v773;
int32_t v774;
uint32_t v776;
int32_t v783;
int32_t v784;
int32_t v785;
uint32_t v787;
uint32_t v797;
int32_t v798;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v770 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x4039F7 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t58_350 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_351 = stack_storage.var_m18;
                        t58_352 = *(uint32_t *)((uint32_t)t58_351);
                        *(int32_t *)((uint32_t)t58_351) = t58_352 + t58_350;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v772 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v773 = v772;
                    v774 = v770;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v776 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v776;
                    v773 = v776;
                    v774 = stack_storage.var_m18;
                }

if ((uint32_t)v774!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t58_358 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_359 = *(uint32_t *)((uint32_t)v774);
                        *(int32_t *)((uint32_t)v774) = t58_359 + t58_358;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403AA4 */
                        t58_361 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t58_364 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_365 = *(uint32_t *)((uint32_t)t58_361);
                        *(int32_t *)((uint32_t)t58_361) = t58_365 + t58_364;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v783 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v784 = v783;
                    v785 = v774;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v787 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v787;
                    v784 = v787;
                    v785 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t58_371 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_372 = *(uint32_t *)((uint32_t)v785);
                        *(int32_t *)((uint32_t)v785) = t58_372 + t58_371;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403B3D */
                        t58_374 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403B66 */
                            t58_379 = stack_storage.var_m8;
                            if (t58_379) {
                                stack_storage.var_m8 = t58_379 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t58_376 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t58_377 = *(uint32_t *)((uint32_t)t58_374);
                        *(int32_t *)((uint32_t)t58_374) = t58_377 + t58_376;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v797 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v797;
                    v798 = v797;
                    goto L_403B8C;
                }
                v798 = (int32_t)stack_storage.var_m8;
L_403B8C:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_20(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v764;
int32_t v766;
int32_t v767;
int32_t v768;
uint32_t v770;
int32_t v777;
int32_t v778;
int32_t v779;
uint32_t v781;
uint32_t v791;
int32_t v792;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v764 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x403908 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_347 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_348 = stack_storage.var_m18;
                        t57_349 = *(uint32_t *)((uint32_t)t57_348);
                        *(int32_t *)((uint32_t)t57_348) = t57_349 + t57_347;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v766 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v767 = v766;
                    v768 = v764;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v770 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v770;
                    v767 = v770;
                    v768 = stack_storage.var_m18;
                }

if ((uint32_t)v768!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_355 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_356 = *(uint32_t *)((uint32_t)v768);
                        *(int32_t *)((uint32_t)v768) = t57_356 + t57_355;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4039B5 */
                        t57_358 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_361 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_362 = *(uint32_t *)((uint32_t)t57_358);
                        *(int32_t *)((uint32_t)t57_358) = t57_362 + t57_361;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v777 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v778 = v777;
                    v779 = v768;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v781 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v781;
                    v778 = v781;
                    v779 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_368 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_369 = *(uint32_t *)((uint32_t)v779);
                        *(int32_t *)((uint32_t)v779) = t57_369 + t57_368;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A4E */
                        t57_371 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A77 */
                            t57_376 = stack_storage.var_m8;
                            if (t57_376) {
                                stack_storage.var_m8 = t57_376 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_373 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_374 = *(uint32_t *)((uint32_t)t57_371);
                        *(int32_t *)((uint32_t)t57_371) = t57_374 + t57_373;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v791 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v791;
                    v792 = v791;
                    goto L_403A9D;
                }
                v792 = (int32_t)stack_storage.var_m8;
L_403A9D:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_21(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v764;
int32_t v766;
int32_t v767;
int32_t v768;
uint32_t v770;
int32_t v777;
int32_t v778;
int32_t v779;
uint32_t v781;
uint32_t v791;
int32_t v792;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v764 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x403908 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_347 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_348 = stack_storage.var_m18;
                        t57_349 = *(uint32_t *)((uint32_t)t57_348);
                        *(int32_t *)((uint32_t)t57_348) = t57_349 + t57_347;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v766 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v767 = v766;
                    v768 = v764;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v770 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v770;
                    v767 = v770;
                    v768 = stack_storage.var_m18;
                }

if ((uint32_t)v768!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_355 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_356 = *(uint32_t *)((uint32_t)v768);
                        *(int32_t *)((uint32_t)v768) = t57_356 + t57_355;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4039B5 */
                        t57_358 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_361 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_362 = *(uint32_t *)((uint32_t)t57_358);
                        *(int32_t *)((uint32_t)t57_358) = t57_362 + t57_361;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v777 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v778 = v777;
                    v779 = v768;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v781 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v781;
                    v778 = v781;
                    v779 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_368 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_369 = *(uint32_t *)((uint32_t)v779);
                        *(int32_t *)((uint32_t)v779) = t57_369 + t57_368;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A4E */
                        t57_371 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A77 */
                            t57_376 = stack_storage.var_m8;
                            if (t57_376) {
                                stack_storage.var_m8 = t57_376 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_373 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_374 = *(uint32_t *)((uint32_t)t57_371);
                        *(int32_t *)((uint32_t)t57_371) = t57_374 + t57_373;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v791 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v791;
                    v792 = v791;
                    goto L_403A9D;
                }
                v792 = (int32_t)stack_storage.var_m8;
L_403A9D:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_22(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v764;
int32_t v766;
int32_t v767;
int32_t v768;
uint32_t v770;
int32_t v777;
int32_t v778;
int32_t v779;
uint32_t v781;
uint32_t v791;
int32_t v792;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v764 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x403908 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_347 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_348 = stack_storage.var_m18;
                        t57_349 = *(uint32_t *)((uint32_t)t57_348);
                        *(int32_t *)((uint32_t)t57_348) = t57_349 + t57_347;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v766 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v767 = v766;
                    v768 = v764;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v770 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v770;
                    v767 = v770;
                    v768 = stack_storage.var_m18;
                }

if ((uint32_t)v768!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_355 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_356 = *(uint32_t *)((uint32_t)v768);
                        *(int32_t *)((uint32_t)v768) = t57_356 + t57_355;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4039B5 */
                        t57_358 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_361 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_362 = *(uint32_t *)((uint32_t)t57_358);
                        *(int32_t *)((uint32_t)t57_358) = t57_362 + t57_361;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v777 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v778 = v777;
                    v779 = v768;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v781 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v781;
                    v778 = v781;
                    v779 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_368 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_369 = *(uint32_t *)((uint32_t)v779);
                        *(int32_t *)((uint32_t)v779) = t57_369 + t57_368;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A4E */
                        t57_371 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A77 */
                            t57_376 = stack_storage.var_m8;
                            if (t57_376) {
                                stack_storage.var_m8 = t57_376 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_373 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_374 = *(uint32_t *)((uint32_t)t57_371);
                        *(int32_t *)((uint32_t)t57_371) = t57_374 + t57_373;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v791 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v791;
                    v792 = v791;
                    goto L_403A9D;
                }
                v792 = (int32_t)stack_storage.var_m8;
L_403A9D:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
ATTR static int site_23(uint32_t delta,int mode) {
struct { uint32_t var_m18, var_m14, var_m8; } stack_storage;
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
int32_t v764;
int32_t v766;
int32_t v767;
int32_t v768;
uint32_t v770;
int32_t v777;
int32_t v778;
int32_t v779;
uint32_t v781;
uint32_t v791;
int32_t v792;
uint32_t expected = (uintptr_t)&stack_storage.var_m8;
int fault=mode==1;
if(mode==2) expected=(uintptr_t)&stack_storage.var_m18;
stack_storage.var_m18=expected;
stack_storage.var_m14=fault?zero:(uintptr_t)&delta;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        __asm { fwait };
                        v764 = stack_storage.var_m18;
                    } __finally {
                        /* finally handler @ 0x403908 */
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_347 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_348 = stack_storage.var_m18;
                        t57_349 = *(uint32_t *)((uint32_t)t57_348);
                        *(int32_t *)((uint32_t)t57_348) = t57_349 + t57_347;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v766 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v767 = v766;
                    v768 = v764;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v770 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v770;
                    v767 = v770;
                    v768 = stack_storage.var_m18;
                }

if ((uint32_t)v768!=expected) return 1;
if(mode==2) return stack_storage.var_m18==expected+delta ? 0 : 2;
if(stack_storage.var_m8!=(fault?10u:17u+delta))return 3;
                stack_storage.var_m8 = 0;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        stack_storage.var_m8 = 1;
                        t57_355 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_356 = *(uint32_t *)((uint32_t)v768);
                        *(int32_t *)((uint32_t)v768) = t57_356 + t57_355;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x4039B5 */
                        t57_358 = stack_storage.var_m18;
                        stack_storage.var_m8 = stack_storage.var_m8 + 3;
                        t57_361 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_362 = *(uint32_t *)((uint32_t)t57_358);
                        *(int32_t *)((uint32_t)t57_358) = t57_362 + t57_361;
                        stack_storage.var_m8 = stack_storage.var_m8 + 0xD;
                    }
                    v777 = (int32_t)stack_storage.var_m8;
                    __asm { fwait };
                    v778 = v777;
                    v779 = v768;
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v781 = stack_storage.var_m8 + 6;
                    stack_storage.var_m8 = v781;
                    v778 = v781;
                    v779 = stack_storage.var_m18;
                }

if(stack_storage.var_m8!=(fault?10u:30u+2*delta))return 4;
                __asm { fwait };
                __try {
                    __asm { fwait };
                    __try {
                        t57_368 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_369 = *(uint32_t *)((uint32_t)v779);
                        *(int32_t *)((uint32_t)v779) = t57_369 + t57_368;
                        __asm { fwait };
                    } __finally {
                        /* finally handler @ 0x403A4E */
                        t57_371 = stack_storage.var_m18;
                        __asm { fwait };
                        __try {
                            stack_storage.var_m8 = 0;
                            __asm { fwait };
                        } __finally {
                            /* finally handler @ 0x403A77 */
                            t57_376 = stack_storage.var_m8;
                            if (t57_376) {
                                stack_storage.var_m8 = t57_376 + 1;
                            }
                        }
                        stack_storage.var_m8 = stack_storage.var_m8 + 1;
                        t57_373 = *(uint32_t *)((uint32_t)(stack_storage.var_m14));
                        t57_374 = *(uint32_t *)((uint32_t)t57_371);
                        *(int32_t *)((uint32_t)t57_371) = t57_374 + t57_373;
                    }
                    __asm { fwait };
                } __except (EXCEPTION_EXECUTE_HANDLER) {
                    v791 = stack_storage.var_m8 + 1;
                    stack_storage.var_m8 = v791;
                    v792 = v791;
                    goto L_403A9D;
                }
                v792 = (int32_t)stack_storage.var_m8;
L_403A9D:
                ;

if(stack_storage.var_m8!=(fault?2u:1u+delta)) return 5;
return 0;}
int main(void) { int rc; unsigned tests=0;
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_0(j+1,mode); if(rc){printf("sample 153-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_1(j+1,mode); if(rc){printf("sample 153-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_2(j+1,mode); if(rc){printf("sample 153-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_3(j+1,mode); if(rc){printf("sample 153-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_4(j+1,mode); if(rc){printf("sample 165-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_5(j+1,mode); if(rc){printf("sample 165-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_6(j+1,mode); if(rc){printf("sample 165-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_7(j+1,mode); if(rc){printf("sample 165-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_8(j+1,mode); if(rc){printf("sample 249-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_9(j+1,mode); if(rc){printf("sample 249-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_10(j+1,mode); if(rc){printf("sample 249-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_11(j+1,mode); if(rc){printf("sample 249-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_12(j+1,mode); if(rc){printf("sample 261-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_13(j+1,mode); if(rc){printf("sample 261-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_14(j+1,mode); if(rc){printf("sample 261-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_15(j+1,mode); if(rc){printf("sample 261-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_16(j+1,mode); if(rc){printf("sample 321-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_17(j+1,mode); if(rc){printf("sample 321-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_18(j+1,mode); if(rc){printf("sample 321-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_19(j+1,mode); if(rc){printf("sample 321-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_20(j+1,mode); if(rc){printf("sample 333-opt-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_21(j+1,mode); if(rc){printf("sample 333-opt-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_22(j+1,mode); if(rc){printf("sample 333-raw-module-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
for(unsigned j=0;j<16;j++)for(int mode=0;mode<3;mode++){
rc=site_23(j+1,mode); if(rc){printf("sample 333-raw-single-hc trial %u mode %d step %d\n",j,mode,rc);fflush(0);return rc;}++tests;}
printf("I386 OK %u checks\n",tests);return 0;}
