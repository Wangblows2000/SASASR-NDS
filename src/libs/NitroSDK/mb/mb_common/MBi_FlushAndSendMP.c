/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DC_FlushRange();
s32 DC_WaitWriteBufferEmpty();
s32 MBi_SendMP();

void MBi_FlushAndSendMP(s32 p0, s32 p1, s32 p2) {
    DC_FlushRange(p2, ((s32)((u8 *)p0 + 0x1f) & ~0x1f));
    DC_WaitWriteBufferEmpty();
    MBi_SendMP(p2, p0, p1);
}

#pragma thumb reset
