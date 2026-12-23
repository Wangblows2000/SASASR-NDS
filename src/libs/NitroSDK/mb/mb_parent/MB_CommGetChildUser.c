#include <nitro/types.h>
#include <w47/wmwork.h>

#pragma thumb on

void *MB_CommGetChildUser(u32 idx) {
    s32 e = OS_DisableInterrupts();
    if (gMBParentWork != NULL && IsChildAidValid(idx)) {
        MI_CpuCopy8(gMBParentWork + 0x1340 + (idx - 1) * 0x16, gMBParentWork + 0x1772, 0x16);
        OS_RestoreInterrupts(e);
        return gMBParentWork + 0x1772;
    }
    OS_RestoreInterrupts(e);
    return NULL;
}

#pragma thumb reset
