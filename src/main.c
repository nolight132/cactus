#include "history/io.h"
#include "history/sources.h"
#include "utils/paths.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
	char* fish_path = history_path(SHELL_FISH);
	if (fish_path == NULL) {
		return 1;
	}
	char* buf;
	if (read_file(fish_path, &buf) < 0) {
		free(fish_path);
		return 1;
	}
	printf("%s", buf);
	free(buf);
	free(fish_path);
}
