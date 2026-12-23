/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_GetMatchCnt();
s32 DWCi_CancelPreConnectedServerProcess();

void DWCi_RestartAfterClientClosed(s32 p0) {
    s32 t0 = DWCi_GetMatchCnt();
    if (*(u8 *)((u8 *)t0 + 0x629) != 1) {
        DWCi_CancelPreConnectedServerProcess(p0, 0x629);
    }
}

#pragma thumb reset
