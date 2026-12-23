/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MainLoop_SetNextState();

void Script_SetNextState(s32 p0, u8 *p1) {
    MainLoop_SetNextState(*(u32 *)*(u32 *)((u8 *)p1 + 0xc), p1);
}

#pragma thumb reset
