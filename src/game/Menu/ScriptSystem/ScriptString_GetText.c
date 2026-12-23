/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210904c[];
s32 OS_SPrintf();

void ScriptString_GetText(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        if (*(u8 *)t0 != 0) {
            OS_SPrintf(*(u32 *)p1, data_0210904c, t0);
        }
    }
}

#pragma thumb reset
