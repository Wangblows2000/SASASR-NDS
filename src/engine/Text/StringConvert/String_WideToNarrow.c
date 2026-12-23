#include <nitro/types.h>

#pragma thumb on

extern char sNarrowString[];

char *String_WideToNarrow(const u16 *s) {
    char *d = sNarrowString;
    do {
        *d = *s++;
    } while (*d++ != 0);
    return sNarrowString;
}

#pragma thumb reset
