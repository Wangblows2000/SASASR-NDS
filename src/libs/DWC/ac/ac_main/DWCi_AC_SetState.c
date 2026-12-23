#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

u8 DWCi_AC_ToPublicApType(u8 v);

void DWCi_AC_SetState(u8 st) {
    u8 *p = (u8 *)DWCi_AC_GetMemory(1);
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    p[9] = st;
    if (st < 0x10 && st > p[0x16]) {
        p[0x16] = st;
        if (st > 7) {
            p[0x15] = DWCi_AC_ToPublicApType(o[0xd0d]);
            p[0x14] = (o + o[0xd13] * 4)[0x444];
        }
    }
}

#pragma thumb reset
