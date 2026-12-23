/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 GateList_Add();

void MissionMode_AddGate(s32 p0) {
    GateList_Add(((u8 *)p0 + 0xc));
}

#pragma thumb reset
