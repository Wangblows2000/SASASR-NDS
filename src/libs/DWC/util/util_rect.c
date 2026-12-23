#include <nitro/types.h>
#include "libs/DWC/util/util_rect.h"

#pragma thumb on

void DWCUtilRect_SetPoint(s32 p0, s32 p1, u8 *p2) {
    *(u16 *)p2 = p0;
    *(u16 *)((u8 *)p2 + 0x2) = p1;
}

void DWCUtilRect_Set(u16 a, u16 b, u16 c, u16 d, u16 *out) {
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
}

#pragma thumb reset

