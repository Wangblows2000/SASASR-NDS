#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

void DWCi_MOV_MBP_ChangeState(s32 a);

void DWCi_MOV_MBP_StartRebootAll(void) {
    u16 pending = 0;
    u16 aid;
    for (aid = 1; aid < 16; aid++) {
        s32 bit = 1 << aid;
        if (sWork_mov_mbp->fa & bit) {
            if (MB_CommResponseRequest(aid, 3) == 0) {
                u16 mask = ~bit;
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
                pending |= (u16)bit;
            }
        }
    }
    if (pending == 0) {
        DWCi_MOV_MBP_ChangeState(7);
    } else {
        DWCi_MOV_MBP_ChangeState(4);
    }
}

#pragma thumb reset
