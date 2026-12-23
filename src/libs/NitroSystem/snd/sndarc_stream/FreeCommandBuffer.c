/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sFreeCommandList[];
s32 NNS_FndAppendListObject();
s32 OS_RestoreInterrupts();

void FreeCommandBuffer(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    NNS_FndAppendListObject(sFreeCommandList, p0);
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
