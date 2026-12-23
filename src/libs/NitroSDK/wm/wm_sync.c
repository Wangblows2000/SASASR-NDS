#include <nitro/types.h>
#include "libs/NitroSDK/wm/wm_sync.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/rtc/external.h"
#include "libs/NitroSDK/wm/wm_ds.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_system.h"

typedef struct UnkDate_020dea4c UnkDate_020dea4c;

struct UnkDate_020dea4c {
    u32 year;   /* 0x0 */
    u32 month;  /* 0x4 */
    u32 day;    /* 0x8 */
};

#pragma thumb on

s32 WM_SetIndCallback(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = WMi_CheckInitialized();
    if (t1 != 0) {
        OS_RestoreInterrupts(t0);
        return t1;
    }
    s32 t2 = ((s32 (*)())WMi_GetSystemWork)(t1);
    *(u32 *)(t2 + 0xc8) = p0;
    OS_RestoreInterrupts(t0);
    return 0;
}

s32 WM_SetPortCallback(u16 port, UnkCb_020de654 cb, u32 arg) {
    WMPortRecvCallback ind;
    u32 e;
    s32 r;
    WMArm9Buf *w;
    if (cb != NULL) {
        MI_CpuFill8(&ind, 0, sizeof(ind));
        ind.apiid = 0x82;
        ind.errcode = 0;
        ind.state = 0x19;
        ind.port = port;
        ind.recvBuf = 0;
        ind.data = 0;
        ind.length = 0;
        ind.seqNo = 0xffff;
        ind.arg = (void *)arg;
        ind.aid = 0;
        OS_GetMacAddress((s32)ind.macAddress);
    }
    e = OS_DisableInterrupts();
    r = WMi_CheckInitialized();
    if (r != 0) {
        OS_RestoreInterrupts(e);
        return r;
    }
    w = (WMArm9Buf *)WMi_GetSystemWork();
    w->portCallback[port] = cb;
    ((u32 *)&w->portCallbackArg)[port] = arg;
    if (cb != NULL) {
        ind.connectedAidBitmap = WM_GetConnectedAIDs();
        ind.myAid = WM_GetAID();
        cb(&ind);
    }
    OS_RestoreInterrupts(e);
    return 0;
}

s32 WM_ReadStatus(s32 p0) {
    s32 t0 = WMi_GetSystemWork();
    s32 t1 = WMi_CheckInitialized();
    s32 v2 = t1;
    if (t1 == 0) {
        if ((s32)p0 == 0) {
            return 6;
        }
        DC_InvalidateRange((void *)*(u32 *)((u8 *)t0 + 0x4), 0x7d0);
        MIi_CpuCopyFast((const void *)*(u32 *)((u8 *)t0 + 0x4), (void *)p0, 0x7d0);
        v2 = 0;
    }
    return v2;
}

s32 WM_GetMPSendBufferSize(void) {
    s32 t0 = WMi_GetSystemWork();
    s32 t1 = WMi_CheckStateEx(2, 7, 8);
    if (t1 != 0) {
        return 0;
    }
    DC_InvalidateRange((void *)(*(u32 *)((u8 *)t0 + 0x4) + 0xc), 4);
    s32 t2 = *(u32 *)((u8 *)t0 + 0x4);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)t0 + 0x4) + 0xc) == 1) {
        return 0;
    }
    DC_InvalidateRange((void *)(t2 + 0x3c), 4);
    return ((*(u16 *)((u8 *)*(u32 *)((u8 *)t0 + 0x4) + 0x3c) + 0x1f) & ~0x1f);
}

u32 WM_GetMPReceiveBufferSize(void) {
    u32 n;
    BOOL single;
    WMArm9Buf *w = (WMArm9Buf *)WMi_GetSystemWork();
    if (WMi_CheckStateEx(2, 7, 8) != 0) {
        return 0;
    }
    DC_InvalidateRange(&w->status->isMpStarted, 4);
    if (w->status->isMpStarted == 1) {
        return 0;
    }
    DC_InvalidateRange(&w->status->aid, 2);
    single = TRUE;
    if (w->status->aid != 0) {
        single = FALSE;
    }
    DC_InvalidateRange(&w->status->mpMaxRecvSize, 2);
    n = w->status->mpMaxRecvSize;
    if (single == TRUE) {
        DC_InvalidateRange(&w->status->parentParam.maxEntry, 2);
        return (((n + 12) * w->status->parentParam.maxEntry + 0x29) & ~0x1f) << 1;
    }
    return ((n + 0x51) & ~0x1f) << 1;
}

