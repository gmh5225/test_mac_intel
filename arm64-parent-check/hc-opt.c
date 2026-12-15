// Windows ARM64. Extracted callback bodies from the public xcpt4 fixture.
// The driver supplies a controlled parent frame and requests real SEH dispatch.
#include <stdint.h>
#include <stdbool.h>
#include <windows.h>
#include <stdio.h>
#include <excpt.h>
#ifndef __clang__
#include <intrin.h>
#define __builtin_return_address(level) _ReturnAddress()
#endif
#ifndef _M_ARM64
#error ARM64 native compilation required
#endif
void sub_1400058C4(int64_t arg0, void* parent_X25) {
    *(int32_t *)parent_X25 = *(uint32_t *)parent_X25 + 5;
    return;
}
void sub_14000592C(int64_t arg0, void* parent_X25) {
    *(int32_t *)parent_X25 = *(uint32_t *)parent_X25 + 2;
    return;
}
void sub_140005948(int64_t arg0, void* parent_X25) {
    *(int32_t *)parent_X25 = *(uint32_t *)parent_X25 + 2;
    return;
}
void sub_140005964(int64_t arg0, void* parent_X25) {
    *(int32_t *)parent_X25 = *(uint32_t *)parent_X25 + 4;
    return;
}
void sub_1400059E0(int64_t arg0, void* parent_X25) {
    *(int32_t *)parent_X25 = *(uint32_t *)parent_X25 + 5;
    return;
}
void sub_140005A48(int64_t arg0, void* parent_X25) {
    *(int32_t *)parent_X25 = *(uint32_t *)parent_X25 + 2;
    return;
}
void sub_140005A64(int64_t arg0, void* parent_X25) {
    *(int32_t *)parent_X25 = *(uint32_t *)parent_X25 + 2;
    return;
}
void sub_140005A80(int64_t arg0, void* parent_X25) {
    *(int32_t *)parent_X25 = *(uint32_t *)parent_X25 + 4;
    return;
}
void sub_140005AFC(int64_t arg0, void* parent_X25) {
    *(int32_t *)parent_X25 = *(uint32_t *)parent_X25 + 5;
    return;
}
int32_t sub_140005C0C(int64_t arg0, void* parent_X25) {
    return *(uint32_t *)parent_X25;
}
int32_t sub_140005C70(int64_t arg0, void* parent_X25) {
    return *(uint32_t *)parent_X25;
}
int32_t sub_140005C84(int64_t arg0, void* parent_X25) {
    return *(uint32_t *)parent_X25 - 3;
}

typedef struct { uint32_t var_m1D0; uint32_t guard[95]; uint32_t fp; } Words;
#define TEST_EXCEPTION 0xe0437777u
static __declspec(noinline) void dispatch(void) {
    RaiseException(TEST_EXCEPTION, 0, 0, NULL);
}

static __declspec(noinline) int test_5C0C(uint32_t value) {
    Words stack_storage = {0};
    stack_storage.var_m1D0 = value;
    stack_storage.fp = 42;
    volatile int observed = -10;
    __try {
        __try {
            dispatch();
            observed = -1;
        } __except (stack_storage.var_m1D0) {
            observed = 1;
        }
    } __except (GetExceptionCode() == TEST_EXCEPTION ? 1 : 0) {
        observed = 0;
    }
    if (stack_storage.var_m1D0 != value || stack_storage.fp != 42) return -11;
    return observed;
}

static __declspec(noinline) int test_5C70(uint32_t value) {
    Words stack_storage = {0};
    stack_storage.var_m1D0 = value;
    stack_storage.fp = 42;
    volatile int observed = -10;
    __try {
        __try {
            dispatch();
            observed = -1;
        } __except (stack_storage.var_m1D0) {
            observed = 1;
        }
    } __except (GetExceptionCode() == TEST_EXCEPTION ? 1 : 0) {
        observed = 0;
    }
    if (stack_storage.var_m1D0 != value || stack_storage.fp != 42) return -11;
    return observed;
}

static __declspec(noinline) int test_5C84(uint32_t value) {
    Words stack_storage = {0};
    stack_storage.var_m1D0 = value;
    stack_storage.fp = 42;
    volatile int observed = -10;
    __try {
        __try {
            dispatch();
            observed = -1;
        } __except (stack_storage.var_m1D0 - 3) {
            observed = 1;
        }
    } __except (GetExceptionCode() == TEST_EXCEPTION ? 1 : 0) {
        observed = 0;
    }
    if (stack_storage.var_m1D0 != value || stack_storage.fp != 42) return -11;
    return observed;
}

