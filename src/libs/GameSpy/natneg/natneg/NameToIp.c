/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 inet_addr();
s32 SOC_GetHostByName();

s32 NameToIp(s32 p0) {
    s32 t0 = inet_addr();
    s32 v1 = t0;
    if (t0 == -1) {
        s32 t2 = SOC_GetHostByName(p0, -1);
        if (t2 == 0) {
            return 0;
        }
        v1 = *(u32 *)*(u32 *)*(u32 *)((u8 *)t2 + 0xc);
    }
    return v1;
}

#pragma thumb reset
