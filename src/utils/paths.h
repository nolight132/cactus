// Joins `a` and `b` with a slash, ignoring any trailing slashes on `a`.
//
// - **Owned.**
// - **Fails:** `NULL` if allocation fails.
char* path_join(const char* a, const char* b) __attribute__((malloc, nonnull, warn_unused_result));

// Returns a path to the home directory of the effective user of the calling process.
//
// - **Borrowed:** valid until the next change to `$HOME` or the next call to `getpwuid()`.
// - **Fails:** `NULL` if the home directory cannot be determined.
const char* home_path(void) __attribute__((warn_unused_result));

// Returns a path to the data directory of the effective user of the calling process.
// Falls back to `$HOME/.local/share` if `XDG_DATA_HOME` is unset or not an absolute path.
//
// - **Owned.**
// - **Fails:** `NULL` if the fallback needs a home directory that cannot be determined, or if
//   allocation fails.
char* data_path(void) __attribute__((malloc, warn_unused_result));
