#include "utils/paths.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
	const char* home = home_path();
	char* data = data_path();

	if (!home || !data) {
		free(data);
		return 1;
	}

	printf("home: %s\n", home);
	printf("data: %s\n", data);

	free(data);
}
