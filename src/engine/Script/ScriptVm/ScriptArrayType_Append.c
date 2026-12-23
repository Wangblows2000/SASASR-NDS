/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptArray_Grow();
s32 ScriptVariant_Assign();

void ScriptArrayType_Append(s32 p0, u8 *p1, s32 p2) {
    s32 t0 = *(u32 *)p1;
    ScriptArray_Grow(*(u32 *)p1, (*(u32 *)*(u32 *)p1 + 0x1));
    ScriptVariant_Assign((*(u32 *)((u8 *)t0 + 0x8) + ((*(u32 *)t0 - 0x1) << 3)), p2);
}

#pragma thumb reset
