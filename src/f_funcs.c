#include "f_funcs.h"
#include "err_funcs.h"
#include "isize.h"
#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *open_file(const char *path)
{
    FILE *f = fopen(path, "r");
    if (!f) {
        Err_crash("couldn't open the map file '%s': %s\n", path,
                  strerror(errno));
    }

    return f;
}

static void str_insert_front(char **str, const char *other)
{
    isize_t str_len = strlen(*str);
    isize_t other_len = strlen(other);

    *str = realloc(*str, (str_len + other_len + 1) * sizeof(**str));
    memmove(*str, &(*str)[other_len], str_len);
    memcpy(*str, other, other_len);
    (*str)[str_len + other_len] = '\0';
}

char *F_file_to_str(const char *path)
{
    FILE *f = open_file(path);

    fseek(f, 0, SEEK_END);
    isize_t len = ftell(f);
    rewind(f);

    char *str = malloc((len + 1) * sizeof(*str));

    for (isize_t i = 0; i < len; ++i)
        str[i] = fgetc(f);

    str[len] = '\0';

    fclose(f);
    return str;
}

char *F_get_file_dir(const char *path)
{
    char *dir = malloc((strlen(path) + 3) * sizeof(*dir));
    strcpy(dir, path);

    isize_t i;
    for (i = strlen(dir) - 1; i >= 0; --i) {
        if (dir[i] == '/')
            break;
    }

    dir[i + 1] = '\0';
    if (strlen(dir) == 0)
        str_insert_front(&dir, "./");
    else
        assert(dir[i] == '/');
    return dir;
}

bool F_file_name_starts_with(const char *path, char c)
{
    for (isize_t i = strlen(path) - 2; i >= 0; --i) {
        if (path[i] == '/') {
            return path[i + 1] == c;
        }
    }

    return false;
}
