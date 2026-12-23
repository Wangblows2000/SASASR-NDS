#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_startup.h"
#include "libs/DWC/ac/ac_network.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/NitroSDK/init/crt0.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroWiFi/CPS/network.h"
#include "libs/NitroWiFi/SOC/soc.h"
#include "libs/NitroWiFi/SOC/socl_bind.h"
#include "libs/NitroWiFi/SOC/socl_cleanup.h"
#include "libs/NitroWiFi/SOC/socl_close.h"
#include "libs/NitroWiFi/SOC/socl_command.h"
#include "libs/NitroWiFi/SOC/socl_create.h"
#include "libs/NitroWiFi/SOC/socl_misc.h"
#include "libs/NitroWiFi/WCM/wcm_cpsif.h"

typedef struct UnkCfg_020b6d80 UnkCfg_020b6d80;
typedef struct UnkState_020b6d80 UnkState_020b6d80;
typedef struct W68SoGlob W68SoGlob;
typedef struct W68SoState W68SoState;
typedef struct W68SoTcp W68SoTcp;

struct W68SoGlob {
    SOCLConfig *cfg;
    u32 f4;
};

struct W68SoState {
    u32 f0;
    u32 f4;
    u32 f8;
    u8 padc[8];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
    u32 f1c;
    void *f20;
    u32 f24;
    u32 f28;
    u8 pad2c[0x10];
    u32 f3c;
};

struct W68SoTcp {
    u16 f0;
    u16 f2;
    u16 f4;
};

struct UnkCfg_020b6d80 {
    u8 pad0[0x20];
    void *f20;
};

struct UnkState_020b6d80 {
    u8 pad0[0xc];
    u32 fc;
};

#pragma thumb on

int SOCL_Startup(void *x) {
    int r;
    ((void (*)(void *))OSi_ReferSymbol)((void *)0x02000c10);
    if (SOCLiConfigPtr != 0) {
        return 0;
    }
    SOCLi_InitSocketCount();
    SOCLiConfigPtr = x;
    SOCLi_StartupCPS();
    r = SOCLi_StartupSOCL();
    if (r < 0) {
        SOCLi_CleanupCPS();
        SOCLiConfigPtr = 0;
    }
    return r;
}

int SOCLi_StartupSOCL(void) {
    int r = SOCLi_StartupCommandPacketQueue((s32)(*(UnkCfg_020b6d80 * *)&SOCLiConfigPtr)->f20);
    if (r >= 0) {
        (*(UnkState_020b6d80 *)SOCLiYieldWait).fc = SOCL_CreateSocket(SOCLSocketParamUDPSend);
    }
    return r;
}

void SOCLi_StartupCPS(void) {
    CPSConfig *ifp = &SOCLiCPSConfig;
    SOCLConfig *cfg = (*(W68SoGlob *)&SOCLiConfigPtr).cfg;
    int mtu;
    int win;
    MI_CpuFill8(ifp, 0, 0x30);
    (*(W68SoState *)SOCLiYieldWait).alloc = cfg->alloc;
    (*(W68SoState *)SOCLiYieldWait).free = cfg->free;
    (*(W68SoState *)SOCLiYieldWait).f20 = SOCL_LinkIsOn;
    (*(W68SoState *)SOCLiYieldWait).f24 = 0;
    (*(W68SoState *)SOCLiYieldWait).f28 = 0;
    (*(W68SoState *)SOCLiYieldWait).f3c = (*(W68SoState *)SOCLiYieldWait).f0;
    if (cfg->cpsBufferSize != 0) {
        ifp->bufSize = cfg->cpsBufferSize;
    } else {
        ifp->bufSize = (*(W68SoGlob *)&SOCLiConfigPtr).f4;
    }
    if (cfg->cpsBuffer != 0) {
        ifp->buf = cfg->cpsBuffer;
    } else {
        ifp->buf = (*(W68SoGlob *)&SOCLiConfigPtr).cfg->alloc(ifp->bufSize);
    }
    mtu = cfg->mtu;
    if (mtu == 0) {
        mtu = 0x240;
    }
    if (mtu > 0x5dc) {
        mtu = 0x5dc;
    } else if (mtu < 0x240) {
        mtu = 0x240;
    }
    win = cfg->rwin;
    if (win == 0) {
        win = 0x10c0;
    }
    mtu -= 0x28;
    ifp->mss = mtu;
    (*(W68SoTcp *)SOCLSocketParamTCP).f2 = win;
    (*(W68SoTcp *)SOCLSocketParamTCP).f4 = mtu * 2;
    CPSMyIp = 0;
    if (cfg->useDhcp != 0) {
        (*(W68SoState *)SOCLiYieldWait).f8 = 1;
        ifp->mode = 0;
        ifp->ipCallback = ((void (*)(void))SOCLi_DhcpTimeout);
        ifp->requestedIp = (*(W68SoState *)SOCLiYieldWait).f4;
    } else {
        (*(W68SoState *)SOCLiYieldWait).f8 = 0;
        ifp->mode = 1;
        ifp->ipCallback = ((void (*)(void))SOCLi_SetMyIP);
    }
    CPS_SetThreadPriority(cfg->threadPriority ? cfg->threadPriority : 0xb);
    ((void (*)(void (*)(void)))WCM_SetRecvDCFCallback)(((void (*)(void))CPSi_RecvCallbackFunc));
    CPS_SetScavengerCallback((s32)SOCLi_TrashSocket);
    CPS_SetAddressCheckCallback((s32)SOCLi_CheckAddressConfig);
    CPS_Startup(ifp);
}

s32 SOCLi_SetMyIP(void) {
    s32 t0 = *(u32 *)((u8 *)&SOCLiConfigPtr);
    *(u32 *)((u8 *)&CPSMyIp) = *(u32 *)((u8 *)*(u32 *)((u8 *)&SOCLiConfigPtr) + 0x4);
    *(u32 *)((u8 *)&CPSNetMask) = *(u32 *)((u8 *)t0 + 0x8);
    *(u32 *)((u8 *)&CPSGatewayIp) = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)CPSDnsIp = *(u32 *)((u8 *)t0 + 0x10);
    *(u32 *)((u8 *)CPSDnsIp + 0x4) = *(u32 *)((u8 *)t0 + 0x14);
    s32 t1 = (2 | *(u32 *)((u8 *)SOCLiYieldWait + 0x8));
    *(u32 *)((u8 *)SOCLiYieldWait + 0x8) = t1;
    return t1;
}

s32 SOCLi_DhcpTimeout(void) {
    s32 t0 = (2 | *(u32 *)((u8 *)SOCLiYieldWait + 0x8));
    *(u32 *)((u8 *)SOCLiYieldWait + 0x8) = t0;
    return t0;
}

s32 SOCL_LinkIsOn(void) {
    s32 t0 = (s32)WCM_GetApMacAddress();
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

