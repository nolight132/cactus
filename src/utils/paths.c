#include "utils/paths.h"
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Returns a path to the home directory of the
// effective user of the calling process.
//
// - Not owned by the caller.
// - NULL if the home directory cannot be determined.
const char* home_path(void) {
	const char* home = getenv("HOME");
	if (home && *home) {
		return home;
	}

	struct passwd* pw = getpwuid(geteuid());
	if (!pw || !pw->pw_dir) {
		return NULL;
	}
	return pw->pw_dir;
}

// Returns a path to the data directory of the effective user of the
// calling process.
//
// - Owned by the caller.
// - `$HOME/.local/share` if `XDG_DATA_HOME` is not set
// - `NULL` if the home directory cannot be determined
char* data_path(void) {
	const char* xdg = getenv("XDG_DATA_HOME");
	if (xdg && xdg[0] == '/') {
		return strdup(xdg);
	}

	const char* home = home_path();
	if (!home) {
		return NULL;
	}

	int len = snprintf(NULL, 0, "%s/.local/share", home);
	if (len < 0) {
		return NULL;
	}

	char* path = malloc((size_t)len + 1);
	if (!path) {
		return NULL;
	}

	sprintf(path, "%s/.local/share", home);
	return path;
}
