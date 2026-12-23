/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_ReferSymbol();
s32 DWCi_Init();

void DWC_InitForProduction(s32 p0, s32 p1, s32 p2, s32 p3) {
    OSi_ReferSymbol(0x2000bd4);
    DWCi_Init(1, p0, p1, p2, p3);
}

#pragma thumb reset
