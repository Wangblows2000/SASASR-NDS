/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void MissionMode_UpdateFinished(u8 *p0) {
    ((s32 (*)())*(u32 *)(*(u32 *)p0 + 0x80))(p0, *(u32 *)(*(u32 *)p0 + 0x80));
}

#pragma thumb reset
