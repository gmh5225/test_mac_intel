#define _GNU_SOURCE
#include <dlfcn.h>
#include <signal.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

/* This diagnostic is loaded only into the single-threaded benchmark. */
static volatile uintptr_t samples[65536];
static volatile uintptr_t returns[65536];
static uintptr_t stack_low, stack_high;
static volatile sig_atomic_t num_samples;
static unsigned calls;
static clock_t (*real_clock)(void);

static void on_sample(int signo, siginfo_t *info, void *context)
{
    (void)signo;
    (void)info;
    const ucontext_t *uc = context;
    sig_atomic_t n = num_samples;
    if ((size_t)n >= sizeof(samples) / sizeof(samples[0]))
        _exit(87);
#if defined(__x86_64__)
    samples[n] = (uintptr_t)uc->uc_mcontext.gregs[REG_RIP];
    uintptr_t sp = (uintptr_t)uc->uc_mcontext.gregs[REG_RSP];
    if (sp >= stack_low && sp <= stack_high-sizeof(uintptr_t) && !(sp % sizeof(uintptr_t)))
        returns[n] = *(const uintptr_t *)sp;
#elif defined(__aarch64__)
    samples[n] = uc->uc_mcontext.pc;
    returns[n] = uc->uc_mcontext.regs[30];
#else
#error unsupported host for sampled instruction pointers
#endif
    num_samples = n + 1;
}

clock_t clock(void)
{
    if (!real_clock)
        real_clock = (clock_t (*)(void))dlsym(RTLD_NEXT, "clock");
    if (!real_clock)
        _exit(81);
    if (++calls == 1) {
        pthread_attr_t attr;
        void *start; size_t size;
        if (pthread_getattr_np(pthread_self(), &attr) || pthread_attr_getstack(&attr,&start,&size) || pthread_attr_destroy(&attr))
            _exit(92);
        stack_low=(uintptr_t)start;stack_high=stack_low+size;
        struct sigaction current = {0};
        current.sa_sigaction = on_sample;
        current.sa_flags = SA_SIGINFO | SA_RESTART;
        sigemptyset(&current.sa_mask);
        if (sigaction(SIGPROF, &current, NULL))
            _exit(82);
        unsigned us = (unsigned)strtoul(getenv("ND_IP_PERIOD_US"), NULL, 10);
        if (!us || us >= 1000000)
            _exit(83);
        struct itimerval timer = {{0, us}, {0, us}}, previous;
        if (setitimer(ITIMER_PROF, &timer, &previous) ||
            previous.it_value.tv_sec || previous.it_value.tv_usec)
            _exit(84);
    } else if (calls == 2) {
        struct itimerval stop = {0};
        if (setitimer(ITIMER_PROF, &stop, NULL))
            _exit(85);
        sigset_t signals;
        sigemptyset(&signals);
        sigaddset(&signals, SIGPROF);
        if (sigprocmask(SIG_BLOCK, &signals, NULL))
            _exit(86);
    } else {
        _exit(88);
    }
    return real_clock();
}

__attribute__((destructor)) static void copy_samples(void)
{
    if (calls != 2)
        _exit(89);
    FILE *log = fopen(getenv("ND_IP_LOG"), "w");
    if (!log)
        _exit(90);
    for (sig_atomic_t i = 0; i < num_samples; ++i) {
        Dl_info symbol;
        uintptr_t pc = samples[i];
        if (dladdr((const void *)pc, &symbol) && symbol.dli_fname) {
            const char *name = strrchr(symbol.dli_fname, '/');
            fprintf(log, "%lx %s %lx %lx\n", (unsigned long)pc, name ? name + 1 : symbol.dli_fname,
                    (unsigned long)returns[i],(unsigned long)(pc-(uintptr_t)symbol.dli_fbase));
        } else {
            fprintf(log, "%lx unknown 0 0\n", (unsigned long)pc);
        }
    }
    if (fclose(log))
        _exit(91);
}
