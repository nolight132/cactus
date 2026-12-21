// Represents the shell type.
typedef enum Shell { SHELL_BASH, SHELL_ZSH, SHELL_FISH } Shell;

// Returns a path to the `shell` history file, as the shell reports it after reading
// the user's rc files.
//
// - **Owned.**
// - **Fails:** `NULL` if the home directory cannot be determined, `shell` is not a known
//   shell, no history file exists where one was expected, or allocation fails.
char* history_path(enum Shell shell) __attribute__((malloc, warn_unused_result));
