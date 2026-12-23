#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/soc.h"
#include "libs/DWC/aoss/aoss.h"
#include "libs/NitroWiFi/SOC/socl_bind.h"
#include "libs/NitroWiFi/SOC/socl_close.h"
#include "libs/NitroWiFi/SOC/socl_create.h"
#include "libs/NitroWiFi/SOC/socl_read.h"
#include "libs/NitroWiFi/SOC/socl_shutdown.h"
#include "libs/NitroWiFi/SOC/socl_write.h"

#pragma thumb on

void SOC_Socket(s32 p0, s32 p1) {
    if ((s32)p1 == 1) {
        SOCL_CreateSocket(SOCLSocketParamTCP);
        return;
    }
    SOCL_CreateSocket(SOCLSocketParamUDP);
}

#pragma thumb reset

#define W40_SWAP16(x) ((u16)(((u8)((x) >> 8)) | (((x) << 8) & 0xff00)))
#define W40_SWAP32(x) ((u32)(((u8)((x) >> 24)) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000)))

#pragma thumb on

s32 SOC_Bind(void *s, const UnkStruct_SockAddr *sa) {
    return SOCL_Bind((s32)s, W40_SWAP16(sa->port));
}

s32 SOC_Connect(void *s, const UnkStruct_SockAddr *sa) {
    return SOCL_Connect(s, W40_SWAP16(sa->port), W40_SWAP32(sa->addr));
}

void SOC_Read(s32 p0, s32 p1, s32 p2, s32 p3) {
    SOCLi_ReadFrom((SOCLSocket *)p0, (void *)p1, p2, 0, 0, p3);
}

s32 SOC_RecvFrom(void *s, void *buf, s32 len, s32 flags, void *sa) {
    u32 addr;
    u16 port;
    s32 r = SOCLi_ReadFrom(s, buf, len, (int)&port, (int)&addr, flags);

    if (r >= 0 && sa) {
        SOCSockAddrIn *p = sa;
        p->port = W40_SWAP16(port);
        p->addr = W40_SWAP32(addr);
    }
    return r;
}

void SOC_Send(s32 p0, s32 p1, s32 p2, s32 p3) {
    SOCL_WriteTo((SOCLSocket *)p0, (const void *)p1, p2, 0, 0, p3);
}

s32 SOC_SendTo(void *s, const void *buf, s32 len, s32 flags, const UnkStruct_SockAddr *sa) {
    u16 port;
    u32 addr;

    if (sa != NULL) {
        port = W40_SWAP16(sa->port);
        addr = W40_SWAP32(sa->addr);
    } else {
        port = 0;
        addr = 0;
    }
    return SOCL_WriteTo(s, buf, len, port, addr, flags);
}

void SOC_Shutdown(void) {
    ((s32 (*)())SOCL_Shutdown)();
}

void SOC_Close(void) {
    ((s32 (*)())SOCL_Close)();
}

#pragma thumb reset

