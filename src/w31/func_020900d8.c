#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

s32 func_02074e40(u8 *);
s32 func_0208fd10(s32);
BOOL func_02074dc8(u8 *);
void func_020900a4(u8 *, s32, s32);

BOOL func_020900d8(u8 *items, s32 n, s32 id) {
    s32 off = n * 12;
    s32 i;
    s32 r;
    if (func_02074e40(items + off) == 1) {
        return FALSE;
    }
    for (i = 0; i < n; i++) {
        r = func_0208fd10(i);
        if (r != 0 && r == id) {
            if (func_02074dc8(items + off) && !func_02074dc8(items + i * 12)) {
                func_020900a4(items, i, n);
            } else {
                func_020900a4(items, n, i);
            }
            data_0212043c.ctx->unk1D = 1;
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
