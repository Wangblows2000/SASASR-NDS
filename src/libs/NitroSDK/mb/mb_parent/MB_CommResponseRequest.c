#include <nitro/types.h>
#include <w47/wmwork.h>

#pragma thumb on

BOOL MB_CommResponseRequest(u32 idx, u32 mode) {
    u16 b;
    u32 a;
    s32 e = OS_DisableInterrupts();
    switch (mode) {
    case 0:
        a = 10;
        b = 4;
        break;
    case 1:
        a = 10;
        b = 3;
        break;
    case 2:
        a = 14;
        b = 2;
        break;
    case 3:
        a = 7;
        b = 5;
        break;
    default:
        OS_RestoreInterrupts(e);
        return FALSE;
    }
    if (gMBParentWork != NULL && IsChildAidValid(idx)) {
        u32 i = idx - 1;
        u8 *w = gMBParentWork;
        if (a == ((u32 *)(w + 0x14e8))[i]) {
            ((u16 *)(w + 0x1754))[i] = b;
            OS_RestoreInterrupts(e);
            return TRUE;
        }
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
