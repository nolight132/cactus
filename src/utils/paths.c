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

char* data_path(void) {
	const char* xdg = getenv("XDG_DATA_HOME");
	if (xdg && xdg[0] == '/') {
		return strdup(xdg);
	}

	const char* home = home_path();
	if (!home) {
		return NULL;
	}

	return path_join(home, ".local/share");
}
