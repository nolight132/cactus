// Joins `a` and `b` with a slash, ignoring any trailing slashes on `a`.
//
// - **Owned.**
// - **Fails:** `NULL` if allocation fails.
char* path_join(const char* a, const char* b) __attribute__((malloc, nonnull, warn_unused_result));

// Whether `path` starts with a slash. `NULL` is false.
bool is_absolute(const char* path);

// Whether something exists at `path`.
bool path_exists(const char* path);

// Joins `dir` and `name` like `path_join`, and returns the result only if a file exists there.
//
// - **Owned.**
// - **Fails:** `NULL` if nothing exists at the joined path, or if allocation fails.
char* join_existing(const char* dir, const char* name)
	__attribute__((malloc, nonnull, warn_unused_result));

// Returns a path to the home directory of the effective user of the calling process.
// Ignores `$HOME` unless it is an absolute path.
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
