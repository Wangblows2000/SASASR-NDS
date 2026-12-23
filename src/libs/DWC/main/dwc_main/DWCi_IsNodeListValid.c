#include <nitro/types.h>
#include <w32/ctx.h>

#pragma thumb on

BOOL DWCi_IsNodeListValid(void) {
    BOOL r = TRUE;
    u8 *ctx = (u8 *)sWork_dwc_main.p;
    if (ctx[0x365] != 2 && ctx[0x35d] == 0) {
        r = FALSE;
    }
    return r;
}

#pragma thumb reset
