
#include <stdint.h>
#include <algorithm>
#include <vector>
static void *self = (void*)(uintptr_t)0x1111;
static void *lock = (void*)(uintptr_t)0x2222;
static void *value = (void*)(uintptr_t)0x3333;
static void *retained = (void*)(uintptr_t)0x4444;
static int failure, bad, exits, releases;
static std::vector<int> events;
static void step(void *object, void *expected, int tag) {
    if (object != expected) bad = 1;
    events.push_back(tag);
    if (tag == failure) throw tag;
}
extern "C" void *cache(void *object) {
    step(object, self, 1); return lock;
}
extern "C" void *objc_retainAutoreleasedReturnValue(void *object) {
    step(object, lock, 2); return object;
}
extern "C" int32_t neverd_darwin_objc_sync_enter(void *object) {
    step(object, lock, 3); return 0;
}
extern "C" int32_t neverd_darwin_objc_sync_exit(void*)
    __asm__("_objc_sync_exit");
extern "C" int32_t neverd_darwin_objc_sync_exit(void *object) {
    ++exits; step(object, lock, 9); return 0;
}
extern "C" void work(void *object, int tag) { step(object, value, tag); }
extern "C" void objc_release(void *object) {
    step(object, value, ++releases == 1 ? 5 : 7);
}
extern "C" void *objc_retain(void *object) {
    step(object, value, 8); return retained;
}
extern "C" void after(void) { step(value, value, 10); }
extern "C" uint64_t neverd_objc_imp_3000(void*, void*, int);
int main() {
    for (int path = 0; path < 2; ++path) {
        for (failure = 0; failure <= 10; ++failure) {
            std::vector<int> wanted = path ? std::vector<int>{1,2,3,4,5,6,7,8,9,10}
                                          : std::vector<int>{1,2,3,4,5,8,9,10};
            const auto fail = std::find(wanted.begin(), wanted.end(), failure);
            const int thrown = fail != wanted.end() ? failure : 0;
            if (thrown) {
                wanted.erase(fail + 1, wanted.end());
                if (thrown == 4 || thrown == 6) wanted.push_back(9);
            }
            bad = exits = releases = 0;
            events.clear();
            int caught = 0;
            uint64_t result = 0;
            try { result = neverd_objc_imp_3000(self, value, path); }
            catch (int exception) { caught = exception; }
            const int unlocks = thrown == 0 || thrown == 4 || thrown == 6 ||
                                thrown == 9 || thrown == 10;
            if (caught != thrown || events != wanted || exits != unlocks || bad ||
                (!thrown && result != (uint64_t)(uintptr_t)retained))
                return 10 + failure + path * 11;
        }
    }
    return 0;
}
