/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 DWCi_CloseAllConnections();
s32 DWCi_RestartFromCancel();

void DWCi_CloseAllAndRestart(void) {
    s32 t0 = DWCi_GetMatchCnt();
    s32 t1 = *(u8 *)((u8 *)t0 + 0x15);
    if (t1 != 2) {
        s32 t2 = DWCi_GetMatchCnt(t1);
        s32 t3 = *(u8 *)((u8 *)t2 + 0x15);
        if (t3 != 3) {
            DWCi_CloseAllConnections(t3);
            DWCi_RestartFromCancel(1);
        }
    }
}

#pragma thumb reset
