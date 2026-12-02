/* Collect CPU-time samples only between the benchmark's own clock calls. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

static uintptr_t pcs[65536];
static volatile sig_atomic_t count;
static unsigned edges;
static clock_t (*system_clock)(void);

static void sample(int signo, siginfo_t *info, void *ctx)
{
    ucontext_t *state = ctx;
    (void)signo;
    (void)info;
    if (count >= (sig_atomic_t)(sizeof(pcs) / sizeof(*pcs)))
        _exit(90);
#if defined(__aarch64__)
    pcs[count++] = (uintptr_t)state->uc_mcontext.pc;
#elif defined(__x86_64__)
    pcs[count++] = (uintptr_t)state->uc_mcontext.gregs[REG_RIP];
#else
#error Unsupported profiler host
#endif
}
clock_t clock(void)
{
    if (!system_clock) {
        system_clock = (clock_t (*)(void))dlsym(RTLD_NEXT, "clock");
        if (!system_clock) _exit(91);
    }
    clock_t ticks = system_clock();
    if (++edges == 1) {
        struct sigaction sa = { 0 };
        sa.sa_sigaction = sample;
        sa.sa_flags = SA_SIGINFO | SA_RESTART;
        sigemptyset(&sa.sa_mask);
        struct itimerval iv = { { 0, 990 }, { 0, 250 + (getpid() % 997) } };
        if (sigaction(SIGPROF, &sa, NULL) || setitimer(ITIMER_PROF, &iv, NULL))
            _exit(92);
    } else if (edges == 2) {
        struct itimerval stop = { 0 };
        if (setitimer(ITIMER_PROF, &stop, NULL)) _exit(93);
    } else _exit(94);
    return ticks;
}
__attribute__((destructor)) static void dump(void)
{
    if (edges != 2 || count == 0) _exit(95);
    FILE *out = fopen(getenv("DECODER_SAMPLES"), "wb");
    if (!out || fwrite(pcs, sizeof(pcs[0]), (size_t)count, out) != (size_t)count || fclose(out))
        _exit(96);
}