static __declspec(noinline) int cleanup_0(uint32_t value, int abnormal) {
    Words stack_storage = {0};
    stack_storage.var_m1D0 = value;
    stack_storage.fp = 42;
    volatile unsigned trace = 0;
    volatile int caught = 0;
    __try {
        __try {
            if (abnormal) dispatch();
        } __finally {
            if (AbnormalTermination()) {
                sub_1400058C4(1, &stack_storage.var_m1D0);
                trace = trace * 10 + 1;
            }
        }
    } __except (GetExceptionCode() == TEST_EXCEPTION ? 1 : 0) {
        caught = 1;
    }
    return caught == abnormal && trace == (abnormal ? 1 : 0) &&
        stack_storage.var_m1D0 == value + (abnormal ? 5U : 0) && stack_storage.fp == 42;
}

static __declspec(noinline) int cleanup_1(uint32_t value, int abnormal) {
    Words stack_storage = {0};
    stack_storage.var_m1D0 = value;
    stack_storage.fp = 42;
    volatile unsigned trace = 0;
    volatile int caught = 0;
    __try {
        __try {
            if (abnormal) dispatch();
        } __finally {
            if (AbnormalTermination()) {
                sub_14000592C(1, &stack_storage.var_m1D0);
                trace = trace * 10 + 1;
            }
        }
    } __except (GetExceptionCode() == TEST_EXCEPTION ? 1 : 0) {
        caught = 1;
    }
    return caught == abnormal && trace == (abnormal ? 1 : 0) &&
        stack_storage.var_m1D0 == value + (abnormal ? 2U : 0) && stack_storage.fp == 42;
}

static __declspec(noinline) int cleanup_2(uint32_t value, int abnormal) {
    Words stack_storage = {0};
    stack_storage.var_m1D0 = value;
    stack_storage.fp = 42;
    volatile unsigned trace = 0;
    volatile int caught = 0;
    __try {
        __try {
            __try {
            if (abnormal) dispatch();
        } __finally {
            if (AbnormalTermination()) {
                sub_140005948(1, &stack_storage.var_m1D0);
                trace = trace * 10 + 1;
            }
        }
        } __finally {
            if (AbnormalTermination()) {
                sub_140005964(1, &stack_storage.var_m1D0);
                trace = trace * 10 + 2;
            }
        }
    } __except (GetExceptionCode() == TEST_EXCEPTION ? 1 : 0) {
        caught = 1;
    }
    return caught == abnormal && trace == (abnormal ? 12 : 0) &&
        stack_storage.var_m1D0 == value + (abnormal ? 6U : 0) && stack_storage.fp == 42;
}

static __declspec(noinline) int cleanup_3(uint32_t value, int abnormal) {
    Words stack_storage = {0};
    stack_storage.var_m1D0 = value;
    stack_storage.fp = 42;
    volatile unsigned trace = 0;
    volatile int caught = 0;
    __try {
        __try {
            if (abnormal) dispatch();
        } __finally {
            if (AbnormalTermination()) {
                sub_1400059E0(1, &stack_storage.var_m1D0);
                trace = trace * 10 + 1;
            }
        }
    } __except (GetExceptionCode() == TEST_EXCEPTION ? 1 : 0) {
        caught = 1;
    }
    return caught == abnormal && trace == (abnormal ? 1 : 0) &&
        stack_storage.var_m1D0 == value + (abnormal ? 5U : 0) && stack_storage.fp == 42;
}

static __declspec(noinline) int cleanup_4(uint32_t value, int abnormal) {
    Words stack_storage = {0};
    stack_storage.var_m1D0 = value;
    stack_storage.fp = 42;
    volatile unsigned trace = 0;
    volatile int caught = 0;
    __try {
        __try {
            if (abnormal) dispatch();
        } __finally {
            if (AbnormalTermination()) {
                sub_140005A48(1, &stack_storage.var_m1D0);
                trace = trace * 10 + 1;
            }
        }
    } __except (GetExceptionCode() == TEST_EXCEPTION ? 1 : 0) {
        caught = 1;
    }
    return caught == abnormal && trace == (abnormal ? 1 : 0) &&
        stack_storage.var_m1D0 == value + (abnormal ? 2U : 0) && stack_storage.fp == 42;
}

