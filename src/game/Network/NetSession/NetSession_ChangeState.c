/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetSession_UpdateStatesEqual();

void NetSession_ChangeState(s32 p0, s32 p1) {
    if ((s32)p1 != *(u32 *)((u8 *)p0 + 0x3e8)) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0xd4);
        s32 v1 = (s32)p1;
        s32 v2 = t0;
        if (t0 != 0) {
            *(u32 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p0 + 0xd5) << 2)) + 0x3d8) = v1;
            *(u32 *)((u8 *)p0 + 0x3e8) = v1;
            *(u8 *)((u8 *)p0 + 0x3ec) = 1;
            v1 = 0x3ec;
            v2 = 1;
        } else {
            *(u32 *)((u8 *)p0 + 0x3e8) = v1;
        }
        NetSession_UpdateStatesEqual(p0, v1, v2);
    }
}

#pragma thumb reset
