#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_close.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/SOC/socl_bind.h"
#include "libs/NitroWiFi/SOC/socl_cleanup.h"
#include "libs/NitroWiFi/SOC/socl_command.h"
#include "libs/NitroWiFi/SOC/socl_create.h"
#include "libs/NitroWiFi/SOC/socl_list.h"
#include "libs/NitroWiFi/SOC/socl_read.h"

typedef struct UnkStruct_Msg_SOCLi_FreeCommandPipe UnkStruct_Msg_SOCLi_FreeCommandPipe;
typedef struct W68Msg10 W68Msg10;

struct W68Msg10 {
    u8 pad0[8];
    u32 f8;
};

struct UnkStruct_Msg_SOCLi_FreeCommandPipe {
    void *func;
    void *owner;
    void *queue;
};

#pragma thumb on

BOOL SOCL_IsClosed(s32 s) {
    if (s >= 0 && SOCL_SocketIsInvalid(s) && SOCL_SocketIsInTrash(s) == 0) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL W68_IsOpen(SOCLSocket *s) {
    BOOL r = FALSE;
    if (s != NULL) {
        r = (s->flags & 1) ? TRUE : FALSE;
    }
    return r;
}

static inline BOOL W68_IsStream(SOCLSocket *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int SOCL_Close(int sd) {
    SOCLSocket *s = (SOCLSocket *)sd;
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
        SOCLi_SendCommandPacket(s->sndPipe, 0);
        SOCLiSocketCount.f0--;
    } else {
        SOCLiSocketCount.f4--;
    }
    m = ((W68Msg10 * (*)(void (*)(void), void *, int))SOCLi_CreateCommandPacket)(((void (*)(void))SOCLi_CloseCallBack), s, 1);
    m->f8 = 0;
    SOCLi_SendCommandPacketToCtrlPipe((s32)s, (s32)m);
    return 0;
}

static inline BOOL IsTcp(UnkStruct_Sock_SOCLi_CloseCallBack *s) {
    s8 t = s->type;
    BOOL r = TRUE;
    if (t != 0 && t != 4) {
        r = FALSE;
    }
    return r;
}

s32 SOCLi_CloseCallBack(UnkStruct_Msg_SOCLi_CloseCallBack *msg) {
    UnkStruct_Sock_SOCLi_CloseCallBack *s = msg->sock;
    u32 e;

    if (IsTcp(s)) {
        OS_JoinThread((OSThread *)(s->ctx + 0x20));
        CPS_TcpShutdown();
        CPS_TcpClose();
        CPS_SocRelease();
    }
    CPS_SocUnRegister();
    s->flags &= ~6;
    SOCLi_SendCommandPacket(s->type == 2 ? (void *)s->ctx : s->list0, NULL);
    e = OS_DisableInterrupts();
    SOCLi_SocketUnregister((s32)s);
    SOCLi_SocketRegisterTrash((s32)s);
    OS_RestoreInterrupts(e);
    s->flags |= 0x20;
    return 0;
}

void SOCLi_CleanupSocket(SOCLSocket *s) {
    int en;
    SOCLUdpPacket *pkt;
    SOCLUdpPacket *next;
    if (s == 0) {
        return;
    }
    s->flags = 0;
    if (W68_IsStream(s)) {
        SOCLi_FreeCommandPipe((u8 *)s->sndPipe);
        SOCLi_FreeCommandPipe((u8 *)s->rcvPipe);
    } else if (s->type == 1) {
        pkt = s->rcvPipe->udpHead;
        while (pkt != 0) {
            next = pkt->next;
            SOCLiConfigPtr->free(pkt);
            pkt = next;
        }
        s->rcvPipe->udpUsed = 0;
        s->rcvPipe->udpTail = 0;
        s->rcvPipe->udpHead = 0;
        OS_WakeupThread((OSThreadQueue *)((u8 *)&s->rcvPipe->udpQueue));
        SOCLi_FreeCommandPipe((u8 *)s->rcvPipe);
    } else if (s->type == 2) {
        SOCLi_FreeCommandPipe((u8 *)s->sndPipe);
    }
    en = OS_DisableInterrupts();
    SOCLi_SocketUnregister((s32)s);
    SOCLi_SocketUnregisterTrash((s32)s);
    SOCLiConfigPtr->free(s);
    OS_RestoreInterrupts(en);
}

void SOCLi_FreeCommandPipe(u8 *queue) {
    u32 e;
    UnkStruct_Msg_SOCLi_FreeCommandPipe *msg;

    if (queue == NULL) {
        return;
    }
    OS_JoinThread((OSThread *)(queue + 0x20));
    e = OS_DisableInterrupts();
    OS_DisableScheduler();
    while (OS_ReceiveMessage((OSMessageQueue *)queue, (void **)&msg, 0)) {
        if (msg != NULL) {
            if (msg->queue != NULL) {
                OS_SendMessage(msg->queue, (void *)-11, 0);
            }
            SOCLi_FreeCommandPacket((s32)msg);
        }
    }
    OS_EnableScheduler();
    OS_RescheduleThread();
    OS_RestoreInterrupts(e);
}

void SOCLi_TrashSocket(void) {
    void **head;
    u32 e;

    e = OS_DisableInterrupts();
    head = (void **)&SOCLiSocketListTrash;
    while (*head != NULL) {
        ((void (*)(void))SOCLi_CleanupSocket)();
    }
    OS_RestoreInterrupts(e);
}

#pragma thumb reset

