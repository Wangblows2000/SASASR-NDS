#include <nitro/types.h>

typedef struct UnkStruct_Sock {
    u8 pad[0xb8];
    struct UnkStruct_Sock *next;
} UnkStruct_Sock;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);

#pragma thumb on

UnkStruct_Sock **SOCLi_SocketGetNextPtr(UnkStruct_Sock **p, UnkStruct_Sock *s) {
    u32 e = OS_DisableInterrupts();

    while (*p != NULL) {
        if (*p == s) {
            OS_RestoreInterrupts(e);
            return p;
        }
        p = &(*p)->next;
    }
    OS_RestoreInterrupts(e);
    return NULL;
}

#pragma thumb reset
