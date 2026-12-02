#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdint.h>
#include <stdio.h>

struct observation {
    uintptr_t fixed, before_raise, resumed, resumed_fp;
};
extern int observe_range_stack(unsigned extra, struct observation *result);

int main(void) {
    USHORT process = 0, native = 0;
    if (!IsWow64Process2(GetCurrentProcess(), &process, &native) ||
        process != IMAGE_FILE_MACHINE_UNKNOWN || native != IMAGE_FILE_MACHINE_AMD64)
        return 1;
    for (unsigned extra = 0; extra <= 48; extra += 16) {
        struct observation state = {0};
        if (!observe_range_stack(extra, &state) || !state.resumed ||
            state.before_raise != state.fixed - extra || state.fixed != state.resumed_fp)
            return 2;
        printf("%u,%lld,%lld\n", extra, (long long)(state.fixed - state.before_raise),
               (long long)(state.fixed - state.resumed));
    }
    return 0;
}
