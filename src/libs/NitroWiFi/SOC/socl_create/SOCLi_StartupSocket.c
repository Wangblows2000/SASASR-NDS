#include <nitro/types.h>
#include <w40/soc.h>

s32 SOCLi_GetSizeSocket(void *cfg);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void SOCLi_InitSocket(void *s, void *cfg);
void SOCLi_SocketRegister(void *s);

#pragma thumb on

void *SOCLi_StartupSocket(void *cfg) {
    s32 size = SOCLi_GetSizeSocket(cfg);
    u32 e = OS_DisableInterrupts();
    void *s = SOCLiConfigPtr->alloc(size);

    if (s != NULL) {
        MI_CpuFill8(s, 0, size);
        SOCLi_InitSocket(s, cfg);
        SOCLi_SocketRegister(s);
    }
    OS_RestoreInterrupts(e);
    return s;
}

#pragma thumb reset
