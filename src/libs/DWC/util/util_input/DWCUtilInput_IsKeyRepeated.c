/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sInput_util_input[];

s32 DWCUtilInput_IsKeyRepeated(s32 p0) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 0;
    }
    if ((s32)p0 == (*(u16 *)((u8 *)*(u32 *)((u8 *)sInput_util_input + 0x4) + 0x34) & (s32)p0)) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
