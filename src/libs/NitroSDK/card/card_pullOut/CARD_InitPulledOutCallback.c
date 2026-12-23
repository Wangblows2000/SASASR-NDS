/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 PXI_Init();
extern u8 sPulledOutState_card_pullOut[];
void CARDi_PulledOutCallback();
s32 PXI_SetFifoRecvCallback();

void CARD_InitPulledOutCallback(void) {
    PXI_Init();
    *(u32 *)sPulledOutState_card_pullOut = 0;
    *(u32 *)((u8 *)sPulledOutState_card_pullOut + 0x4) = 0;
    PXI_SetFifoRecvCallback(0xe, (u32)CARDi_PulledOutCallback);
    *(u32 *)((u8 *)sPulledOutState_card_pullOut + 0x8) = 0;
}

#pragma thumb reset
