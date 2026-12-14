#include "utils/paths.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
	const char* home = homePath();
	char* data = dataPath();

	if (!home || !data) {
		free(data);
		return 1;
	}

	printf("home: %s\n", home);
	printf("data: %s\n", data);

	free(data);
}
