#define _GNU_SOURCE
#include <immintrin.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <ucontext.h>
#include <unistd.h>

#ifndef SYS_map_shadow_stack
#define SYS_map_shadow_stack 453
#endif
#ifndef __has_builtin
#define __has_builtin(b) 0
#endif
#define CARRY_API (__has_builtin(__builtin_ia32_rstorssp_cf) && __has_builtin(__builtin_ia32_saveprevssp_cf))

/* The initial CET enable must return directly to the caller of the syscall.
   A library wrapper would try to pop its return address from a fresh SSP. */
static __attribute__((always_inline)) inline long enable(unsigned long feature) {
  long result;
  __asm__ volatile("syscall" : "=a"(result) : "0"((long)SYS_arch_prctl),
                   "D"(0x5001ul), "S"(feature) : "rcx", "r11", "memory", "cc");
  return result;
}

struct fault_info {
  int signal, code, vector, error;
  unsigned char bytes[4];
};
static volatile sig_atomic_t armed;
static int sink;

static void record_fault(int sig, siginfo_t *info, void *context) {
  const greg_t *g = ((ucontext_t *)context)->uc_mcontext.gregs;
  const unsigned char *pc = (const void *)g[REG_RIP];
  struct fault_info f = {sig, info->si_code, (int)g[REG_TRAPNO], (int)g[REG_ERR],
                         {pc[0], pc[1], pc[2], pc[3]}};
  if (!armed || write(sink, &f, sizeof(f)) != sizeof(f)) _exit(24);
  _exit(0);
}

static int exercise(int which) {
  struct sigaction sa = {0};
  sa.sa_sigaction = record_fault;
  sa.sa_flags = SA_SIGINFO;
  if (sigaction(SIGSEGV, &sa, 0)) return 2;
  const size_t len = (size_t)sysconf(_SC_PAGESIZE);
  long a = syscall(SYS_map_shadow_stack, 0, len, 1);
  long b = syscall(SYS_map_shadow_stack, 0, len, 1);
  if (a < 0 || b < 0) { perror("map_shadow_stack"); return 77; }
  if (enable(1) || enable(2)) _exit(77);
  volatile uint64_t *one = (void *)(a + len - 8), *two = (void *)(b + len - 8);
  uint64_t old = _get_ssp();
  _rstorssp((void *)one);
  uint64_t first = _get_ssp(), token = *one;
  _inc_ssp(0x101);
  uint64_t advanced = _get_ssp();
  _wrssq(0xabcdef9876543210ULL, (void *)(a + 16));
  _rstorssp((void *)two);
  _saveprevssp();
  if (first != (uint64_t)one || token != (old | 3) || advanced != a + len ||
      *(volatile uint64_t *)(a + 16) != 0xabcdef9876543210ULL ||
      _get_ssp() != b + len || *one != ((a + len) | 1) || *two != ((a + len) | 3))
    _exit(20);
  if (which == 1) {
    armed = 1;
    _rstorssp((void *)two);
    _exit(22);
  }
#if CARRY_API
  if (which >= 2) {
    /* An interior token with a 4-byte alignment hole produces CF=1. */
    void *slot = (void *)(a + 128);
    _wrssq((a + 136) | 5, slot);
    if (__builtin_ia32_rstorssp_cf(slot) != 1) _exit(25);
    armed = which == 3;
    __builtin_ia32_saveprevssp_cf(which == 3 ? 0x101 : 0x100);
    if (which == 3 || _get_ssp() != a + 136) _exit(26);
  }
#endif
  _exit(0);
}

int main(void) {
  for (int i = 0; i < (CARRY_API ? 4 : 2); ++i) {
    int p[2], s;
    if (pipe(p)) return 2;
    pid_t child = fork();
    if (child == 0) {
      close(p[0]);
      sink = p[1];
      _exit(exercise(i));
    }
    close(p[1]);
    struct fault_info f = {0};
    ssize_t count = read(p[0], &f, sizeof(f));
    close(p[0]);
    if (child < 0 || waitpid(child, &s, 0) < 0 || !WIFEXITED(s)) return 2;
    if (WEXITSTATUS(s)) return WEXITSTATUS(s);
    printf("case=%d vector=%d error=%d bytes=%02x%02x%02x%02x\n", i, f.vector, f.error,
           f.bytes[0], f.bytes[1], f.bytes[2], f.bytes[3]);
    if (i == 0 || i == 2) {
      if (count) return 3;
      continue;
    }
    if (count != sizeof(f) || f.signal != SIGSEGV || f.bytes[0] != 0xf3 ||
        f.bytes[1] != 0x0f || f.bytes[2] != 0x01) return 4;
    if (i == 1 && (f.vector != 21 || f.error != 4 || (f.bytes[3] & 0x38) != 0x28)) return 5;
    if (i == 3 && (f.vector != 13 || f.error || f.bytes[3] != 0xea)) return 6;
  }
  return 0;
}
