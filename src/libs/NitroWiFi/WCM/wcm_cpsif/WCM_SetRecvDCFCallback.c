/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 wcmCpsifw[];
s32 OS_RestoreInterrupts();

void WCM_SetRecvDCFCallback(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)wcmCpsifw + 0x28) = p0;
    OS_RestoreInterrupts(t0, wcmCpsifw);
}

#pragma thumb reset
