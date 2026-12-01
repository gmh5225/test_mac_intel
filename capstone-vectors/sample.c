#define _GNU_SOURCE
#include <dlfcn.h>
#include <inttypes.h>
#include <link.h>
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

enum { capacity = 16384, max_frames = 24, max_segments = 256 };
static volatile sig_atomic_t count;
static unsigned calls, nr_segments;
static uintptr_t stack_low, stack_high, libc_start, libc_end;
static uintptr_t return_ips[capacity];
static struct { uintptr_t low, high; } segments[max_segments];
static struct { unsigned depth; uintptr_t ip[max_frames]; } records[capacity];

static int remember_code(struct dl_phdr_info *info, size_t size, void *data)
{
    (void)size;
    (void)data;
    for (unsigned i = 0; i < info->dlpi_phnum; ++i) {
        const ElfW(Phdr) *p = &info->dlpi_phdr[i];
        if (p->p_type != PT_LOAD || !(p->p_flags & PF_X))
            continue;
        if (nr_segments == max_segments)
            _exit(85);
        segments[nr_segments].low = info->dlpi_addr + p->p_vaddr;
        segments[nr_segments++].high = info->dlpi_addr + p->p_vaddr + p->p_memsz;
        if (info->dlpi_name && strstr(info->dlpi_name, "/libc.so.6")) {
            libc_start = info->dlpi_addr + p->p_vaddr;
            libc_end = libc_start + p->p_memsz;
        }
    }
    return 0;
}

static int executable_address(uintptr_t address)
{
    for (unsigned i = 0; i < nr_segments; ++i)
        if (address >= segments[i].low && address < segments[i].high)
            return 1;
    return 0;
}

static void capture(int sig, siginfo_t *info, void *ctx)
{
    (void)sig;
    (void)info;
    const ucontext_t *uc = ctx;
#if defined(__x86_64__)
    uintptr_t pc = uc->uc_mcontext.gregs[REG_RIP], sp = uc->uc_mcontext.gregs[REG_RSP], fp = uc->uc_mcontext.gregs[REG_RBP];
#elif defined(__aarch64__)
    uintptr_t pc = uc->uc_mcontext.pc, sp = uc->uc_mcontext.sp, fp = uc->uc_mcontext.regs[29];
#else
#error Unsupported CPU
#endif
    unsigned n = (unsigned)count;
    if (n >= capacity)
        _exit(81);
    records[n].ip[0] = pc;
    if (libc_start <= pc && pc < libc_end) {
#if defined(__x86_64__)
        if (sp >= stack_low && sp <= stack_high-sizeof(uintptr_t))
            memcpy(&return_ips[n], (const void*)sp, sizeof(uintptr_t));
#elif defined(__aarch64__)
        return_ips[n] = uc->uc_mcontext.regs[30];
#endif
    }
    unsigned depth = 1;
    if (sp >= stack_low && sp < stack_high) {
        while (depth < max_frames && fp >= sp && fp <= stack_high - 2 * sizeof(uintptr_t) && !(fp % sizeof(uintptr_t))) {
            uintptr_t frame[2];
            memcpy(frame, (void *)fp, sizeof frame);
            if (!frame[1] || !executable_address(frame[1] - 1))
                break;
            records[n].ip[depth++] = frame[1];
            sp = fp + sizeof frame;
            fp = frame[0];
        }
    }
    records[n].depth = depth;
    count = (sig_atomic_t)(n + 1);
}

clock_t clock(void)
{
    static clock_t (*original)(void);
    struct itimerval timer = {0};
    if (++calls == 1) {
        original = (clock_t (*)(void))dlsym(RTLD_NEXT, "clock");
        pthread_attr_t attr;
        void *base;
        size_t bytes;
        if (!original || pthread_getattr_np(pthread_self(), &attr) || pthread_attr_getstack(&attr, &base, &bytes))
            _exit(82);
        pthread_attr_destroy(&attr);
        stack_low = (uintptr_t)base;
        stack_high = stack_low + bytes;
        dl_iterate_phdr(remember_code, NULL);
        struct sigaction action = {0};
        action.sa_flags = SA_SIGINFO | SA_RESTART;
        action.sa_sigaction = capture;
        sigemptyset(&action.sa_mask);
        if (sigaction(SIGPROF, &action, NULL))
            _exit(83);
        int hz = atoi(getenv("SAMPLE_HZ"));
        if (hz < 1 || hz > 100000) _exit(84);
        timer.it_value.tv_usec = timer.it_interval.tv_usec = 1000000 / hz;
    } else if (calls != 2) _exit(86);
    if (setitimer(ITIMER_PROF, &timer, NULL)) _exit(87);
    return original();
}

__attribute__((destructor)) static void save_records(void)
{
    if (calls != 2) _exit(88);
    const char *name = getenv("BENCH_SAMPLE_FILE");
    FILE *out = fopen(name, "wb");
    if (!out) _exit(89);
    uint64_t header[3] = {UINT64_C(0x4e44505246), (unsigned)count, 0};
    if (fwrite(header, sizeof header, 1, out) != 1) _exit(90);
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        uint64_t meta[2] = {records[i].depth, 0};
        if (fwrite(meta, sizeof meta, 1, out) != 1 || fwrite(records[i].ip, sizeof(uintptr_t), records[i].depth, out) != records[i].depth)
            _exit(91);
    }
    if (fclose(out)) _exit(92);
    out = fopen(getenv("BENCH_RETURN_FILE"), "wb");
    if (!out || fwrite(return_ips, sizeof(*return_ips), count, out) != (unsigned)count || fclose(out)) _exit(96);
    FILE *maps = fopen("/proc/self/maps","r");
    out = fopen(getenv("BENCH_MAP_FILE"),"w");
    if (!maps || !out) _exit(94);
    char line[8192];
    while (fgets(line, sizeof line, maps)) fputs(line, out);
    if (ferror(maps) || fclose(out)) _exit(95);
    fclose(maps);
}

