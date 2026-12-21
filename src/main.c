#include "history/io.h"
#include "history/sources.h"
#include "utils/paths.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
	char* path = history_path(SHELL_FISH);
	printf("%s\n", path);
	free(path);
}
