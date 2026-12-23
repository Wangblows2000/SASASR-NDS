/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sFreeCommandList[];
s32 NNS_FndGetNextListObject();
s32 NNS_FndRemoveListObject();
s32 OS_RestoreInterrupts();

s32 AllocCommandBuffer(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = NNS_FndGetNextListObject(sFreeCommandList, 0);
    if (t1 != 0) {
        NNS_FndRemoveListObject(sFreeCommandList, t1);
    }
    OS_RestoreInterrupts(t0);
    return t1;
}

#pragma thumb reset
