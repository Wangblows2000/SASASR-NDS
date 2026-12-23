/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 gMBParentWork[];
s32 OS_RestoreInterrupts();

void MB_CommSetParentStateCallback(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)gMBParentWork;
    *(u32 *)((u8 *)t1 + 0x14e4) = p0;
    OS_RestoreInterrupts(t0, 0x14e4, t1);
}

#pragma thumb reset
