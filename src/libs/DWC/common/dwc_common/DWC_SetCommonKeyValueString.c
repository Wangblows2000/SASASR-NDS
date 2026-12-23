/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210eb98[];
s32 OS_SNPrintf();
s32 strlen();

void DWC_SetCommonKeyValueString(s32 p0, s32 p1, s32 p2, s32 p3) {
    OS_SNPrintf(p2, 0x1000, data_0210eb98, p3, p0, p3, p1);
    strlen(p2);
}

#pragma thumb reset
