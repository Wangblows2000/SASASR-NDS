/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 cardi_arg[];
extern u8 cardi_common[];
s32 MIi_CpuClearFast();
s32 DC_FlushRange();
void CARDi_OnFifoRecv();
s32 PXI_SetFifoRecvCallback();

void CARDi_InitCommand(void) {
    *(u32 *)cardi_common = (u32)cardi_arg;
    MIi_CpuClearFast(0, cardi_arg, 0x60);
    DC_FlushRange(cardi_arg, 0x60);
    PXI_SetFifoRecvCallback(0xb, (u32)CARDi_OnFifoRecv);
}

#pragma thumb reset
