#include <nitro/types.h>

s32 func_020da4b4(u32 reg, u32 val, u16 *data);

#pragma thumb on
s32 func_020da634(BOOL *a, BOOL *b) {
    u16 v;
    s32 r = func_020da4b4(0xf, 3, &v);
    if (r == 0) {
        if (a != NULL) {
            *a = (v & 8) ? TRUE : FALSE;
        }
        if (b != NULL) {
            *b = (v & 4) ? TRUE : FALSE;
        }
    }
    return r;
}
#pragma thumb reset
