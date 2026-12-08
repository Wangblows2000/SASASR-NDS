#include <nitro/types.h>

#pragma thumb on

int func_020dad2c(const char *s);
int func_020cb1d4(const char *s, int len);

int func_020cb254(char *path) {
    int len = func_020dad2c(path);
    int i = func_020cb1d4(path, len);
    if (i >= 0 && ((u8)path[i] == '/' || (u8)path[i] == '\\')) {
        len = i;
        path[i] = 0;
    }
    return len;
}

#pragma thumb reset
