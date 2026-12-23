#include <nitro/types.h>

#pragma thumb on

char *BucketReplaceBackslashes(char *s) {
    char *ret = s;
    char c;
    while ((c = *s) != 0) {
        if (c == '\\') {
            *s = '/';
        }
        s++;
    }
    return ret;
}

#pragma thumb reset
