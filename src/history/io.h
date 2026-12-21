#include <sys/types.h>

// Reads the contents of the file at `path` into a new NUL-terminated buffer and stores it in `*buf`.
// Returns the number of bytes read.
//
// - **Owned:** `*buf`.
// - **Fails:** `-1` if opening, reading or allocation fails, with `*buf` set to `NULL`.
ssize_t read_file(const char* path, char** buf) __attribute__((warn_unused_result));
