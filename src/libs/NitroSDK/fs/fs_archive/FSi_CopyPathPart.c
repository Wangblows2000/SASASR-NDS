#include <nitro/types.h>

#pragma thumb on

int FSi_CopyPathPart(char *dst, int n, const char *src, int max, BOOL *over) {
    int i;
    int lim = (n - 1 < max) ? n - 1 : max;
    for (i = 0; i < lim && src[i] != 0; i++) {
        dst[i] = src[i];
    }
    if (i < max && src[i] != 0) {
        *over = TRUE;
    }
    dst[i] = 0;
    return i;
}

#pragma thumb reset
