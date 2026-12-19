// Functions marked **Owned** return NULL if allocation fails, in addition to any NULL cases listed.

// Joins `a` and `b` with a slash, ignoring any trailing slashes on `a`.
//
// - **Owned.**
char* path_join(const char* a, const char* b) __attribute__((malloc, nonnull, warn_unused_result));

// Returns a path to the home directory of the
// effective user of the calling process.
//
// - **NULL** if the home directory cannot be determined.
// - **Borrowed.** Valid until the next change to `$HOME` or the next call to `getpwuid()`.
const char* home_path(void) __attribute__((warn_unused_result));

// Returns a path to the data directory of the effective user of the
// calling process. Returns `$HOME/.local/share` if `XDG_DATA_HOME` is not set
//
// - `NULL` if the home directory cannot be determined
// - **Owned.**
char* data_path(void) __attribute__((malloc, warn_unused_result));
