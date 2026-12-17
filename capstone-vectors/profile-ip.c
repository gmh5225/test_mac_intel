#define _GNU_SOURCE
#include <dlfcn.h>
#include <link.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <ucontext.h>
#include <unistd.h>

static const char *output_path;
static volatile sig_atomic_t count;
static _Atomic uintptr_t program_counters[32768];
static void record_pc(int signal_number, siginfo_t *info, void *context)
{
    ucontext_t *interrupted = context;
    (void)signal_number;
    (void)info;
    sig_atomic_t i = count;
    if (i < (sig_atomic_t)(sizeof(program_counters) / sizeof(program_counters[0]))) {
        uintptr_t pc = (uintptr_t)interrupted->uc_mcontext.gregs[REG_RIP];
        atomic_store_explicit(&program_counters[i], pc, memory_order_relaxed);
        count = i + 1;
    }
}

__attribute__((constructor))
static void start_profiler(void)
{
    output_path = getenv("CS_PROFILE_OUT");
    if (!output_path)
        return;
    struct sigaction action = {.sa_sigaction = record_pc, .sa_flags = SA_RESTART | SA_SIGINFO};
    sigemptyset(&action.sa_mask);
    const struct itimerval every_millisecond = {{0, 500}, {0, 500}};
    if (sigaction(SIGPROF, &action, NULL) || setitimer(ITIMER_PROF, &every_millisecond, NULL))
        _exit(10);
}

__attribute__((destructor))
static void save_profiler(void)
{
    if (!output_path)
        return;
    const struct itimerval stop = {{0, 0}, {0, 0}};
    if (setitimer(ITIMER_PROF, &stop, NULL))
        _exit(11);
    sigset_t pending;
    sigemptyset(&pending);
    sigaddset(&pending, SIGPROF);
    if (sigprocmask(SIG_BLOCK, &pending, NULL))
        _exit(12);
    FILE *out = fopen(output_path, "w");
    if (!out)
        _exit(13);
    for (sig_atomic_t i = 0; i < count; i++) {
        uintptr_t pc = atomic_load_explicit(&program_counters[i], memory_order_relaxed);
        fprintf(out, "P\t%lx\n", (unsigned long)pc);
    }
    fclose(out);
}
