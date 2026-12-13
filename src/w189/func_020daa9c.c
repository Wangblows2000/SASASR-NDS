#include <nitro/types.h>

s32 func_020da4b4(s32 a, s32 b, void *out);

#pragma thumb on
s32 func_020daa9c(u32 *out)
{
    u16 v;
    s32 r = func_020da4b4(0xf, 8, &v);
    if (r == 0 && out != NULL) {
        *out = v;
    }
    return r;
}
#pragma thumb reset
