#include "history/sources.h"
#include "utils/paths.h"
#include <stdlib.h>

char* history_path(enum Shell shell) {
	const char* home = home_path();
	if (!home) {
		return NULL;
	}

	switch (shell) {
		case SHELL_BASH:
			return path_join(home, ".bash_history");
		case SHELL_ZSH:
			return path_join(home, ".zsh_history");
		case SHELL_FISH: {
			char* data = data_path();
			if (!data) {
				return NULL;
			}
			// TODO: read `$HISTFILE`
			char* fish_history = path_join(data, "fish/fish_history");
			free(data);
			return fish_history;
		}
		default:
			return NULL;
	}
}
