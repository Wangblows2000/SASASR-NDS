#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

BOOL func_020d1300(u16 aid);

BOOL func_0208a8c0(void) {
    u16 aid;
    if (data_0212037c->f2 == 0) {
        return FALSE;
    }
    for (aid = 1; aid < 16; aid++) {
        if ((data_0212037c->f2 & (1 << aid)) && !func_020d1300(aid)) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
