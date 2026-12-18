
#ifdef NEVERD_NATIVE_CRT
#include <eh.h>
#endif
extern "C" int printf(const char *, ...);
extern "C" int fflush(void *);
extern "C" void exit(int);

struct Bad {
    int id;
    ~Bad() noexcept(false) {
        printf("~bad %d\n", id);
        fflush(0);
        if (id == 1)
            throw 7;
    }
};

extern "C" __declspec(noinline) void native_throw(int value) {
    if (value)
        throw value;
}

extern "C" int unwind_into(int value);
#ifndef NEVERD_TRANSLATED
extern "C" __declspec(noinline) int unwind_into(int value) {
    try {
        Bad b{value};
        native_throw(value);
    } catch (int caught) {
        printf("caught %d\n", caught);
        return caught;
    }
    return 0;
}
#endif

int main() {
#ifdef NEVERD_NATIVE_CRT
    // Observe terminate itself. The UCRT's default abort can fail fast
    // instead of exiting with status 3.
    set_terminate([] {
        printf("terminated\n");
        fflush(0);
        exit(3);
    });
#endif
    printf("normal %d\n", unwind_into(0));
    fflush(0);
    printf("unwound %d\n", unwind_into(1));
    fflush(0);
    return 0;
}
extern "C" void mainCRTStartup() { exit(main()); }
