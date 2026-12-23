/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void ScriptVm_AssignProgram(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x4c) = (*(u32 *)((u8 *)t0 + 0x4c) - 0x1);
    }
    *(u32 *)((u8 *)p0 + 0x8) = p1;
    if ((s32)p1 != 0) {
        *(u32 *)((u8 *)p1 + 0x4c) = (*(u32 *)((u8 *)p1 + 0x4c) + 0x1);
    }
}

#pragma thumb reset
