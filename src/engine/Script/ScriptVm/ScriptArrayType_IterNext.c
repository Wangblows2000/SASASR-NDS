/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void ScriptArrayType_IterNext(s32 p0, s32 p1, u8 *p2) {
    *(u32 *)p2 = (*(u32 *)p2 + 0x1);
}

#pragma thumb reset
