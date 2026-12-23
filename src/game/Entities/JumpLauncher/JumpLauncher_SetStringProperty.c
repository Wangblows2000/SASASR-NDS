/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NameHash_FromString();

void JumpLauncher_SetStringProperty(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = NameHash_FromString(((u8 *)p0 + 0x50), p2);
    *(u32 *)((u8 *)p0 + 0x50) = t0;
}

#pragma thumb reset
