/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210bf08[];
s32 OS_SPrintf();

void ScriptVm_FormatUint(s32 p0, s32 p1) {
    OS_SPrintf(p0, data_0210bf08, p1);
}

#pragma thumb reset
