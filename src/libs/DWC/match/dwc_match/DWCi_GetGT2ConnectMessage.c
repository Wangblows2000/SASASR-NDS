/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
extern u8 data_0210ec1c[];
s32 OS_SNPrintf();

void DWCi_GetGT2ConnectMessage(s32 p0, s32 p1) {
    s32 t0 = DWCi_GetMatchCnt();
    OS_SNPrintf(p0, p1, data_0210ec1c, *(u32 *)((u8 *)t0 + 0x678));
}

#pragma thumb reset
