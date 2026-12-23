#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);

void MB_SetUserVolatData(u32 id, const u8 *src, u32 len) {
    u8 *p = sGameInfoList_mb_gameinfo.list;
    s32 e;
    u32 i;
    if (p == NULL) {
        return;
    }
    while (*(u32 *)(p + 0x4b8) != id) {
        if (p == NULL) {
            return;
        }
        p = *(u8 **)(p + 0x4bc);
    }
    e = OS_DisableInterrupts();
    for (i = 0; i < len; i++) {
        p[0x4a8 + i] = src[i];
    }
    OS_RestoreInterrupts(e);
}

#pragma thumb reset
