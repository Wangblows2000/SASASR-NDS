#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_poll.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/SOC/socl_bind.h"
#include "libs/NitroWiFi/SOC/socl_close.h"
#include "libs/NitroWiFi/SOC/socl_list.h"
#include "libs/NitroWiFi/SOC/socl_read.h"
#include "libs/NitroWiFi/SOC/socl_write.h"

#pragma thumb on

static inline BOOL IsTcp(SOCLSocket *s) {
    s8 t = s->type;
    BOOL r = TRUE;
    if (t != 0 && t != 4) {
        r = FALSE;
    }
    return r;
}

s32 SOCL_GetStatus(SOCLSocket *s) {
    s32 r = 0;
    u32 e;

    if (SOCL_SocketIsInvalid((s32)s)) {
        r |= 0x80;
    } else {
        if (s->flags & 0x40) {
            r |= 0x20;
        }
        if (s->type == 1 || (s->flags & 4)) {
            e = OS_DisableInterrupts();
            if (SOCLi_GetReadBufferOccpiedSize(s) > 0) {
                r |= 1;
            }
            if (SOCLi_GetWriteBufferFreeSize(s) > 0) {
                r |= 8;
            }
            OS_RestoreInterrupts(e);
        }
        if (IsTcp(s)) {
            if ((s->flags & 4) && s->soc.state != 4 && !(r & 1)) {
                s->flags &= ~6;
            }
            if (!(s->flags & 2) && !(s->flags & 4)) {
                r |= 0x40;
            }
        }
    }
    return r;
}

s32 SOCLi_GetReadBufferOccpiedSize(SOCLSocket *s) {
    SOCLRecvPipe *ctx = s->rcvPipe;
    s32 n = 0;

    if (ctx != NULL) {
        s8 t = s->type;
        if (t == 1) {
            if (ctx->udpHead != NULL) {
                n = ctx->udpHead->length;
            }
        } else if (t == 0 || t == 4) {
            n = s->soc.recvLength - *(s32 *)((u8 *)ctx + 0xf8);
        }
    }
    return n;
}

#pragma thumb reset

