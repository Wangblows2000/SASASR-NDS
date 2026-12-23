/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOC_GetSockName();
s32 CheckRcode();

void getsockname(s32 p0, u8 *p1, u8 *p2) {
    s32 t0 = *(u32 *)p2;
    *(u8 *)p1 = t0;
    s32 t1 = SOC_GetSockName(p0, p1, t0);
    *(u32 *)p2 = *(u8 *)p1;
    CheckRcode(t1, -1);
}

#pragma thumb reset
