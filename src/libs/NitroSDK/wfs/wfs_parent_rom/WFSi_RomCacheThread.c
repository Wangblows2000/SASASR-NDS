#include <nitro/types.h>

void OS_ReceiveMessage(void *q, void **out, u32 block);
void MI_LoadCache(void *a, void *b);

#pragma thumb on

void WFSi_RomCacheThread(u8 *p) {
    for (;;) {
        void *msg = NULL;
        OS_ReceiveMessage(p + 0x20d4, &msg, 1);
        if (msg == NULL) {
            break;
        }
        MI_LoadCache(p + 0x58, p + 4);
    }
}

#pragma thumb reset
