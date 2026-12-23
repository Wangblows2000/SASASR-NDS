#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_create.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/SOC/socl_cleanup.h"
#include "libs/NitroWiFi/SOC/socl_command.h"
#include "libs/NitroWiFi/SOC/socl_list.h"
#include "libs/NitroWiFi/SOC/socl_misc.h"
#include "libs/NitroWiFi/SOC/socl_read.h"

#pragma thumb on

s32 SOCLi_CreateSocketCallBack(UnkStruct_Msg_SOCLi_CreateSocketCallBack *msg) {
    SOCLSocket *s = msg->sock;
    u8 *ctx;

    CPS_SocRegister((s32)s);
    ctx = (u8 *)s->sndPipe;
    switch (s->type) {
    case 0:
    case 4:
        CPS_SocDup((s32)(ctx + 0x20));
        CPS_SocUse();
        break;
    case 1:
        CPS_SocUse();
        CPS_SocDatagramMode();
        CPS_SetUdpCallback((s32)SOCLi_UdpRecvCallback);
        break;
    case 2:
        CPS_SocDatagramMode();
        break;
    case 3:
        break;
    }
    s->flags = 1;
    return 0;
}

#pragma thumb reset

/* allocator table (pointer at SOCLiConfigPtr): alloc at +0x18, free at +0x1c */

#pragma thumb on

void *SOCLi_StartupSocket(void *cfg) {
    s32 size = SOCLi_GetSizeSocket(cfg);
    u32 e = OS_DisableInterrupts();
    void *s = SOCLiConfigPtr->alloc(size);

    if (s != NULL) {
        MI_CpuFill8(s, 0, size);
        SOCLi_InitSocket(s, cfg);
        SOCLi_SocketRegister((s32)s);
    }
    OS_RestoreInterrupts(e);
    return s;
}

s32 SOCLi_GetSizeSocket(SOCLSocketParam *cfg) {
    s32 size = 0xbc;

    if (cfg->rcvBufSize != 0) {
        size += 0x114;
        size += SOCLi_RoundUp4(cfg->rcvBufSize);
        size += SOCLi_RoundUp4(cfg->rcvBuf2Size);
        size += SOCLi_GetSizeCommandPipe(((u8 *)&cfg->rcvPipe));
    }
    if (cfg->sndBufSize != 0) {
        size += 0x110;
        size += SOCLi_RoundUp4(cfg->sndBufSize);
        size += SOCLi_RoundUp4(cfg->sndBuf2Size);
        size += SOCLi_RoundUp4(cfg->ringSize);
        size += SOCLi_GetSizeCommandPipe(((u8 *)&cfg->sndPipe));
    }
    return size;
}

s32 SOCLi_GetSizeCommandPipe(u8 *p0) {
    s32 t0 = SOCLi_RoundUp4((*(u8 *)((u8 *)p0 + 0x3) << 2));
    s32 t1 = SOCLi_RoundUp4(*(u16 *)p0);
    return (t0 + t1);
}

u8 *SOCLi_InitSocket(W68If *o, const SOCLSocketParam *c) {
    W68BufA *a;
    W68BufB *b;
    u8 *p;
    o->faf = c->type;
    o->fae = c->isBlocking;
    p = o->bufs;
    if (c->rcvBufSize != 0) {
        a = (W68BufA *)p;
        o->fa0 = a;
        a->ffc = c->consumeThreshold;
        p = (u8 *)SOCLi_InitCommandPipe((s32)a->data, (s32)a, ((u8 *)&c->rcvPipe));
        p = (u8 *)SOCLi_InitSocketBuffer((s32)p, o->f48, c->rcvBufSize);
        p = (u8 *)SOCLi_InitSocketBuffer((s32)p, o->f5c, c->rcvBuf2Size);
        a->f10a = c->udpBufMax;
        a->f110 = 0;
        a->f10c = 0;
    }
    if (c->sndBufSize != 0) {
        b = (W68BufB *)p;
        o->fa4 = b;
        b->f10c = o;
        p = (u8 *)SOCLi_InitCommandPipe((s32)b->data, (s32)b, ((u8 *)&c->sndPipe));
        p = (u8 *)SOCLi_InitSocketBuffer((s32)p, o->f54, c->sndBufSize);
        p = (u8 *)SOCLi_InitSocketBuffer((s32)p, o->f64, c->sndBuf2Size);
        p = (u8 *)SOCLi_InitSocketBuffer((s32)p, b->ff8, c->ringSize);
        b->f104 = b->f108 = 0;
    } else {
        o->fa4 = (*(W68If * *)&SOCLiUDPSendSocket)->fa4;
    }
    return p;
}

s32 SOCLi_InitSocketBuffer(s32 p0, u8 *p1, s32 p2) {
    s32 v0 = (s32)p0;
    if ((s32)p2 == 0) {
        v0 = 0;
    }
    *(u32 *)((u8 *)p1 + 0x4) = v0;
    *(u32 *)p1 = p2;
    s32 t1 = SOCLi_RoundUp4(p2);
    return ((s32)p0 + t1);
}

s32 SOCLi_InitCommandPipe(s32 p0, s32 p1, u8 *p2) {
    s32 t0 = SOCLi_GetSizeCommandPipe(p2);
    OS_InitMessageQueue((u8 *)p1, p0, *(u8 *)((u8 *)p2 + 0x3));
    OS_InitMutex((OSMutex *)((u8 *)p1 + 0xe0));
    OS_CreateThread((OSThread *)((u8 *)p1 + 0x20), (u32)SOCLi_CommandPacketHandler, p1, ((s32)p0 + t0), *(u16 *)p2, *(u8 *)((u8 *)p2 + 0x2));
    OS_WakeupThreadDirect(((u8 *)p1 + 0x20));
    return ((s32)p0 + t0);
}

#pragma thumb reset

