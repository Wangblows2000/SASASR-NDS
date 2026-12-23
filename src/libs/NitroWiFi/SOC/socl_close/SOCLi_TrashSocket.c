#include <nitro/types.h>

extern void *SOCLiSocketListTrash;
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void SOCLi_CleanupSocket(void);

#pragma thumb on

void SOCLi_TrashSocket(void) {
    void **head;
    u32 e;

    e = OS_DisableInterrupts();
    head = &SOCLiSocketListTrash;
    while (*head != NULL) {
        SOCLi_CleanupSocket();
    }
    OS_RestoreInterrupts(e);
}

#pragma thumb reset
