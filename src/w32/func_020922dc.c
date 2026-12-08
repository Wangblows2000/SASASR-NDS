#include <nitro/types.h>
#include <w32/ctx.h>

#pragma thumb on

BOOL func_020922dc(void) {
    BOOL r = TRUE;
    u8 *ctx = (u8 *)data_02120454.p;
    if (ctx[0x365] != 2 && ctx[0x35d] == 0) {
        r = FALSE;
    }
    return r;
}

#pragma thumb reset
