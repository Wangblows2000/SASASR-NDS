#include <nitro/types.h>
#include <w29/rect.h>

#pragma thumb on

void func_02088594(s32 sel, UnkRect_w29 *r);
BOOL func_0208d988(UnkRect_w29 *r);

s32 func_02088568(void) {
    UnkRect_w29 r;
    s32 i;
    for (i = 2; i <= 3; i++) {
        func_02088594(i, &r);
        if (func_0208d988(&r)) {
            return i;
        }
    }
    return 0;
}

#pragma thumb reset
