#include <nitro/types.h>

#pragma thumb on

void OS_LockMutex(void *p);
void OS_UnlockMutex(void *p);

void DWC_Http_Abort(u8 *o) {
    if (o[0x1000] == 0xff) {
        OS_LockMutex(o + 0x1c34);
        *(u32 *)(o + 0x1c4c) = 1;
        OS_UnlockMutex(o + 0x1c34);
    }
}

#pragma thumb reset
