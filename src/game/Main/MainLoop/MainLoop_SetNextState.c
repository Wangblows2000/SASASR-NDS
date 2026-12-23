/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gMainLoop[];

void MainLoop_SetNextState(s32 p0) {
    *(u32 *)((u8 *)gMainLoop + 0x10) = p0;
    *(u8 *)((u8 *)gMainLoop + 0x2) = 1;
}

#pragma thumb reset
