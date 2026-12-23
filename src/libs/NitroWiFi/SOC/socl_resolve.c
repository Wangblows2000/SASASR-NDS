#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_resolve.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/SOC/socl_cleanup.h"
#include "libs/NitroWiFi/SOC/socl_create.h"
#include "libs/NitroWiFi/SOC/socl_misc.h"

/* allocator table (pointer at SOCLiConfigPtr): alloc at +0x18, free at +0x1c */

#pragma thumb on

s32 SOCL_Resolve(void *arg) {
    CPSSoc cfg;
    u8 *buf;
    s32 r;

    if (SOCLiConfigPtr == NULL) {
        return 0;
    }
    if (arg == NULL) {
        return 0;
    }
    buf = SOCLiConfigPtr->alloc(0x1708);
    if (buf == NULL) {
        return 0;
    }
    MI_CpuFill8(&cfg, 0, sizeof(cfg));
    cfg.recvBuffer = buf;
    cfg.recvBufferSize = 0xb68;
    cfg.sendBuffer = buf + 0xb68;
    cfg.sendBufferSize = 0xb68 + 0x36;
    CPS_SocRegister((s32)&cfg);
    r = CPS_Resolve(arg);
    CPS_SocUnRegister();
    SOCLiConfigPtr->free(buf);
    return r;
}

s32 SOCL_InetAtoH(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)CPSDnsIp;
    s32 t2 = *(u32 *)((u8 *)CPSDnsIp + 0x4);
    *(u32 *)CPSDnsIp = 0;
    *(u32 *)((u8 *)CPSDnsIp + 0x4) = 0;
    s32 t3 = ((s32 (*)())CPS_Resolve)(p0, 0);
    *(u32 *)CPSDnsIp = t1;
    *(u32 *)((u8 *)CPSDnsIp + 0x4) = t2;
    OS_RestoreInterrupts(t0);
    return t3;
}

s32 SOCL_SetResolver(u32 a, u32 b) {
    if (SOCL_GetHostID() == NULL) {
        return -39;
    }
    CPSDnsIp[0] = a;
    if (a == 0) {
        CPSMode &= ~2;
        CPSDnsIp[1] = 0;
    } else {
        CPSMode |= 2;
        CPSDnsIp[1] = b;
    }
    return 0;
}

void *SOCL_GetHostID(void) {
    if ((*(void * *)&CPSMyIp) == NULL) {
        if ((SOCLiDhcpState & 3) == 1 && OS_GetProcMode() != 0x12) {
            OS_Sleep(10);
        }
    } else if (SOCLiRequestedIP == NULL) {
        SOCLiRequestedIP = (*(void * *)&CPSMyIp);
    }
    return (*(void * *)&CPSMyIp);
}

#pragma thumb reset

