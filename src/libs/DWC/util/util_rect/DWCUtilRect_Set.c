#include <nitro/types.h>

#pragma thumb on

void DWCUtilRect_Set(u16 a, u16 b, u16 c, u16 d, u16 *out) {
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
}

#pragma thumb reset
