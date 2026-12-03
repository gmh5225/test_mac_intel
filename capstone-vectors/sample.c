#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

static int fd = -1, calls;
static clock_t (*real_clock)(void);

static void sample(int sig, siginfo_t *info, void *ptr)
{
	(void)sig;
	(void)info;
	int saved_errno = errno;
	uint64_t pc = (uint64_t)((ucontext_t *)ptr)->uc_mcontext.gregs[REG_RIP];
	if (write(fd, &pc, sizeof(pc)) != sizeof(pc))
		_exit(113);
	errno = saved_errno;
}

__attribute__((constructor)) static void prepare(void)
{
	real_clock = (clock_t (*)(void))dlsym(RTLD_NEXT, "clock");
	fd = open(getenv("PC_SAMPLES"), O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (!real_clock || fd < 0)
		_exit(114);
}

clock_t clock(void)
{
	if (++calls == 1) {
		char line[2048];
		FILE *maps = fopen("/proc/self/maps", "r"), *out = fopen(getenv("PC_MAPS"), "w");
		if (!maps || !out)
			_exit(115);
		while (fgets(line, sizeof(line), maps))
			fputs(line, out);
		fclose(maps);
		fclose(out);
		struct sigaction action = {0};
		action.sa_sigaction = sample;
		action.sa_flags = SA_SIGINFO | SA_RESTART;
		sigemptyset(&action.sa_mask);
		long period = strtol(getenv("PC_INTERVAL"), NULL, 10);
		struct itimerval it = { { 0, period }, { 0, period } };
		if (sigaction(SIGPROF, &action, NULL) || setitimer(ITIMER_PROF, &it, NULL))
			_exit(116);
	} else if (calls == 2) {
		sigset_t signals;
		sigemptyset(&signals);
		sigaddset(&signals, SIGPROF);
		struct itimerval it = {0};
		if (sigprocmask(SIG_BLOCK, &signals, NULL) || setitimer(ITIMER_PROF, &it, NULL))
			_exit(117);
	}
	return real_clock();
}

__attribute__((destructor)) static void finish(void)
{
	if (calls != 2 || close(fd))
		_exit(118);
}

