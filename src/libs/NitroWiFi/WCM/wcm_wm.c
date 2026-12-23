#include <nitro/types.h>
#include "libs/NitroWiFi/WCM/wcm_wm.h"
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroSDK/math/clz.h"
#include "libs/NitroSDK/math/pop.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/wm/wm_dcf.h"
#include "libs/NitroSDK/wm/wm_etc.h"
#include "libs/NitroSDK/wm/wm_standard.h"
#include "libs/NitroSDK/wm/wm_sync.h"
#include "libs/NitroSDK/wm/wm_system.h"
#include "libs/NitroWiFi/WCM/wcm_aplist.h"
#include "libs/NitroWiFi/WCM/wcm_cpsif.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"
#include "libs/NitroWiFi/WCM/wcm_util.h"

typedef struct UnkCtxExt_020b6008 UnkCtxExt_020b6008;
typedef struct UnkCtxExt_020b6808 UnkCtxExt_020b6808;
typedef struct UnkWork_020b6154 UnkWork_020b6154;
typedef struct UnkWork_020b6d00 UnkWork_020b6d00;
typedef struct W68Ctx W68Ctx;
typedef struct W68Tick W68Tick;

struct UnkWork_020b6d00 {
    u8 pad0[0xc];
    u8 fc[0x24 - 0xc];
    u16 f24;
    u8 pad26[0x2c - 0x26];
    void (*f2c)(int res);
};

/* same object as W39Ctx (wcmw.ctx), with the 0x1240.. area named */
struct W68Ctx {
    u8 pad0[0x600];
    u8 f600[0x1240 - 0x600];
    u8 key[0x50];
    u8 keytype;   /* 0x1290 */
    u8 keylen;    /* 0x1291 */
    u8 pad1292[2];
    u8 alarm[0x12c0 - 0x1294];
    u32 f12c0;
    u32 f12c4;
    u32 f12c8;
    u32 f12cc;
    void (*cb)(void *arg);
    u32 f12d4;
    u16 f12d8;
    u16 f12da;
    u8 f12dc;
    u8 f12dd;
    u8 state;
    u8 f12df;
    u8 f12e0[0xc0];
    u8 f13a0[0x22a0 - 0x13a0];
    void *f22a0;
    u16 f22a4;
    u16 f22a6;
    u16 f22a8;
    u8 bssid[6];  /* 0x22aa */
    u16 f22b0;
    u16 ssidlen;  /* 0x22b2 */
    u8 ssid[0x20]; /* 0x22b4 */
    u8 pad22d4[0x22e4 - 0x22d4];
    u32 f22e4;
    u16 f22e8;
    u16 f22ea;
};

struct UnkCtxExt_020b6008 {
    u8 pad0[0x130e];
    u16 f130e;
    u16 f1310;
};

struct UnkWork_020b6154 {
    u8 pad0[4];
    u8 f4[0x24 - 4];
    u16 f24;
    u8 pad26[0x2c - 0x26];
    s32 f2c;
};

struct W68Tick { u32 a, b; };

struct UnkCtxExt_020b6808 {
    u8 pad0[0x22e8];
    u16 f22e8;
};

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* same object as W39Ctx (wcmw.ctx), with the 0x1240.. area named */

#pragma thumb on

