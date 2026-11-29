/* Capture the x64 user process signal frame with TF set in front of NOP or RSM. */
#define _DARWIN_C_SOURCE
#define _GNU_SOURCE
#include <inttypes.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#ifdef __APPLE__
#include <sys/ucontext.h>
#else
#include <ucontext.h>
#endif
#include <unistd.h>

extern void step(void) __asm__("_fixture_tf_step"), run_rsm(void) __asm__("_fixture_tf_rsm");
extern const uint8_t after_nop[] __asm__("_fixture_after_nop"), rsm_site[] __asm__("_fixture_rsm_site");
__asm__(".text\n"
        "_fixture_tf_step:\n pushfq\n orq $0x100,(%rsp)\n popfq\n nop\n"
        "_fixture_after_nop:\n ud2\n"
        "_fixture_tf_rsm:\n pushfq\n orq $0x100,(%rsp)\n popfq\n"
        "_fixture_rsm_site:\n rsm\n ud2\n");

struct frame {
  uint64_t rip, flags;
  uint32_t vector, error_slot;
  int sig, code;
};
static int output;

static void capture(int sig, siginfo_t *info, void *arg) {
  const ucontext_t *uc = arg;
  struct frame f;
#ifdef __APPLE__
  f.rip = uc->uc_mcontext->__ss.__rip;
  f.flags = uc->uc_mcontext->__ss.__rflags;
  f.vector = uc->uc_mcontext->__es.__trapno;
  f.error_slot = uc->uc_mcontext->__es.__err;
#else
  const greg_t *regs = uc->uc_mcontext.gregs;
  f.rip = regs[REG_RIP];
  f.flags = regs[REG_EFL];
  f.vector = (uint32_t)regs[REG_TRAPNO];
  f.error_slot = (uint32_t)regs[REG_ERR];
#endif
  f.sig = sig;
  f.code = info->si_code;
  _exit(write(output, &f, sizeof(f)) == (ssize_t)sizeof(f) ? 0 : 2);
}

int main(int argc, char **argv) {
  if (argc != 2) return 2;
  const int rsm = !strcmp(argv[1], "rsm");
  if (!rsm && strcmp(argv[1], "step")) return 2;
  int channel[2];
  if (pipe(channel)) return 2;
  const pid_t child = fork();
  if (child < 0) return 2;
  if (!child) {
    close(channel[0]);
    output = channel[1];
    struct sigaction action = {.sa_sigaction = capture, .sa_flags = SA_SIGINFO};
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGTRAP, &action, NULL) || sigaction(SIGILL, &action, NULL) ||
        sigaction(SIGBUS, &action, NULL) || sigaction(SIGSEGV, &action, NULL))
      _exit(2);
    alarm(4);
    if (rsm) run_rsm(); else step();
    _exit(3);
  }
  close(channel[1]);
  int status;
  struct frame f;
  if (waitpid(child, &status, 0) != child || !WIFEXITED(status) || WEXITSTATUS(status) ||
      read(channel[0], &f, sizeof(f)) != (ssize_t)sizeof(f)) return 2;
  close(channel[0]);
  const uint8_t *expected = rsm ? rsm_site : after_nop;
  const int site_matches = f.rip == (uintptr_t)expected;
  printf("{\"case\":\"%s\",\"requested_tf\":true,\"requested_btf\":false,\"signal\":%d,\"si_code\":%d,"
         "\"vector\":%u,\"signal_frame_error_slot\":%u,\"rip\":\"0x%" PRIx64 "\","
         "\"rflags\":\"0x%" PRIx64 "\",\"expected_rip\":\"0x%" PRIxPTR "\"",
         argv[1], f.sig, f.code, f.vector, f.error_slot, f.rip, f.flags, (uintptr_t)expected);
  if (site_matches)
    printf(",\"bytes_at_rip\":\"%02x%02x\"", (unsigned)expected[0], (unsigned)expected[1]);
  puts("}");
  return site_matches && f.vector == (rsm ? 6u : 1u) && f.sig == (rsm ? SIGILL : SIGTRAP) &&
         (!rsm || f.error_slot == 0) ? 0 : 1;
}
