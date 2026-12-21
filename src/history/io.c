#include "history/io.h"
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

ssize_t read_file(const char* path, char** buf) {
	*buf = NULL;

	int fd = open(path, O_RDONLY);
	if (fd < 0) {
		fprintf(stderr, "cactus: failed open %s: %s\n", path, strerror(errno));
		return -1;
	}

	struct stat st;
	if (fstat(fd, &st) < 0) {
		fprintf(stderr, "cactus: failed stat %s: %s\n", path, strerror(errno));
		close(fd);
		return -1;
	}

	size_t len = (size_t)st.st_size;
	*buf = malloc(len + 1);
	if (!*buf) {
		fprintf(stderr, "cactus: failed alloc %zu bytes for %s\n", len + 1, path);
		close(fd);
		return -1;
	}

	size_t off = 0;
	while (off < len) {
		ssize_t n = read(fd, *buf + off, len - off);
		if (n < 0) {
			if (errno == EINTR) {
				continue;
			}
			fprintf(stderr, "cactus: failed read %s: %s\n", path, strerror(errno));
			free(*buf);
			*buf = NULL;
			close(fd);
			return -1;
		}
		if (n == 0) {
			break; // file shrank after fstat
		}
		off += (size_t)n;
	}
	(*buf)[off] = '\0';

	close(fd);
	return (ssize_t)off;
}
