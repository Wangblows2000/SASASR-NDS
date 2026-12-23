#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

void DWCi_MOV_MBP_KickChild(u16 aid) {
    if (MB_CommResponseRequest(aid, 0) == 0) {
        u16 mask = ~(1 << aid);
        u32 e = OS_DisableInterrupts();
        sWork_mov_mbp->f2 &= mask;
        sWork_mov_mbp->f4 &= mask;
        sWork_mov_mbp->f6 &= mask;
        sWork_mov_mbp->f8 &= mask;
        sWork_mov_mbp->fa &= mask;
        sWork_mov_mbp->fc &= mask;
        OS_RestoreInterrupts(e);
        MB_DisconnectChild(aid);
    } else {
        u32 e = OS_DisableInterrupts();
        sWork_mov_mbp->f4 &= (u16)~(1 << aid);
        sWork_mov_mbp->f2 &= (u16)~(1 << aid);
        OS_RestoreInterrupts(e);
    }
}

#pragma thumb reset
