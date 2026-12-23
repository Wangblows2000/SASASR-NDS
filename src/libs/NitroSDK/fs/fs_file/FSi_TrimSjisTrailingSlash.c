#include <nitro/types.h>

#pragma thumb on

int STD_GetStringLength(const char *s);
int FSi_DecrementSjisPosition(const char *s, int len);

int FSi_TrimSjisTrailingSlash(char *path) {
    int len = STD_GetStringLength(path);
    int i = FSi_DecrementSjisPosition(path, len);
    if (i >= 0 && ((u8)path[i] == '/' || (u8)path[i] == '\\')) {
        len = i;
        path[i] = 0;
    }
    return len;
}

#pragma thumb reset
