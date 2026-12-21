#include "assert.h"
#include "utils/paths.h"
#include <unistd.h>

static void join_root(void) {
	char* p = path_join("/", "x");
	assert_eq(p, "/x");
	free(p);
}

static void home_from_env(void) {
	setenv("HOME", "/tmp/fakehome", 1);
	assert_eq(home_path(), "/tmp/fakehome");
}

static void home_ignores_relative(void) {
	setenv("HOME", "fakehome", 1);
	assert_eq(is_absolute(home_path()), true);
}

static void absolute(void) {
	assert_eq(is_absolute("/x"), true);
	assert_eq(is_absolute("x"), false);
	assert_eq(is_absolute(""), false);
	assert_eq(is_absolute(NULL), false);
}

static void join_existing_found(void) {
	char tmpl[] = "/tmp/cactus-test-XXXXXX";
	int fd = mkstemp(tmpl);
	assert(fd >= 0);
	close(fd);

	char* p = join_existing("/tmp", tmpl + strlen("/tmp/"));
	assert_eq(p, tmpl);
	free(p);
	unlink(tmpl);
}

static void join_existing_missing(void) {
	char* p = join_existing("/nonexistent-cactus-dir", "x");
	assert_eq(p, NULL);
}

static void exists_checks(void) {
	assert_eq(path_exists("/"), true);
	assert_eq(path_exists("/nonexistent-cactus-dir"), false);
	assert_eq(path_exists(NULL), false);
}

TEST_CASES(home_from_env, home_ignores_relative, join_root, absolute, exists_checks,
		   join_existing_found, join_existing_missing)
