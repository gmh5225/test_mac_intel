extern void objc_release(void*);
static void neverd_objc_sync_release(void **guard, void *lock, void *object) {
    void *active = *guard ? lock : 0;
    *guard = 0;
    objc_release(object);
    *guard = active;
}
extern void *objc_retain(void*);
static void *neverd_objc_sync_retain(void **guard, void *lock, void *object) {
    void *active = *guard ? lock : 0;
    *guard = 0;
    void *result = objc_retain(object);
    *guard = active;
    return result;
}
#include <stdint.h>
#ifndef __EXCEPTIONS
#error "This source requires -fexceptions for Objective-C synchronization cleanup"
#endif
extern int32_t neverd_darwin_objc_sync_exit(void*) __asm__("_objc_sync_exit");
static void neverd_objc_sync_cleanup(void **guard) {
    if (*guard) (void)neverd_darwin_objc_sync_exit(*guard);
}

#include <stdint.h>
extern void *cache(void*);
extern void *objc_retainAutoreleasedReturnValue(void*);
extern int32_t neverd_darwin_objc_sync_enter(void*);
extern int32_t neverd_darwin_objc_sync_exit(void*);
extern void work(void*, int);
extern void *objc_retain(void*);
extern void objc_release(void*);
extern void after(void);
uint64_t neverd_objc_imp_3000(void* objc_self, void *value, int path) {
    void *neverd_objc_sync_guard __attribute__((cleanup(neverd_objc_sync_cleanup))) = 0;
    uint64_t saved, result;
    saved = (uint64_t)(uintptr_t)cache(objc_self);
    saved = (uint64_t)(uintptr_t)objc_retainAutoreleasedReturnValue((void*)(uintptr_t)saved);
    (uint32_t)(neverd_darwin_objc_sync_enter((void*)(uintptr_t)(saved)));
    neverd_objc_sync_guard = (void*)(uintptr_t)(saved);
    work(value, 4);
    neverd_objc_sync_release(&neverd_objc_sync_guard, (void*)(uintptr_t)(saved), value);
    if (path) {
        work(value, 6);
        neverd_objc_sync_release(&neverd_objc_sync_guard, (void*)(uintptr_t)(saved), value);
    }
    result = (uint64_t)(uintptr_t)neverd_objc_sync_retain(&neverd_objc_sync_guard, (void*)(uintptr_t)(saved), value);
    neverd_objc_sync_guard = 0;
    (uint32_t)(neverd_darwin_objc_sync_exit((void*)(uintptr_t)(saved)));
    after();
    return result;
}