int WcmWmStartup(void) {
    W68Tick t;
    WCMWork *c = (WCMWork *)WCMi_GetSystemWork();
    switch (((int (*)(void *, u16))WM_Init)(c->wmWork, c->dmaNo)) {
    case 3:
        WcmSetPhase(0xb);
        return 7;
    case 4:
        return 5;
    case 1:
    case 2:
    case 5:
    case 6:
    default:
        WcmSetPhase(0xb);
        return 7;
    case 0:
        break;
    }
    if (WM_SetIndCallback((s32)WcmWmcbIndication)) {
        WcmSetPhase(0xb);
        return 7;
    }
    OS_GetMacAddress((s32)&t);
    WCMi_SetCpsifMacAddress((s32)&t);
    switch (((int (*)(void (*)(void)))WM_Enable)(((void (*)(void))WcmWmcbCommon))) {
    case 2:
        WcmSetPhase(2);
        c->pendingEvent = 1;
        break;
    case 8:
        WcmSetPhase(0xc);
        return 1;
    case 3:
    default:
        WcmSetPhase(0xb);
        return 7;
    }
    return 3;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WcmWmCleanup(void) {
    W39Ctx *ctx = (W39Ctx *)WCMi_GetSystemWork();
    switch (WM_PowerOff((s32)WcmWmcbCommon)) {
    case 2:
        WcmSetPhase(4);
        ctx->f12da = 2;
        break;
    case 8:
        return 4;
    case 3:
    default:
        WcmSetPhase(11);
        return 7;
    }
    return 3;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WcmWmBeginSearch(void *a, void *b, void *c) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    switch (ctx->phase) {
    case 5:
        WcmEditScanExParam(a, b, c);
        return 2;
    case 6:
        WcmEditScanExParam(a, b, c);
        return 0;
    default:
        return 1;
    case 3:
        break;
    }
    WcmEditScanExParam(a, b, c);
    DC_InvalidateRange(((WCMWork *)ctx)->scanParam.scanBuf, ((WCMWork *)ctx)->scanParam.scanBufSize);
    ((WCMWork *)ctx)->scanCount++;
    switch (WM_StartScanEx(WcmWmcbScanEx, (const WMScanExParam *)&((WCMWork *)ctx)->scanParam.scanBuf)) {
    case 2:
        WcmSetPhase(5);
        ctx->pendingEvent = 3;
        return 3;
    case 8:
        return 4;
    case 3:
    default:
        WcmSetPhase(11);
        return 7;
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WcmWmConnect(void) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    if (ctx->phase == 3) {
        ((UnkCtxExt_020b6008 *)ctx)->f1310 = ((UnkCtxExt_020b6008 *)ctx)->f130e | 3;
    }
    switch (WM_SetLifeTime(WcmWmcbCommon, 0xffff, 0x50, 0xffff, 0xffff)) {
    case 2:
        WcmSetPhase(8);
        ctx->pendingEvent = 5;
        break;
    case 8:
        return 4;
    case 3:
    default:
        WcmSetPhase(11);
        return 7;
    }
    return 3;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WcmWmDisconnect(void) {
    W39Ctx *ctx = (W39Ctx *)WCMi_GetSystemWork();
    switch (WM_EndDCF((s32)WcmWmcbEndDCF)) {
    case 2:
        WcmSetPhase(10);
        ctx->f12da = 6;
        break;
    case 8:
        return 4;
    case 3:
    default:
        WcmSetPhase(11);
        return 7;
    }
    return 3;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WcmWmTerminate(void) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    u16 *p = (u16 *)WMi_GetStatusAddress();
    int r;
    DC_InvalidateRange(p, 2);
    switch (*p) {
    case 0:
        r = WM_Finish();
        if (r == 0) {
            WcmSetPhase(1);
            ctx->pendingEvent = 0;
            return 0;
        }
        break;
    case 1:
        r = WM_Disable((s32)WcmWmcbCommon);
        break;
    case 2:
        r = WM_PowerOff((s32)WcmWmcbCommon);
        break;
    default:
        ctx->isResetting = 1;
        r = WM_Reset((s32)WcmWcmbReset);
        break;
    }
    switch (r) {
    case 2:
        WcmSetPhase(13);
        ctx->pendingEvent = 9;
        break;
    case 8:
        return 4;
    case 3:
    default:
        WcmSetPhase(11);
        return 7;
    }
    return 3;
}

int WcmWmSendDCFData(void *a, void *b, int c, int d) {
    UnkWork_020b6154 *w = (UnkWork_020b6154 *)WCMi_GetCpsifWork();
    void (*cb)(void *);
    if (d == 0) {
        cb = ((void (*)(void *))WcmCpsifWmCallback);
    } else {
        cb = ((void (*)(void *))WcmCpsifWmAsyncCallback);
        w->f2c = d;
    }
    switch (WM_SetDCFData(cb, a, b, c)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    default:
        return -5;
    case 2:
        break;
    }
    if (d == 0) {
        OS_SleepThread((s32)w->f4);
        switch (w->f24) {
        case 0:
            break;
        case 1:
        default:
            return -5;
        }
    }
    return c;
}

u16 WcmWmGetAllowedChannel(void) {
    u16 ch = ((u16 (*)(void))WM_GetAllowedChannel)();
    u16 lo = 1;
    u16 hi = 0x8000;
    if (ch == 0) {
        return 0;
    }
    while (!(hi & ch)) {
        hi = (hi >> 1) | 0x8000;
    }
    while (!(lo & ch)) {
        lo = (lo << 1) | 1;
    }
    return ~((u16)(hi << 1) | ((u32)lo >> 1));
}

void WcmWmReset(void) {
    s32 t0 = WCMi_GetSystemWork();
    if (*(u8 *)((u8 *)t0 + 0x12dd) == 0) {
        *(u8 *)((u8 *)t0 + 0x12dd) = 1;
        s32 t1 = ((s32 (*)())WM_Reset)((u32)WcmWcmbReset, 0x12dd, 1);
        if (t1 != 2) {
            WcmSetPhase(0xb);
            WcmNotify(7, 0, 0, 0x24f);
        }
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

void WcmWmcbIndication(u16 *m) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    if (m[1] == 8 && m[2] == 0x16 && m[3] == 0x25) {
        switch (ctx->phase) {
        case 8:
            WcmSetPhase(12);
            break;
        case 9:
        case 12:
            WcmWmReset();
            break;
        case 10:
            WcmSetPhase(12);
            break;
        case 11:
            break;
        }
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* pool at ctx->f12c4 (size ctx->f12c8): header + 0xd0-byte entries, doubly linked */

#pragma thumb on

#define ERRP(c) (*(s16 *)&(c)->f12da == 5 ? (void *)(c)->f12e0 : NULL)

void WcmWmcbCommon(UnkEv_020b62a8 *e) {
    W68Ctx *c;
    int r = 0x14;
    u32 v;

    c = (W68Ctx *)WCMi_GetSystemWork();
    switch (e->kind) {
    case 0:
        switch (e->code) {
        case 3:
            r = WM_PowerOn((s32)((void (*)(void *))WcmWmcbCommon));
            break;
        case 4:
            switch (WM_Finish()) {
            case 0:
                WcmSetPhase(1);
                WcmNotify(0, (s32)NULL, 0, 0x2a4);
                return;
            case 4:
            default:
                WcmSetPhase(0xb);
                WcmNotify(7, (s32)NULL, 0, 0x2ad);
                return;
            }
        case 5:
            WcmSetPhase(3);
            WcmNotify(0, (s32)NULL, 0, 0x2b4);
            return;
        case 6:
            r = WM_Disable((s32)((void (*)(void *))WcmWmcbCommon));
            break;
        case 0x1d:
            r = WM_SetBeaconIndication((s32)((void (*)(void *))WcmWmcbCommon), 0);
            break;
        case 0x19:
            r = WM_SetWEPKeyEx((s32)((void (*)(void *))WcmWmcbCommon), c->keytype, c->keylen, (s32)c->key);
            break;
        case 0x27:
            v = c->f12d4;
            r = WM_StartConnectEx(WcmWmcbConnect, (u16 *)c->f12e0, 0, (v & 0x30000) == 0x30000 ? 0 : 1, (v & 0xc0000) == 0xc0000 ? 1 : 0);
            break;
        }
        switch (r) {
        case 2:
            break;
        case 8:
            WcmSetPhase(0xc);
            WcmNotify(1, (s32)ERRP(c), 0, 0x2f0);
            return;
        case 3:
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, (s32)ERRP(c), 0, 0x2f9);
            return;
        }
        break;
    case 1:
        WcmSetPhase(0xc);
        WcmNotify(1, (s32)ERRP(c), 0, 0x31f);
        return;
    case 2:
    case 3:
    case 4:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, (s32)ERRP(c), 0, 0x329);
        break;
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* same object as W39Ctx (wcmw.ctx), with the 0x1240.. area named */

#pragma thumb on

void WcmWmcbScanEx(UnkEv_020b6488 *e) {
    WCMWork *c;
    int r = 0x14;
    int i;
    u32 n;
    u32 t;

    c = (WCMWork *)WCMi_GetSystemWork();
    switch (e->kind) {
    case 0:
        if (c->phase == 5) {
            WcmSetPhase(6);
            WcmNotify(0, (s32)NULL, 0, 0x346);
        }
        switch (c->phase) {
        case 6:
            c->pendingEvent = 7;
            if (e->code == 5) {
                DC_InvalidateRange(c->scanParam.scanBuf, c->scanParam.scanBufSize);
                for (i = 0; i < e->count; i++) {
                    WCMi_EntryApList((UnkObj_020b57f4 *)e->f10[i], e->f50[i]);
                    WcmNotifyEx(7, 0, e->f10[i], (u32)e, 0x35c);
                }
            }
            if ((c->option & 0xc00000) == 0xc00000) {
                n = MATH_CountPopulation(c->option & 0x3ffe);
                if (n != 0) {
                    t = c->scanCount;
                    if (t % n == 0) {
                        WcmNotifyEx(8, 0, t, 0, 0x36a);
                    }
                }
            }
            c->scanParam.channelList = (1 << WcmGetNextScanChannel((u16)(0x20 - MATH_CountLeadingZerosFunc(e->fa)))) >> 1;
            DC_StoreRange(c->scanParam.scanBuf, c->scanParam.scanBufSize);
            c->scanCount++;
            r = WM_StartScanEx((void (*)(void *))WcmWmcbScanEx, (const WMScanExParam *)&c->scanParam.scanBuf);
            break;
        case 7:
            r = WM_EndScan((s32)WcmWmcbEndScan);
            break;
        case 0xd:
            WcmWmReset();
            return;
        }
        switch (r) {
        case 2:
            break;
        case 8:
            WcmSetPhase(0xc);
            WcmNotify(1, (s32)NULL, 0, 0x395);
            return;
        case 3:
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, (s32)NULL, 0, 0x39e);
            return;
        }
        break;
    case 1:
        WcmWmReset();
        return;
    case 2:
    case 3:
    case 4:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, (s32)NULL, 0, 0x3af);
        break;
    }
}

void WcmWmcbEndScan(u16 *m) {
    switch (m[1]) {
    case 0:
        WcmSetPhase(3);
        WcmNotify(0, 0, 0, 0x3c5);
        break;
    case 1:
        WcmWmReset();
        break;
    case 2:
    case 3:
    case 4:
    default:
        WcmSetPhase(11);
        WcmNotify(7, 0, 0, 0x3d5);
        break;
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* same object as W39Ctx (wcmw.ctx), with the 0x1240.. area named */

#pragma thumb on

void WcmWmcbConnect(WMStartConnectCallback *e) {
    WCMWork *c = (WCMWork *)WCMi_GetSystemWork();
    switch (e->errcode) {
    case 0:
        switch (e->state) {
        case 8:
        case 9:
            switch (c->phase) {
            case 10:
                c->aid = 0;
            case 8:
                WcmSetPhase(0xc);
                break;
            case 9:
                c->aid = 0;
                c->pendingEvent = 6;
            case 12:
                WcmWmReset();
                break;
            case 11:
                break;
            }
            break;
        case 7:
            if (c->phase == 12) {
                WcmSetPhase(8);
                WcmWmReset();
                break;
            }
            if (e->aid >= 1 && e->aid <= 0x7d7) {
                c->aid = e->aid;
                switch (WM_StartDCF(WcmWmcbStartDCF, c->recvBuf, 0x620)) {
                case 2:
                    break;
                case 8:
                    WcmSetPhase(0xc);
                    WcmNotify(1, (s32)((u8 *)&c->bssDesc), 0, 0x430);
                    break;
                case 3:
                default:
                    WcmSetPhase(0xb);
                    WcmNotify(7, (s32)((u8 *)&c->bssDesc), 0, 0x439);
                    break;
                }
            } else {
                WcmWmReset();
            }
            break;
        case 6:
        case 0x1a:
            break;
        case 0:
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, (s32)((u8 *)&c->bssDesc), e->state, 0x447);
            break;
        }
        break;
    case 1:
        c->statusCode = e->statusCode;
    case 6:
    case 11:
    case 12:
        WcmSetPhase(8);
        WcmWmReset();
        break;
    case 2:
    case 3:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, (s32)((u8 *)&c->bssDesc), 0, 0x45e);
        break;
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

void WcmWmcbDisconnect(u16 *m) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    switch (m[1]) {
    case 0:
        if (ctx->phase == 12) {
            WcmSetPhase(10);
            WcmWmReset();
            return;
        }
        ((UnkCtxExt_020b6808 *)ctx)->f22e8 = 0;
        WcmSetPhase(3);
        WcmNotify(0, (s32)((u8 *)&ctx->bssDesc), 0, 0x481);
        break;
    case 1:
    case 3:
        WcmSetPhase(10);
        WcmWmReset();
        break;
    case 2:
    case 4:
    default:
        WcmSetPhase(11);
        WcmNotify(7, (s32)((u8 *)&ctx->bssDesc), 0, 0x493);
        break;
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

void WcmWmcbStartDCF(UnkMsg_020b6894 *m) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    switch (m->f2) {
    case 0:
        switch (m->f4) {
        case 0xe:
            if (ctx->phase == 12) {
                WcmSetPhase(8);
                WcmWmReset();
                return;
            }
            WcmSetPhase(9);
            WcmNotify(0, (s32)((u8 *)&ctx->bssDesc), 0, 0x4b7);
            break;
        case 0xf:
            WCMi_ShelterRssi((u8)(m->f8->fe >> 8));
            DC_InvalidateRange(m->f8, 0x620);
            WCMi_CpsifRecvCallback((u32)m->f8->f1e, (u32)m->f8->f18, (u32)m->f8->f2c, m->f8->f6);
            break;
        default:
            WcmSetPhase(11);
            WcmNotify(7, (s32)((u8 *)&ctx->bssDesc), m->f4, 0x4c6);
            break;
        }
        break;
    case 4:
    default:
        WcmSetPhase(11);
        WcmNotify(7, (s32)((u8 *)&ctx->bssDesc), 0, 0x4d1);
        break;
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* same object as W39Ctx (wcmw.ctx), with the 0x1240.. area named */

#pragma thumb on

void WcmWmcbEndDCF(W68Ev2 *e) {
    WCMWork *c = (WCMWork *)WCMi_GetSystemWork();
    switch (e->kind) {
    case 0:
        if (c->phase == 12) {
            WcmSetPhase(0xa);
            WcmWmReset();
            break;
        }
        switch (WM_Disconnect(WcmWmcbDisconnect, 0)) {
        case 2:
            break;
        case 8:
            WcmSetPhase(0xc);
            WcmNotify(1, (s32)((u8 *)&c->bssDesc), 0, 0x4fa);
            break;
        case 3:
            WcmSetPhase(0xa);
            WcmWmReset();
            break;
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, (s32)((u8 *)&c->bssDesc), 0, 0x506);
            break;
        }
        break;
    case 1:
    case 3:
        WcmSetPhase(0xa);
        WcmWmReset();
        break;
    case 2:
    case 4:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, (s32)((u8 *)&c->bssDesc), 0, 0x519);
        break;
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* pool at ctx->f12c4 (size ctx->f12c8): header + 0xd0-byte entries, doubly linked */

#pragma thumb on

#define F1310(c) (*(u16 *)((c)->f12e0 + 0x30))

void WcmWcmbReset(UnkEv_020b6a0c *e) {
    W68Ctx *c;
    int r;
    u16 code;
    u32 v;

    c = (W68Ctx *)WCMi_GetSystemWork();
    if (e->kind == 0) {
    c->f12dd = 0;
    c->f22e8 = 0;
    switch (c->state) {
    case 5:
    case 6:
        WcmSetPhase(3);
        WcmNotify(1, (s32)NULL, 0, 0x53c);
        return;
    case 7:
        WcmSetPhase(3);
        WcmNotify(0, (s32)NULL, 0, 0x542);
        return;
    case 8:
        code = c->f22ea;
        c->f22ea = 0;
        if (code == 0x12 && (F1310(c) & 0x24) != 0x24) {
            F1310(c) |= 0x24;
            v = c->f12d4;
            r = WM_StartConnectEx(WcmWmcbConnect, (u16 *)c->f12e0, 0, (v & 0x30000) == 0x30000 ? 0 : 1, (v & 0xc0000) == 0xc0000 ? 1 : 0);
            switch (r) {
            case 2:
                return;
            case 8:
                WcmSetPhase(0xc);
                WcmNotify(1, (s32)c->f12e0, code, 0x563);
                return;
            case 3:
            default:
                WcmSetPhase(0xb);
                WcmNotify(7, (s32)c->f12e0, code, 0x56c);
                return;
            }
        }
        WcmSetPhase(3);
        WcmNotify(1, (s32)c->f12e0, code, 0x574);
        return;
    case 9:
    case 12:
        WcmSetPhase(3);
        WcmNotify(0, (s32)c->f12e0, 1, 0x57c);
        return;
    case 10:
        WcmSetPhase(3);
        WcmNotify(0, (s32)c->f12e0, 0, 0x583);
        return;
    case 13:
        r = WM_PowerOff((s32)WcmWmcbCommon);
        switch (r) {
        case 2:
            return;
        case 8:
            WcmSetPhase(0xc);
            WcmNotify(1, (s32)NULL, 0, 0x591);
            return;
        case 3:
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, (s32)NULL, 0, 0x59a);
            return;
        }
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 11:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, (s32)NULL, c->state, 0x5a0);
        return;
    }
    } else {
        WcmSetPhase(0xb);
        WcmNotify(7, (s32)NULL, 0, 0x5a7);
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* same object as W39Ctx (wcmw.ctx), with the 0x1240.. area named */

#pragma thumb on

void WcmEditScanExParam(const u8 *bssid, const u8 *ssid, void *cb) {
    WCMWork *c = (WCMWork *)WCMi_GetSystemWork();
    u16 ch;
    int i;
    WCM_UpdateOption((u32)cb);
    c->scanParam.scanBuf = c->recvBuf;
    c->scanParam.scanBufSize = 0x400;
    c->scanParam.channelList = (1 << WcmGetNextScanChannel(0)) >> 1;
    ch = c->scanTime;
    if (ch == 0) {
        ch = WM_GetDispersionScanPeriod();
    }
    c->scanParam.maxChannelTime = ch;
    c->scanParam.scanType = (c->option & 0x300000) != 0x300000;
    if (bssid == 0) {
        MI_CpuCopy8(WCM_Bssid_Any, c->scanParam.bssid, 6);
    } else {
        MI_CpuCopy8(bssid, c->scanParam.bssid, 6);
    }
    if (ssid == 0 || ssid == WCM_Essid_Any) {
        MI_CpuCopy8(WCM_Essid_Any, c->scanParam.ssid, 0x20);
        c->scanParam.ssidLength = 0;
    } else {
        MI_CpuCopy8(ssid, c->scanParam.ssid, 0x20);
        for (i = 0; i < 0x20; i++) {
            if (ssid[i] == 0) {
                break;
            }
        }
        c->scanParam.ssidLength = i;
    }
    c->scanCount = 0;
}

void WcmCpsifWmCallback(u8 *p0) {
    s32 t0 = WCMi_GetCpsifWork();
    if (*(u16 *)p0 == 0x12) {
        *(u16 *)((u8 *)t0 + 0x24) = *(u16 *)((u8 *)p0 + 0x2);
        s32 t1 = *(u16 *)((u8 *)p0 + 0x2);
        if (t1 == 0) {
            ((s32 (*)())WCMi_ResetKeepAliveAlarm)(t1);
        }
        OS_WakeupThread((OSThreadQueue *)(t0 + 0x4));
    }
}

void WcmCpsifWmAsyncCallback(u16 *r) {
    UnkWork_020b6d00 *w = (UnkWork_020b6d00 *)WCMi_GetCpsifWork();
    int res;
    void (*cb)(int res);
    if (r[0] == 0x12) {
        w->f24 = r[1];
        if (r[1] == 0) {
            WCMi_ResetKeepAliveAlarm();
        }
        switch (w->f24) {
        case 0:
            res = 0;
            break;
        case 1:
        default:
            res = -5;
            break;
        }
        cb = w->f2c;
        w->f2c = 0;
        WcmCpsifUnlockMutexInIRQ(w->fc);
        cb(res);
    }
}

#pragma thumb reset

