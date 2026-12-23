/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021135c0[];
s32 strstr();
s32 SBServerParseKeyVals();
s32 current_time();
s32 FIFORemove();

void ParseSingleGOAReply(u8 *p0, u8 *p1, s32 p2) {
    s32 t0 = strstr(p2, data_021135c0);
    s32 v1 = 1;
    if (t0 == 0) {
        v1 = 0;
    }
    SBServerParseKeyVals(p1, p2);
    if (v1 != 0) {
        s32 t2 = *(u8 *)((u8 *)p1 + 0x14);
        s32 v3 = 4;
        if ((4 & *(u8 *)((u8 *)p1 + 0x14)) != 0) {
            v3 = 0x41;
        } else {
            v3 = 0x42;
        }
        *(u8 *)((u8 *)p1 + 0x14) = (v3 | t2);
        s32 t4 = *(u8 *)((u8 *)p1 + 0x14);
        s32 t5 = (0xf3 & *(u8 *)((u8 *)p1 + 0x14));
        *(u8 *)((u8 *)p1 + 0x14) = t5;
        s32 t6 = current_time(t5, t4);
        *(u32 *)((u8 *)p1 + 0x1c) = (t6 - *(u32 *)((u8 *)p1 + 0x1c));
        FIFORemove(((u8 *)p0 + 0x8), p1);
        ((s32 (*)())*(u32 *)((u8 *)p0 + 0x44))(p0, 0, p1, *(u32 *)((u8 *)p0 + 0x48));
    }
}

#pragma thumb reset