static __declspec(noinline) int cleanup_5(uint32_t value, int abnormal) {
    Words stack_storage = {0};
    stack_storage.var_m1D0 = value;
    stack_storage.fp = 42;
    volatile unsigned trace = 0;
    volatile int caught = 0;
    __try {
        __try {
            __try {
            if (abnormal) dispatch();
        } __finally {
            if (AbnormalTermination()) {
                sub_140005A64(1, &stack_storage.var_m1D0);
                trace = trace * 10 + 1;
            }
        }
        } __finally {
            if (AbnormalTermination()) {
                sub_140005A80(1, &stack_storage.var_m1D0);
                trace = trace * 10 + 2;
            }
        }
    } __except (GetExceptionCode() == TEST_EXCEPTION ? 1 : 0) {
        caught = 1;
    }
    return caught == abnormal && trace == (abnormal ? 12 : 0) &&
        stack_storage.var_m1D0 == value + (abnormal ? 6U : 0) && stack_storage.fp == 42;
}

static __declspec(noinline) int cleanup_6(uint32_t value, int abnormal) {
    Words stack_storage = {0};
    stack_storage.var_m1D0 = value;
    stack_storage.fp = 42;
    volatile unsigned trace = 0;
    volatile int caught = 0;
    __try {
        __try {
            if (abnormal) dispatch();
        } __finally {
            if (AbnormalTermination()) {
                sub_140005AFC(1, &stack_storage.var_m1D0);
                trace = trace * 10 + 1;
            }
        }
    } __except (GetExceptionCode() == TEST_EXCEPTION ? 1 : 0) {
        caught = 1;
    }
    return caught == abnormal && trace == (abnormal ? 1 : 0) &&
        stack_storage.var_m1D0 == value + (abnormal ? 5U : 0) && stack_storage.fp == 42;
}

int main(void) {
    uint32_t words[] = {0, 1, 2, 3, 4, 0x7fffffffU, 0x80000000U, 0xffffffffU};
    for (int i = 0; i != 8; ++i) {
        uint32_t w = words[i];
        int result;
        result = test_5C0C(w);
        if (result != ((int32_t)(w - 0U) > 0 ? 1 : (int32_t)(w - 0U) < 0 ? -1 : 0)) {
            printf("FILTER 5C0C word %u result %d\n", w, result);
            return 1;
        }
        result = test_5C70(w);
        if (result != ((int32_t)(w - 0U) > 0 ? 1 : (int32_t)(w - 0U) < 0 ? -1 : 0)) {
            printf("FILTER 5C70 word %u result %d\n", w, result);
            return 1;
        }
        result = test_5C84(w);
        if (result != ((int32_t)(w - 3U) > 0 ? 1 : (int32_t)(w - 3U) < 0 ? -1 : 0)) {
            printf("FILTER 5C84 word %u result %d\n", w, result);
            return 1;
        }
        if (!cleanup_0(w, 0) || !cleanup_0(w, 1)) {
            printf("CLEANUP 0 word %u\n", w);
            return 2;
        }
        if (!cleanup_1(w, 0) || !cleanup_1(w, 1)) {
            printf("CLEANUP 1 word %u\n", w);
            return 2;
        }
        if (!cleanup_2(w, 0) || !cleanup_2(w, 1)) {
            printf("CLEANUP 2 word %u\n", w);
            return 2;
        }
        if (!cleanup_3(w, 0) || !cleanup_3(w, 1)) {
            printf("CLEANUP 3 word %u\n", w);
            return 2;
        }
        if (!cleanup_4(w, 0) || !cleanup_4(w, 1)) {
            printf("CLEANUP 4 word %u\n", w);
            return 2;
        }
        if (!cleanup_5(w, 0) || !cleanup_5(w, 1)) {
            printf("CLEANUP 5 word %u\n", w);
            return 2;
        }
        if (!cleanup_6(w, 0) || !cleanup_6(w, 1)) {
            printf("CLEANUP 6 word %u\n", w);
            return 2;
        }
    }
    puts("ARM64 OK hc opt 24 filters 112 cleanup sequences");
    return 0;
}
