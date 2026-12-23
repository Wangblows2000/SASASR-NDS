/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVariant_Assign();

s32 ScriptArrayType_SetAt(s32 p0, u8 *p1, s32 p2, s32 p3) {
    s32 t0 = *(u32 *)p1;
    s32 v1 = (s32)p0;
    if ((s32)p2 >= 0) {
        s32 t2 = *(u32 *)t0;
        s32 v3 = t2;
        if ((s32)p2 < t2) {
            s32 t4 = ScriptVariant_Assign((*(u32 *)((u8 *)t0 + 0x8) + ((s32)p2 << 3)), p3);
            v3 = t4;
        }
        v1 = v3;
    }
    return v1;
}

#pragma thumb reset
