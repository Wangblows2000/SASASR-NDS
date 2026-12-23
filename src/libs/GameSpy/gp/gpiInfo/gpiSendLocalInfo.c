/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gpiAppendStringToBuffer();

s32 gpiSendLocalInfo(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = gpiAppendStringToBuffer(p0, (*(u32 *)p0 + 0x5e0), p1, p1);
    s32 v2 = t1;
    if (t1 == 0) {
        s32 t3 = gpiAppendStringToBuffer(p0, (t0 + 0x5e0), p2);
        s32 v4 = t3;
        if (t3 == 0) {
            v4 = 0;
        }
        v2 = v4;
    }
    return v2;
}

#pragma thumb reset
