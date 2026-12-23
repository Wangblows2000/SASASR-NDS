/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilTask_AddEx();

void DWCUtilTask_Add(s32 p0, s32 p1, s32 p2, s32 p3) {
    DWCUtilTask_AddEx(p0, p1, p2, p3, 0);
}

#pragma thumb reset
