
#include <cstdint>
static int calls, failure;
struct Exception { void *object; int site; };
extern "C" void *objc_retain(void *object) {
    ++calls;
    if (calls == failure) throw Exception{object, calls};
    return object;
}
extern "C" int32_t neverd_objc_imp_3000(void*, void*, int32_t);
int main() {
    int object;
    for (failure = 0; failure < 3; ++failure) {
        calls = 0;
        int caught = 0;
        try {
            if (neverd_objc_imp_3000(&object, nullptr, 0) != 42) return 1;
        } catch (const Exception &exception) {
            if (exception.object != &object || exception.site != failure)
                return 2;
            caught = exception.site;
        }
        if (caught != failure || calls != (failure ? failure : 2)) return 3;
    }
    return 0;
}
