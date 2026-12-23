#include <nitro/types.h>

typedef struct {
    u8 pad[0xa0];
    void *list0;
    u8 *ctx;
    u8 pad2[4];
    volatile s16 flags;
    u8 pad3;
    s8 type;
} UnkStruct_Sock;

typedef struct {
    void *func;
    UnkStruct_Sock *sock;
} UnkStruct_Msg;

void OS_JoinThread(void *p);
void CPS_TcpShutdown(void);
void CPS_TcpClose(void);
void CPS_SocRelease(void);
void CPS_SocUnRegister(void);
s32 SOCLi_SendCommandPacket(void *list, void *p);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void SOCLi_SocketUnregister(UnkStruct_Sock *s);
void SOCLi_SocketRegisterTrash(UnkStruct_Sock *s);

#pragma thumb on

static inline BOOL IsTcp(UnkStruct_Sock *s) {
    s8 t = s->type;
    BOOL r = TRUE;
    if (t != 0 && t != 4) {
        r = FALSE;
    }
    return r;
}

s32 SOCLi_CloseCallBack(UnkStruct_Msg *msg) {
    UnkStruct_Sock *s = msg->sock;
    u32 e;

    if (IsTcp(s)) {
        OS_JoinThread(s->ctx + 0x20);
        CPS_TcpShutdown();
        CPS_TcpClose();
        CPS_SocRelease();
    }
    CPS_SocUnRegister();
    s->flags &= ~6;
    SOCLi_SendCommandPacket(s->type == 2 ? (void *)s->ctx : s->list0, NULL);
    e = OS_DisableInterrupts();
    SOCLi_SocketUnregister(s);
    SOCLi_SocketRegisterTrash(s);
    OS_RestoreInterrupts(e);
    s->flags |= 0x20;
    return 0;
}

#pragma thumb reset
