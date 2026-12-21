#include "assert.h"
#include "history/io.h"
#include <unistd.h>

static void read_file_happy(void) {
	char path[] = "/tmp/cactus_test_XXXXXX";
	int fd = mkstemp(path);
	if (fd < 0) {
		perror("mkstemp");
		abort();
	}
	if (write(fd, "hello", 5) != 5) {
		perror("write");
		abort();
	}
	close(fd);

	char* buf;
	ssize_t len = read_file(path, &buf);
	assert_eq(len, 5);
	assert_eq(buf, "hello");

	free(buf);
	unlink(path);
}

static void read_file_not_found(void) {
	char* buf;
	ssize_t len = read_file("nonexistent.txt", &buf);
	assert_eq(len, -1);
	assert_eq(buf, NULL);
}

TEST_CASES(read_file_happy, read_file_not_found)
