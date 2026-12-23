/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strchr();
s32 DWC_SetCommonKeyValueString();
s32 strlen();

void DWC_AddCommonKeyValueString(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = strchr(p2, 0);
    DWC_SetCommonKeyValueString(p0, p1, t0, p3);
    strlen(p2);
}

#pragma thumb reset
