/* Static /init for QEMU: mount essentials, load e1000_my.ko, start busybox sh. */
#define _GNU_SOURCE

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mount.h>
#include <sys/wait.h>

static int run_cmd(char *const argv[])
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid < 0) {
		perror("fork");
		return -1;
	}
	if (pid == 0) {
		execv(argv[0], argv);
		perror(argv[0]);
		_exit(127);
	}
	if (waitpid(pid, &status, 0) < 0) {
		perror("waitpid");
		return -1;
	}
	if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
		return -1;
	return 0;
}

int main(void)
{
	char *install[] = { "/bin/busybox", "--install", "-s", "/bin", NULL };

	mount("proc", "/proc", "proc", 0, NULL);
	mount("sysfs", "/sys", "sysfs", 0, NULL);
	if (mount("devtmpfs", "/dev", "devtmpfs", 0, NULL) < 0)
		mount("tmpfs", "/dev", "tmpfs", 0, NULL);

	fprintf(stderr, "e1000-my QEMU test environment\n");
	fprintf(stderr, "Loading e1000_my.ko (stock e1000 is blacklisted)...\n");
	if (run_cmd((char *const[]){ "/loadmod", "/e1000_my.ko", NULL }) < 0)
		fprintf(stderr, "Module load failed.\n");

	run_cmd(install);

	fprintf(stderr, "Shell ready. Try: dmesg | tail; ip link; ping -c1 10.0.2.2\n");
	fprintf(stderr, "Exit QEMU with: poweroff -f  (or Ctrl-a x if -nographic)\n\n");

	execl("/bin/busybox", "busybox", "sh", NULL);
	perror("execl busybox sh");
	return 1;
}
