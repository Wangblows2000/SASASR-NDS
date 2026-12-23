#include <nitro/types.h>
#include "libs/DWC/ac/ac_network.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/auth/dwc_netcheck.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/SOC/soc.h"
#include "libs/NitroWiFi/SOC/socl_cleanup.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct UnkBits_02070e50 UnkBits_02070e50;

struct UnkBits_02070e50 {
    u8 lo : 4;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
};

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

u32 DWCi_AC_ProcessNetwork(void) {
    u32 st = DWCi_AC_GetState();
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    if (WCM_GetPhase() == 9) {
        switch (st) {
        case 10:
            st = DWCi_AC_StartSoc((s32)o);
            break;
        case 12:
            st = DWCi_AC_WaitForIpAddress(o);
            break;
        case 13:
            st = DWCi_AC_StartNetcheck();
            break;
        case 14:
            st = DWCi_AC_WaitForNetcheck((s32)o);
            break;
        case 15:
            st = DWCi_AC_SaveConnectedAp((s32)o);
            break;
        case 11:
            st = DWCi_AC_StopSoc();
            break;
        }
    } else {
        switch (st) {
        case 15:
            st = DWCi_AC_SaveConnectedAp((s32)o);
            break;
        case 11:
            st = DWCi_AC_StopSoc();
            break;
        case 14:
            DWC_Netcheck_Abort();
            DWC_Netcheck_Destroy();
        default:
            (o + o[0xd13] * 4)[0x444] = 2;
            st = 0xb;
            break;
        }
    }
    return st;
}

s32 DWCi_AC_StartSoc(s32 p0) {
    s32 t0 = DWCi_AC_GetMemory(1);
    s32 t1 = DWCi_AC_GetMemory(4);
    DWCi_AC_MakeSocConfig((const u32 *)t0, (u8 *)p0, (u32 *)t1);
    *(u32 *)SOCLiYieldWait = 4;
    s32 t2 = ((s32 (*)())SOC_Startup)(t1);
    if (t2 != 0) {
        DWCi_AC_SetError(2);
        return 0x11;
    }
    return 0xc;
}

u32 DWCi_AC_WaitForIpAddress(u8 *o) {
    if (SOC_GetHostID() != 0) {
        DWCi_AC_SetDnsServers(o);
        if (((UnkBits_02070e50 *)(o + 0xd0c))->b4 == 1) {
            return 0xf;
        }
        return 0xd;
    }
    if (_ll_udiv((OS_GetTick() - *(u64 *)(o + 0xcb0)) << 6, 0x1ff6210) >= 10) {
        (o + o[0xd13] * 4)[0x444] = 1;
        return 0xb;
    }
    return 0xc;
}

s32 DWCi_AC_StartNetcheck(void) {
    DWCi_AC_GetMemory(8);
    s32 t0 = ((s32 (*)())DWC_Netcheck_Create)();
    if (t0 != 0) {
        DWCi_AC_SetError(3);
        return 0x11;
    }
    return 0xe;
}

s32 DWCi_AC_WaitForNetcheck(s32 p0) {
    s32 t0 = DWCi_AC_GetMemory(1);
    s32 t1 = DWC_Netcheck_GetError();
    if (t1 != 0) {
        s32 t2 = DWCi_AC_ToPublicApType(*(u8 *)((u8 *)p0 + 0xd0d));
        s32 t3 = *(u8 *)((u8 *)t0 + 0x15);
        if (t3 == t2) {
            s32 t4 = ((s32 (*)())DWC_Netcheck_GetReturnCode)(t2, t3);
            *(u32 *)((u8 *)t0 + 0x10) = t4;
        }
        DWC_Netcheck_Destroy();
        if (t1 != 0xb) {
            *(u8 *)((u8 *)((s32)p0 + (*(u8 *)((u8 *)p0 + 0xd13) << 2)) + 0x444) = 1;
            s32 t5 = *(u8 *)((u8 *)t0 + 0xb);
            if (*(u32 *)((u8 *)&CPSNoIpReason) == 4) {
                *(u8 *)((u8 *)t0 + 0xb) = (0x10 | (t5 & ~0xf0));
            } else {
                *(u8 *)((u8 *)t0 + 0xb) = (t5 & ~0xf0);
            }
            return 0xb;
        }
        return 0xf;
    }
    return 0xe;
}

s32 DWCi_AC_SaveConnectedAp(s32 p0) {
    DWCi_AC_SaveConnectedApType(*(u8 *)((u8 *)p0 + 0xd0d));
    DWCi_AC_SaveWepMode(*(u8 *)((u8 *)p0 + 0xd0d));
    return 0x10;
}

u32 DWCi_AC_StopSoc(void) {
    s32 r;
    if (SOCL_CalmDown() != 0) {
        return 0xb;
    }
    r = ((s32 (*)(void))SOC_Cleanup)();
    if (r == 0 || r == -0x27) {
        return 9;
    }
    return 0xb;
}

void DWCi_AC_MakeSocConfig(const u32 *id, u8 *o, u32 *cfg) {
    MI_CpuCopy8(kDefaultSocConfig_ac_network, cfg, 0x58);
    cfg[1] = id[0];
    cfg[2] = id[1];
    if (o[0xd0d] < 6) {
        u32 off = DWCi_AC_ToPublicApType(o[0xd0d]) << 8;
        if (o[off + 0xc0] != 0) {
            cfg[3] = 0;
            cfg[4] = DWCi_AC_ReadIpAddr(o + off + 0xc0);
            cfg[5] = DWCi_AC_PrefixToNetmask(o[off + 0xd0]);
            cfg[6] = DWCi_AC_ReadIpAddr(o + off + 0xc4);
            cfg[7] = DWCi_AC_ReadIpAddr(o + off + 0xc8);
            cfg[8] = DWCi_AC_ReadIpAddr(o + off + 0xcc);
        } else {
            cfg[3] = 1;
            cfg[4] = 0;
            cfg[5] = 0;
            cfg[6] = 0;
            cfg[7] = 0;
            cfg[8] = 0;
        }
        cfg[11] = 0x240;
        cfg[12] = 0;
    }
}

u32 DWCi_AC_ReadIpAddr(const u8 *p) {
    u32 v = 0;
    v |= p[0] << 24;
    v |= p[1] << 16;
    v |= p[2] << 8;
    v |= p[3];
    return (u8)(v >> 24) | ((v >> 8) & 0x0000ff00) | ((v << 8) & 0x00ff0000) | ((v << 24) & 0xff000000);
}

u32 DWCi_AC_PrefixToNetmask(u8 n) {
    s32 i;
    s32 cnt;
    u32 v;
    cnt = 0x20 - n;
    v = 0xffffffff;
    for (i = 0; i < cnt; i++) {
        v <<= 1;
    }
    return (u8)(v >> 24) | ((v >> 8) & 0x0000ff00) | ((v << 8) & 0x00ff0000) | ((v << 24) & 0xff000000);
}

void DWCi_AC_SetDnsServers(u8 *o) {
    if (o[0xd0d] < 6) {
        u32 off = DWCi_AC_ToPublicApType(o[0xd0d]) << 8;
        u32 sum = o[off + 0xc8] + o[off + 0xc9] + o[off + 0xca] + o[off + 0xcb];
        if (o[off + 0xc0] == 0 && sum != 0) {
            u32 addr = DWCi_AC_ReadIpAddr(o + off + 0xc8);
            u32 mask = DWCi_AC_ReadIpAddr(o + off + 0xcc);
            SOC_SetResolver(&addr, &mask);
        }
    }
}

#pragma thumb reset

