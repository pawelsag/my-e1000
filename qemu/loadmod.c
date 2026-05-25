/* Load a kernel module via finit_module(2) (fd + syscall, no copy into userspace). */
#define _GNU_SOURCE

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/syscall.h>

#include <asm/unistd.h>

int main(int argc, char **argv)
{
	const char *path;
	int fd;

	if (argc != 2) {
		fprintf(stderr, "usage: %s <module.ko>\n", argv[0]);
		return 1;
	}

	path = argv[1];
	fd = open(path, O_RDONLY | O_CLOEXEC);
	if (fd < 0) {
		perror(path);
		return 1;
	}

	if (syscall(__NR_finit_module, fd, "", 0) < 0) {
		perror("finit_module");
		close(fd);
		return 1;
	}

	close(fd);
	printf("loaded %s\n", path);
	return 0;
}
