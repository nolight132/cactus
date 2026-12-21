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

static char* if_exists(char* path) {
	if (path && access(path, F_OK) != 0) {
		free(path);
		return NULL;
	}
	return path;
}

static char* guess_zsh_history(const char* home) {
	static const char* const names[] = {".zsh_history", ".histfile", ".zhistory"};

	const char* dir = getenv("ZDOTDIR");
	if (!dir || dir[0] != '/') {
		dir = home;
	}

	for (size_t i = 0; i < ARRAY_LEN(names); i++) {
		char* path = path_join(dir, names[i]);
		if (!path) {
			return NULL;
		}
		path = if_exists(path);
		if (path) {
			return path;
		}
	}
	return NULL;
}

char* history_path(enum Shell shell) {
	const char* home = home_path();
	if (!home) {
		return NULL;
	}

	switch (shell) {
		case SHELL_BASH: {
			char* path = shell_var("bash", "HISTFILE");
			return path ? path : if_exists(path_join(home, ".bash_history"));
		}
		case SHELL_ZSH: {
			char* path = shell_var("zsh", "HISTFILE");
			return path ? path : guess_zsh_history(home);
		}
		case SHELL_FISH: {
			char* data = data_path();
			if (!data) {
				return NULL;
			}

			char* session = shell_var("fish", "fish_history");
			bool guessed = session == NULL;
			const char* name = session && strcmp(session, "default") != 0 ? session : "fish";
			char rel[NAME_MAX + 1];
			int n = snprintf(rel, sizeof(rel), "fish/%s_history", name);
			free(session);

			char* path = n > 0 && (size_t)n < sizeof(rel) ? path_join(data, rel) : NULL;
			free(data);
			return guessed ? if_exists(path) : path;
		}
		default:
			return NULL;
	}
}
