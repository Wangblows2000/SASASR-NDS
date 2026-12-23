#include <nitro/types.h>
#include "engine/Text/StringConvert.h"

#pragma thumb on

char *String_WideToNarrow(const u16 *s) {
    char *d = sNarrowString;
    do {
        *d = *s++;
    } while (*d++ != 0);
    return sNarrowString;
}

#pragma thumb reset
