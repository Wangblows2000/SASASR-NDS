/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 OS_RestoreInterrupts();

void WFSi_SetParentPacketSize(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)p0 + 0x548) = p1;
    *(u32 *)((u8 *)p0 + 0x544) = 1;
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
