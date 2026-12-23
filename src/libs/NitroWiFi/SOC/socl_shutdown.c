#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_shutdown.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/SOC/socl_command.h"
#include "libs/NitroWiFi/SOC/socl_list.h"
#include "libs/NitroWiFi/SOC/socl_read.h"

#pragma thumb on

static inline BOOL IsOpen(SOCLSocket *s) {
    BOOL r = FALSE;
    if (s != NULL) { r = (s->flags & 1) ? TRUE : FALSE; }
    return r;
}

s32 SOCL_Shutdown(SOCLSocket *s) {
    SOCLSendPipe *ctx;
    void *msg;

    if (SOCL_SocketIsInvalid((s32)s)) {
        return -28;
    }
    if (!IsOpen(s)) {
        return -39;
    }
    if (!(s->flags & 4) || (s->flags & 8)) {
        return -56;
    }
    s->flags |= 8;
    ctx = s->sndPipe;
    if (ctx != NULL && ctx->socket != NULL) {
        s32 ret = 0;
        msg = ((void * (*)(void *, void *, s32))SOCLi_CreateCommandPacket)(SOCLi_ShutdownCallBack, ctx->socket, s->isBlocking);
        if (msg == NULL) {
            return -33;
        }
        ret = ((s32 (*)(void *, void *))SOCLi_ExecCommandPacketInSendPipe)(ctx->socket, msg);
        return ret;
    }
    return 0;
}

s32 SOCLi_ShutdownCallBack(u8 *p0) {
    s32 t0 = *(s8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x4) + 0xaf);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x4);
    s32 v2 = 1;
    if (t0 != 0) {
        s32 v3 = v2;
        if (t0 != 4) {
            v3 = 0;
        }
        v2 = v3;
    }
    if (v2 != 0) {
        ((s32 (*)())CPS_TcpShutdown)(t0, t1, v2);
    }
    return 0;
}

#pragma thumb reset

