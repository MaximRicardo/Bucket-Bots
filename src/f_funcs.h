#pragma once

#include <stdbool.h>

char *F_file_to_str(const char *path);
// the returned string will always end with a '/'
char *F_get_file_dir(const char *path);
bool F_file_name_starts_with(const char *path, char c);
