#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xa4];
    void *ctx;
    u8 pada8[4];
    volatile s16 flags;
    s8 block;
    s8 type;
} W68Sock10;

typedef struct {
    int f0;
    int f4;
} W68SockCnt;

typedef struct {
    u8 pad0[8];
    u32 f8;
} W68Msg10;

extern W68SockCnt SOCLiSocketCount;

int OS_DisableInterrupts(void);
void OS_RestoreInterrupts(int en);
int SOCL_SocketIsInTrash(int sd);
int SOCL_SocketIsInvalid(int sd);
void SOCLi_SendCommandPacket(void *ctx, int x);
W68Msg10 *SOCLi_CreateCommandPacket(void (*cb)(void), void *s, int flags);
void SOCLi_CloseCallBack(void);
void SOCLi_SendCommandPacketToCtrlPipe(W68Sock10 *s, W68Msg10 *m);

static inline BOOL W68_IsOpen(W68Sock10 *s) {
    BOOL r = FALSE;
    if (s != NULL) {
        r = (s->flags & 1) ? TRUE : FALSE;
    }
    return r;
}

static inline BOOL W68_IsStream(W68Sock10 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int SOCL_Close(int sd) {
    W68Sock10 *s = (W68Sock10 *)sd;
    int en;
    W68Msg10 *m;
    if (sd <= 0) {
        return -28;
    }
    en = OS_DisableInterrupts();
    if (SOCL_SocketIsInTrash(sd)) {
        OS_RestoreInterrupts(en);
        return -26;
    }
    if (SOCL_SocketIsInvalid(sd)) {
        OS_RestoreInterrupts(en);
        return 0;
    }
    if (!W68_IsOpen(s)) {
        OS_RestoreInterrupts(en);
        return -39;
    }
    if (s->flags & 0x10) {
        OS_RestoreInterrupts(en);
        return -26;
    }
    OS_RestoreInterrupts(en);
    s->flags |= 0x18;
    if (W68_IsStream(s)) {
        SOCLi_SendCommandPacket(s->ctx, 0);
        SOCLiSocketCount.f0--;
    } else {
        SOCLiSocketCount.f4--;
    }
    m = SOCLi_CreateCommandPacket(SOCLi_CloseCallBack, s, 1);
    m->f8 = 0;
    SOCLi_SendCommandPacketToCtrlPipe(s, m);
    return 0;
}

#pragma thumb reset
