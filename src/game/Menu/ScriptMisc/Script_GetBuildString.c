/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02108880[];
extern u8 data_0210886c[];
extern u8 data_02108860[];
extern u8 data_02108874[];
s32 OS_SPrintf();

void Script_GetBuildString(s32 p0, u8 *p1) {
    OS_SPrintf(*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p1 + 0xc) + 0x8), data_02108860, data_0210886c, data_02108874, data_02108880);
}

#pragma thumb reset
