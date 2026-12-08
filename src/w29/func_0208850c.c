#include <nitro/types.h>
#include <w29/rect.h>

#pragma thumb on

void func_02088594(s32 sel, UnkRect_w29 *r);
BOOL func_0208da48(UnkRect_w29 *r);
BOOL func_0208d9e8(UnkRect_w29 *r);

s32 func_0208850c(void) {
    UnkRect_w29 r;
    s32 i;
    i = 1;
    func_02088594(1, &r);
    if (func_0208da48(&r)) {
        return i;
    }
    for (i = 2; i <= 3; i++) {
        func_02088594(i, &r);
        if (func_0208da48(&r)) {
            return i;
        }
    }
    i = 4;
    func_02088594(4, &r);
    if (!func_0208d9e8(&r)) {
        i = 0;
    }
    return i;
}

#pragma thumb reset
