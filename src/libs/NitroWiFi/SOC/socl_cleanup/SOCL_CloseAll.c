#include <nitro/types.h>

typedef struct UnkStruct_Sock {
    u8 pad[0xac];
    s16 flags;
    u8 pad2[0xa];
    struct UnkStruct_Sock *next;
} UnkStruct_Sock;

extern UnkStruct_Sock *SOCLiSocketList;
extern UnkStruct_Sock *SOCLiUDPSendSocket;
extern void *SOCLiSocketListTrash;
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void SOCL_Close(UnkStruct_Sock *s);

#pragma thumb on

s32 SOCL_CloseAll(void) {
    UnkStruct_Sock *s;
    u32 e;

    for (;;) {
        e = OS_DisableInterrupts();
        for (s = SOCLiSocketList; s != NULL; s = s->next) {
            if (s != SOCLiUDPSendSocket && !(s->flags & 0x10)) {
                break;
            }
        }
        OS_RestoreInterrupts(e);
        if (s == NULL) {
            break;
        }
        SOCL_Close(s);
    }
    s = SOCLiSocketList;
    if (s == NULL || (s == SOCLiUDPSendSocket && s->next == NULL)) {
        if (SOCLiSocketListTrash == NULL) {
            return 0;
        }
    }
    return -26;
}

#pragma thumb reset
