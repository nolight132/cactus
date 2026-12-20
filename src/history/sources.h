// Represents the shell type.
typedef enum Shell { SHELL_BASH, SHELL_ZSH, SHELL_FISH } Shell;

// Returns a path to the `shell` history file.
//
// - **Owned.**
// - **Fails:** `NULL` if the home directory cannot be determined, `shell` is not a known
//   shell, or allocation fails.
char* history_path(enum Shell shell) __attribute__((malloc, warn_unused_result));
