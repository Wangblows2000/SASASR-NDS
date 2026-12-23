/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_UnLockCartridge_veneer();
s32 OS_RestoreInterrupts();

void CTRDGi_UnlockByProcessor(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    if (t0 == 0) {
        OS_UnLockCartridge_veneer(p0, t0);
    }
    OS_RestoreInterrupts(*(u32 *)((u8 *)p1 + 0x4));
}

#pragma thumb reset
