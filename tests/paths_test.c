#include "assert.h"
#include "utils/paths.h"

static void join_root(void) {
	char* p = path_join("/", "x");
	assert_eq(p, "/x");
	free(p);
}

static void home_from_env(void) {
	setenv("HOME", "/tmp/fakehome", 1);
	assert_eq(home_path(), "/tmp/fakehome");
}

TEST_CASES(home_from_env, join_root)
