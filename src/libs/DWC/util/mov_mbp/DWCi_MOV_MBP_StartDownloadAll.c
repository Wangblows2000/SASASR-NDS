#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

void DWCi_MOV_MBP_ChangeState(s32 a);
void DWCi_MOV_MBP_StartDownload(u16 aid);

void DWCi_MOV_MBP_StartDownloadAll(void) {
    u16 aid;
    DWCi_MOV_MBP_ChangeState(3);
    for (aid = 1; aid < 16; aid++) {
        s32 bit = 1 << aid;
        if ((sWork_mov_mbp->f2 & bit) && !(sWork_mov_mbp->f4 & bit)) {
            if (!(sWork_mov_mbp->f6 & bit)) {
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
                DWCi_MOV_MBP_StartDownload(aid);
            }
        }
    }
}

#pragma thumb reset
