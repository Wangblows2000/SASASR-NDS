/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 DWCi_IsNodeInfoValid();

void DWCi_IsNewNodeInfoValid(void) {
    s32 t0 = DWCi_GetMatchCnt();
    DWCi_IsNodeInfoValid((t0 + 0x554), 0x554);
}

#pragma thumb reset
