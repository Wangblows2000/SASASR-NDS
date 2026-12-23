#include <nitro/types.h>
#include "w15/sgl.h"

#pragma thumb on

void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);
BOOL BlockHeap_GetBlockSize(UnkSglSub_w15 *s, s32 a, s32 b);

BOOL LockedHeap_GetBlockSize(UnkSgl_w15 *p, s32 a, s32 b) {
    void *m = p->f24;
    OS_LockMutex(m);
    if (BlockHeap_GetBlockSize(&p->sub, a, b)) {
        OS_UnlockMutex(m);
        return TRUE;
    }
    OS_UnlockMutex(m);
    return FALSE;
}

#pragma thumb reset
