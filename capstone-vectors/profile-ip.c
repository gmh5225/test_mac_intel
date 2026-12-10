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
static _Atomic uintptr_t return_candidates[32768];
static uintptr_t main_text_start = UINTPTR_MAX, main_text_end;

static int note_executable_segment(struct dl_phdr_info *info, size_t size, void *data)
{
    (void)size;
    FILE *out = data;
    for (unsigned int i = 0; i < info->dlpi_phnum; ++i) {
        const ElfW(Phdr) *part = &info->dlpi_phdr[i];
        if (part->p_type != PT_LOAD || !(part->p_flags & PF_X))
            continue;
        uintptr_t start = info->dlpi_addr + part->p_vaddr;
        uintptr_t end = start + part->p_memsz;
        if (out) {
            fprintf(out, "M\t%lx\t%lx\t%lx\t%s\n", (unsigned long)info->dlpi_addr,
                    (unsigned long)start, (unsigned long)end, info->dlpi_name);
        } else if (!*info->dlpi_name) {
            if (start < main_text_start)
                main_text_start = start;
            if (end > main_text_end)
                main_text_end = end;
        }
    }
    return 0;
}

static void record_pc(int signal_number, siginfo_t *info, void *context)
{
    ucontext_t *interrupted = context;
    (void)signal_number;
    (void)info;
    sig_atomic_t i = count;
    if (i < (sig_atomic_t)(sizeof(program_counters) / sizeof(program_counters[0]))) {
        uintptr_t pc = (uintptr_t)interrupted->uc_mcontext.gregs[REG_RIP];
        atomic_store_explicit(&program_counters[i], pc, memory_order_relaxed);
        /* The harness is single-threaded. This word is a caller candidate
         * for leaf routines and is accepted only within executable text. */
        if (pc < main_text_start || pc >= main_text_end) {
            const volatile uintptr_t *stack =
                (const volatile uintptr_t *)interrupted->uc_mcontext.gregs[REG_RSP];
            uintptr_t caller = *stack;
            if (caller >= main_text_start && caller < main_text_end)
                atomic_store_explicit(&return_candidates[i], caller, memory_order_relaxed);
        }
        count = i + 1;
    }
}

__attribute__((constructor))
static void start_profiler(void)
{
    output_path = getenv("CS_PROFILE_OUT");
    if (!output_path)
        return;
    dl_iterate_phdr(note_executable_segment, NULL);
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
    dl_iterate_phdr(note_executable_segment, out);
    static const char *const routines[] = {
        "memcpy", "memmove", "memset", "strlen", "strnlen", "strcpy",
        "strcmp", "memcmp", "vsnprintf", "snprintf", "strncpy", "stpcpy"
    };
    for (size_t i = 0; i < sizeof(routines) / sizeof(routines[0]); ++i) {
        uintptr_t address = (uintptr_t)dlsym(RTLD_DEFAULT, routines[i]);
        if (address)
            fprintf(out, "S\t%s\t%lx\n", routines[i], (unsigned long)address);
    }
    for (sig_atomic_t i = 0; i < count; i++) {
        uintptr_t pc = atomic_load_explicit(&program_counters[i], memory_order_relaxed);
        uintptr_t caller = atomic_load_explicit(&return_candidates[i], memory_order_relaxed);
        fprintf(out, "P\t%lx\t%lx\n", (unsigned long)pc, (unsigned long)caller);
    }
    fclose(out);
}
