#include "history/sources.h"
#include "utils/paths.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>

int main(void) {
	const char* bash_path = history_path(SHELL_BASH);
	if (bash_path == NULL) {
		return 1;
	}
	const char* fish_path = history_path(SHELL_FISH);
	if (fish_path == NULL) {
		return 1;
	}
	const char* zsh_path = history_path(SHELL_ZSH);
	if (zsh_path == NULL) {
		return 1;
	}

	FILE* bash_file = fopen(bash_path, "r");
	if (bash_file == NULL) {
		fprintf(stderr, "cactus: can't open %s: %s\n", bash_path, strerror(errno));
	}
	FILE* fish_file = fopen(fish_path, "r");
	if (fish_file == NULL) {
		fprintf(stderr, "cactus: can't open %s: %s\n", fish_path, strerror(errno));
	}
	FILE* zsh_file = fopen(zsh_path, "r");
	if (zsh_file == NULL) {
		fprintf(stderr, "cactus: can't open %s: %s\n", zsh_path, strerror(errno));
	}
}
