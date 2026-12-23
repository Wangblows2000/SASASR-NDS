#include <nitro/types.h>

#pragma thumb on

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void CARDi_PulledOutCallback(u32 tag, u32 data, u32 err);

void CARDi_CheckPulledOutCore(u32 id) {
    volatile u32 cur = *(u32 *)0x02fffc00;
    if (id != cur) {
        u32 en = OS_DisableInterrupts();
        CARDi_PulledOutCallback(0xe, 0x11, 0);
        OS_RestoreInterrupts(en);
    }
}

#pragma thumb reset
