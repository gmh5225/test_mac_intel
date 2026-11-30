extern void objc_release(void*);
static void neverd_objc_sync_release(void **guard, void *lock, void *object) {
    void *active = *guard ? lock : 0;
    *guard = 0;
    objc_release(object);
    *guard = active;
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
extern int32_t neverd_darwin_objc_sync_enter(void*);
extern int32_t neverd_darwin_objc_sync_exit(void*);
extern void *objc_retain(void*);
extern void objc_release(void*);
extern void work(void*);
int32_t neverd_objc_imp_3000(void *objc_self, void *value, int path) {
    void *neverd_objc_sync_guard __attribute__((cleanup(neverd_objc_sync_cleanup))) = 0;
    (uint64_t)(uintptr_t)objc_retain(objc_self);
    (uint32_t)(neverd_darwin_objc_sync_enter(objc_self));
    neverd_objc_sync_guard = objc_self;
    work(value);
    if (path) goto cold;
    neverd_objc_sync_release(&neverd_objc_sync_guard, objc_self, objc_self);
    neverd_objc_sync_guard = 0;
    (uint32_t)(neverd_darwin_objc_sync_exit(objc_self));
    (uint64_t)(uintptr_t)objc_retain(objc_self);
    (uint32_t)(neverd_darwin_objc_sync_enter(objc_self));
    neverd_objc_sync_guard = objc_self;
    work(value);
    neverd_objc_sync_release(&neverd_objc_sync_guard, objc_self, objc_self);
    neverd_objc_sync_guard = 0;
    (uint32_t)(neverd_darwin_objc_sync_exit(objc_self));
    return 0;
cold:
    work(value);
    neverd_objc_sync_release(&neverd_objc_sync_guard, objc_self, objc_self);
    neverd_objc_sync_guard = 0;
    (uint32_t)(neverd_darwin_objc_sync_exit(objc_self));
    return 1;
}
