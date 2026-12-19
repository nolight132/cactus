// Functions marked **Owned** return NULL if allocation fails, in addition to any NULL cases listed.

// Represents the shell type.
typedef enum Shell { SHELL_BASH, SHELL_ZSH, SHELL_FISH } Shell;

// Returns a path to the `shell` history file.
//
// - **NULL** if the path is not available.
// - **Owned.**
char* history_path(enum Shell shell) __attribute__((malloc, warn_unused_result));
