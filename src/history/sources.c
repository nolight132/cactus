#include "history/sources.h"
#include "utils/paths.h"
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

static char* from_cmd(const char* cmd) {
	char buffer[PATH_MAX];
	FILE* fp = popen(cmd, "r");

	if (fp == NULL) {
		perror("popen");
		return NULL;
	}

	char* line = fgets(buffer, sizeof(buffer), fp);
	pclose(fp);

	if (line != NULL) {
		buffer[strcspn(buffer, "\n")] = '\0';
		if (buffer[0] != '\0') {
			return strdup(buffer);
		}
	}

	return NULL;
}

static char* shell_var(const char* shell, const char* var) {
	char cmd[128];
	int n = snprintf(cmd, sizeof(cmd),
					 "%s -ic 'printf %%s \"$%s\" >&3' 3>&1 >/dev/null 2>&1 </dev/null", shell, var);
	if (n < 0 || (size_t)n >= sizeof(cmd)) {
		return NULL;
	}
	return from_cmd(cmd);
}

static char* guess_filename(const char* base, const char* names[]) {
	for (size_t i = 0; names[i] != NULL; i++) {
		char* path = join_existing(base, names[i]);
		if (path) {
			return path;
		}
	}
	return NULL;
}

char* history_path(enum Shell shell) {

	switch (shell) {
		case SHELL_BASH: {
			char* path = shell_var("bash", "HISTFILE");
			if (is_absolute(path)) {
				return path;
			}
			free(path);
			const char* home = home_path();
			if (!home) {
				return NULL;
			}
			return join_existing(home, ".bash_history");
		}
		case SHELL_ZSH: {
			char* path = shell_var("zsh", "HISTFILE");
			if (is_absolute(path) && path_exists(path)) {
				return path;
			}
			free(path);
			const char* home = home_path();
			if (!home) {
				return NULL;
			}
			const char* dir = getenv("ZDOTDIR");
			if (!is_absolute(dir)) {
				dir = home;
			}

			const char* names[] = {".zsh_history", ".histfile", ".zhistory", NULL};

			return guess_filename(dir, names);
		}
		case SHELL_FISH: {
			char* data = data_path();
			if (!data) {
				return NULL;
			}

			char* session = shell_var("fish", "fish_history");
			const char* name = session && strcmp(session, "default") != 0 ? session : "fish";
			char rel[NAME_MAX + 1];
			int n = snprintf(rel, sizeof(rel), "fish/%s_history", name);
			free(session);

			char* path = n > 0 && (size_t)n < sizeof(rel)
							 ? join_existing(data, rel)
							 : join_existing(data, "fish/fish_history");
			free(data);
			return path;
		}
		default:
			return NULL;
	}
}
