#define _GNU_SOURCE
#include <inttypes.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <sys/wait.h>
#include <ucontext.h>
#include <unistd.h>

extern void step_start(void), step_target(void);
extern const uint8_t step_entry[], rsm_entry[];

struct fault {
  uint64_t trap, error_slot, rip;
};
static int fault_fd;

static void report_fault(int signo, siginfo_t *info, void *context) {
  (void)signo;
  (void)info;
  const ucontext_t *uc = context;
  const greg_t *regs = uc->uc_mcontext.gregs;
  const struct fault f = {(uint64_t)regs[REG_TRAPNO], (uint64_t)regs[REG_ERR],
                          (uint64_t)regs[REG_RIP]};
  _exit(write(fault_fd, &f, sizeof(f)) == (ssize_t)sizeof(f) ? 0 : 2);
}

static void fail(const char *op) {
  perror(op);
  exit(2);
}

static int child_status(pid_t child) {
  int status;
  if (waitpid(child, &status, 0) != child) fail("waitpid");
  return status;
}

int main(int argc, char **argv) {
  if (argc != 2) return 2;
  const int step = !strcmp(argv[1], "step"), rsm = !strcmp(argv[1], "rsm");
  if (!step && !rsm && strcmp(argv[1], "branch")) return 2;
  int channel[2];
  if (pipe(channel) < 0) fail("pipe");
  pid_t child = fork();
  if (child < 0) fail("fork");
  if (child == 0) {
    close(channel[0]);
    fault_fd = channel[1];
    struct sigaction action = {.sa_sigaction = report_fault, .sa_flags = SA_SIGINFO};
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGILL, &action, NULL)) {
      perror("sigaction");
      _exit(2);
    }
    if (ptrace(PTRACE_TRACEME, 0, NULL, NULL)) {
      perror("PTRACE_TRACEME");
      _exit(2);
    }
    if (rsm) step_target();
    else step_start();
    _exit(3);
  }
  close(channel[1]);
  int status = child_status(child);
  if (!WIFSTOPPED(status) || WSTOPSIG(status) != SIGTRAP) return 2;
  if (ptrace(PTRACE_SETOPTIONS, child, NULL, PTRACE_O_EXITKILL)) fail("PTRACE_SETOPTIONS");
  struct user_regs_struct regs;
  if (ptrace(PTRACE_GETREGS, child, NULL, &regs)) fail("get entry registers");
  const uintptr_t entry = (uintptr_t)(rsm ? rsm_entry : step_entry);
  if (regs.rip != entry) return 2;
  if (ptrace(step ? PTRACE_SINGLESTEP : PTRACE_SINGLEBLOCK, child, NULL, NULL))
    fail(step ? "PTRACE_SINGLESTEP" : "PTRACE_SINGLEBLOCK");
  status = child_status(child);
  if (!WIFSTOPPED(status)) return 2;
  const int sig = WSTOPSIG(status);
  siginfo_t info;
  if (ptrace(PTRACE_GETSIGINFO, child, NULL, &info) ||
      ptrace(PTRACE_GETREGS, child, NULL, &regs)) fail("get stop registers and signal");
  const uintptr_t base = (uintptr_t)step_entry, pc = regs.rip;
  printf("{\"case\":\"%s\",\"entry_offset\":%" PRIuPTR ",\"stop_offset\":%" PRIuPTR
         ",\"signal\":%d,\"si_code\":%d,\"rip\":\"0x%" PRIxPTR "\"", argv[1], entry-base, pc-base,
         sig, info.si_code, pc);
  if (pc >= base && pc <= (uintptr_t)rsm_entry) {
    const uint8_t *site = (const uint8_t *)pc;
    printf(",\"bytes_at_rip\":\"%02x%02x\"", (unsigned)site[0], (unsigned)site[1]);
  }
  if (rsm && sig == SIGILL) {
    if (ptrace(PTRACE_CONT, child, NULL, SIGILL)) fail("deliver child's SIGILL");
    status = child_status(child);
    struct fault f;
    if (!WIFEXITED(status) || WEXITSTATUS(status) ||
        read(channel[0], &f, sizeof(f)) != (ssize_t)sizeof(f) || f.rip != pc)
      return 2;
    printf(",\"vector\":%" PRIu64 ",\"signal_frame_error_slot\":%" PRIu64, f.trap, f.error_slot);
  } else {
    if (kill(child, SIGKILL)) fail("retire fixture child");
    status = child_status(child);
    if (!WIFSIGNALED(status) || WTERMSIG(status) != SIGKILL) return 2;
  }
  close(channel[0]);
  puts("}");
  return 0;
}
