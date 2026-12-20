#include "history/io.h"
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

size_t read_file(char* path, char** buf) {
	int fd = open(path, O_RDONLY);
	struct stat st;

	if (fstat(fd, &st) < 0) {
		fprintf(stderr, "cactus: failed stat %s: %s\n", path, strerror(errno));
		return -1;
	}

	size_t len = (size_t)st.st_size;
	*buf = malloc(len + 1);
	if (!*buf) {
		return -1;
	}

	size_t off = 0;
	while (off < len) {
		ssize_t n = read(fd, *buf + off, len - off);
		if (n < 0) {
			if (errno == EINTR) {
				continue;
			}
			goto fail;
		}
		if (n == 0) {
			break; // file shrank after fstat
		}
		off += (size_t)n;
	}
	(*buf)[off] = '\0';

	close(fd);
	return off;

fail:
	free(*buf);
	close(fd);
	return -1;
}
