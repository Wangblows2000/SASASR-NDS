/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WBT_CallPacketSendHook();

void WFS_CallChildPacketSendHook(s32 p0, u8 *p1) {
    s32 t0 = WBT_CallPacketSendHook(((u8 *)p0 + 0x10), *(u32 *)p1, *(u32 *)((u8 *)p1 + 0x4), 0);
    *(u32 *)((u8 *)p1 + 0x4) = t0;
}

#pragma thumb reset
