
#include <cstdint>
static int calls, failure, held, bad;
static void *lock;
struct Exception { void *object; int site; };
static void step(void *object) {
    const int site = ++calls;
    if (site == failure) throw Exception{object, site};
}
extern "C" void *objc_retain(void *object) { step(object); return object; }
extern "C" void objc_release(void *object) { step(object); }
extern "C" void work(void *object) { step(object); }
extern "C" int32_t neverd_darwin_objc_sync_enter(void *object) {
    if (object != lock || held) bad = 1;
    step(object);
    held = 1;
    return 0;
}
extern "C" int32_t neverd_darwin_objc_sync_exit(void *object)
    __asm__("_objc_sync_exit");
extern "C" int32_t neverd_darwin_objc_sync_exit(void *object) {
    if (object != lock || !held) bad = 2;
    step(object);
    held = 0;
    return 0;
}
extern "C" int32_t neverd_objc_imp_3000(void*, void*, int);
int main() {
    int self, value;
    lock = &self;
    for (int path = 0; path != 2; ++path) {
        const int count = path ? 6 : 10;
        for (failure = 0; failure <= count; ++failure) {
            calls = held = bad = 0;
            int caught = 0;
            try {
                if (neverd_objc_imp_3000(&self, &value, path) != path) return 1;
            } catch (const Exception &exception) {
                const bool workSite = failure == 3 || failure == (path ? 4 : 8);
                if (exception.site != failure ||
                    exception.object != (workSite ? (void*)&value : (void*)&self))
                    return 2;
                caught = exception.site;
            }
            const bool cleanup = failure == 3 || failure == (path ? 4 : 8);
            const bool locked = path ? failure == 5 || failure == 6
                                     : failure == 4 || failure == 5 ||
                                       failure == 9 || failure == 10;
            if (bad || caught != failure || held != locked ||
                calls != (failure ? failure + cleanup : count))
                return 10 + failure;
        }
    }
    return 0;
}
