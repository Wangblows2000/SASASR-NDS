/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptArrayType_GetLength(s32 p0, u8 *p1) {
    return *(u32 *)*(u32 *)p1;
}

#pragma thumb reset
