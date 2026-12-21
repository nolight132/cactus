// Represents the shell type.
typedef enum Shell { SHELL_BASH, SHELL_ZSH, SHELL_FISH } Shell;

// Returns a path to the `shell` history file, as the shell reports it after reading the user's
// rc files. A path the shell reports may not exist yet. When the shell is missing or reports
// nothing, this falls back to the usual locations and returns one only if it exists. This starts
// an interactive shell, so it is slow and blocks for as long as the rc files take.
//
// - **Owned.**
// - **Fails:** `NULL` if the home directory cannot be determined, `shell` is not a known
//   shell, the shell reports nothing and no usual history file exists, or allocation fails.
char* history_path(enum Shell shell) __attribute__((malloc, warn_unused_result));