UnkEnt_020de7e8 *WM_ReadMPData(UnkPkt_020de7e8 *p, u32 aid) {
    UnkEnt_020de7e8 *ent[15];
    WMArm9Buf *w = (WMArm9Buf *)WMi_GetSystemWork();
    int i;
    if (WMi_CheckInitialized() != 0) {
        return NULL;
    }
    if (aid < 1 || aid > 15) {
        return NULL;
    }
    DC_InvalidateRange(&w->status->childBitmap, 2);
    if (!(w->status->childBitmap & (1 << aid))) {
        return NULL;
    }
    if (p->count == 0 || p->count > 15) {
        return NULL;
    }
    ent[0] = (UnkEnt_020de7e8 *)p->data;
    i = 0;
    do {
        if (aid == ent[i]->aid) {
            return ent[i];
        }
        i++;
        ent[i] = (UnkEnt_020de7e8 *)((u32)ent[i - 1] + p->stride);
    } while (i < *(volatile u16 *)&p->count);
    return NULL;
}

s32 WM_GetAllowedChannel(void) {
    s32 t0 = WMi_CheckInitialized();
    if (t0 != 0) {
        return 0x8000;
    }
    return *(u16 *)0x2fffcfa;
}

u16 WM_GetLinkLevel(void) {
    WMArm9Buf *w = (WMArm9Buf *)WMi_GetSystemWork();
    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    DC_InvalidateRange(&w->status->state, 2);
    switch (w->status->state) {
    case 9:
        DC_InvalidateRange(&w->status->childBitmap, 2);
        if (w->status->childBitmap == 0) {
            return 0;
        }
    case 10:
    case 11:
        DC_InvalidateRange(&w->status->linkLevel, 2);
        return w->status->linkLevel;
    default:
        return 0;
    }
}

u16 WM_GetDispersionBeaconPeriod(void) {
    u8 mac[6];
    u16 sum;
    int i;
    OS_GetMacAddress((s32)mac);
    for (i = 0, sum = 0; i < 6; i++) {
        sum = (u16)(sum + mac[i]);
    }
    sum = (u16)(sum + (u16)*(u32 *)0x02fffc3c);
    return (u16)((u16)(sum * 7) % 20 + 200);
}

u16 WM_GetDispersionScanPeriod(void) {
    u8 mac[6];
    u16 sum;
    int i;
    OS_GetMacAddress((s32)mac);
    for (i = 0, sum = 0; i < 6; i++) {
        sum = (u16)(sum + mac[i]);
    }
    sum = (u16)(sum + (u16)*(u32 *)0x02fffc3c);
    return (u16)((u16)(sum * 13) % 10 + 30);
}

UnkElems_020de980 WM_GetOtherElements(UnkSrc_020de980 *s) {
    UnkElems_020de980 r;
    u8 *p;
    s32 i;
    u16 limit;
    u16 total;
    u8 n;

    if (s->flag != 0) {
        r.count = 0;
        return r;
    }
    r.count = s->count;
    n = *(volatile u8 *)&r.count;
    if (n == 0) {
        return r;
    }
    if (n > 16) {
        r.count = 16;
    }
    p = s->data;
    limit = s->len * 2 - 0x40;
    total = 0;
    for (i = 0; i < r.count; i++) {
        u16 sz;
        r.ent[i].id = p[0];
        r.ent[i].len = p[1];
        r.ent[i].data = p + 2;
        sz = r.ent[i].len + 2;
        total += sz;
        if (total > limit) {
            r.count = 0;
            return r;
        }
        p += sz;
    }
    return r;
}

u16 WM_GetNextTgid(void) {
    UnkDate_020dea4c d;
    if (sTgid_wm_sync == 0x10000) {
        RTC_Init();
        if (RTC_GetTime((s32)&d) == 0) {
            sTgid_wm_sync = (u16)(d.day + (d.month << 8));
        }
    }
    sTgid_wm_sync = (u16)(sTgid_wm_sync + 1);
    return (u16)sTgid_wm_sync;
}

#pragma thumb reset

