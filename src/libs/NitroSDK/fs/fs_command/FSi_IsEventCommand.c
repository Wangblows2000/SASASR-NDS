#include <nitro/types.h>

#pragma thumb on

BOOL FSi_IsEventCommand(u32 cmd) {
    u32 c = cmd - 9;
    BOOL r = FALSE;
    if (c <= 26) {
        if ((1 << c) & 0x0400030f) {
            r = TRUE;
        } else {
            r = FALSE;
        }
    }
    return r;
}

#pragma thumb reset
