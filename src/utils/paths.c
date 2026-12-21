#include "utils/paths.h"
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

char* path_join(const char* a, const char* b) {
	size_t len = strlen(a);
	while (len > 1 && a[len - 1] == '/') {
		len--;
	}

	// A root dir already ends in its only slash.
	const char* sep = (len == 1 && a[0] == '/') ? "" : "/";

	char* res = malloc(len + strlen(sep) + strlen(b) + 1);
	if (!res) {
		fprintf(stderr, "cactus: failed alloc %zu bytes for %s\n",
				len + strlen(sep) + strlen(b) + 1, a);
		return NULL;
	}

	sprintf(res, "%.*s%s%s", (int)len, a, sep, b);
	return res;
}

bool is_absolute(const char* path) {
	return path && path[0] == '/';
}

bool path_exists(const char* path) {
	return path && access(path, F_OK) == 0;
}

char* join_existing(const char* dir, const char* name) {
	char* path = path_join(dir, name);
	if (!path_exists(path)) {
		free(path);
		return NULL;
	}
	return path;
}

const char* home_path(void) {
	const char* home = getenv("HOME");
	if (is_absolute(home)) {
		return home;
	}

	struct passwd* pw = getpwuid(geteuid());
	if (!pw || !pw->pw_dir) {
		return NULL;
	}
	return pw->pw_dir;
}

char* data_path(void) {
	const char* xdg = getenv("XDG_DATA_HOME");
	if (is_absolute(xdg)) {
		return strdup(xdg);
	}

	const char* home = home_path();
	if (!home) {
		return NULL;
	}

	return path_join(home, ".local/share");
}
