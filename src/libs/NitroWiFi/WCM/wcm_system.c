#include <nitro/types.h>
#include "libs/NitroWiFi/WCM/wcm_system.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/wm/wm_sync.h"
#include "libs/NitroWiFi/WCM/wcm_aplist.h"
#include "libs/NitroWiFi/WCM/wcm_wm.h"

typedef struct W39CtxHolder_WCM_CleanupAsync W39CtxHolder_WCM_CleanupAsync;
typedef struct W39CtxHolder_WCM_DisconnectAsync W39CtxHolder_WCM_DisconnectAsync;
typedef struct W39CtxHolder_WCM_EndSearchAsync W39CtxHolder_WCM_EndSearchAsync;
typedef struct W39CtxHolder_WCM_StartupAsync W39CtxHolder_WCM_StartupAsync;
typedef struct W39CtxHolder_WCM_TerminateAsync W39CtxHolder_WCM_TerminateAsync;
typedef struct W39CtxHolder_WCM_UpdateOption W39CtxHolder_WCM_UpdateOption;
typedef struct W39CtxHolder_WcmConfigure W39CtxHolder_WcmConfigure;
typedef struct W39CtxHolder_WcmGetNextScanChannel W39CtxHolder_WcmGetNextScanChannel;
typedef struct W39CtxHolder_WcmNotifyEx W39CtxHolder_WcmNotifyEx;
typedef struct W39CtxHolder_WcmSetPhase W39CtxHolder_WcmSetPhase;

struct W39CtxHolder_WCM_CleanupAsync {
    u32 f0;
    W39Ctx *ctx;
};

struct W39CtxHolder_WCM_DisconnectAsync {
    u32 f0;
    WCMWork *ctx;
};

struct W39CtxHolder_WCM_EndSearchAsync {
    u32 f0;
    W39Ctx *ctx;
};

struct W39CtxHolder_WCM_StartupAsync {
    u32 f0;
    W39Ctx *ctx;
};

struct W39CtxHolder_WCM_TerminateAsync {
    u32 f0;
    WCMWork *ctx;
};

struct W39CtxHolder_WCM_UpdateOption {
    u32 f0;
    W39Ctx *ctx;
};

struct W39CtxHolder_WcmConfigure {
    u32 f0;
    W39Ctx *ctx;
};

struct W39CtxHolder_WcmGetNextScanChannel {
    u32 f0;
    W39Ctx *ctx;
};

struct W39CtxHolder_WcmNotifyEx {
    u32 f0;
    W39Ctx *ctx;
};

struct W39CtxHolder_WcmSetPhase {
    u32 f0;
    W39Ctx *ctx;
};

#pragma thumb on

s32 WcmGetWorkSize(u8 *p0, s32 p1) {
    s32 v0 = (s32)p1;
    if ((s32)p1 == 0) {
        s32 t1 = WcmGetDefaultDevice();
        v0 = t1;
    }
    if (v0 == 1) {
        *(u32 *)p0 = 0x2300;
    } else {
        return 0;
    }
    return 1;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WCM_StartupAsync(void *a, void *b) {
    int en = OS_DisableInterrupts();
    int x;
    int r;
    if ((*(W39CtxHolder_WCM_StartupAsync *)wcmw).ctx == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch ((*(W39CtxHolder_WCM_StartupAsync *)wcmw).ctx->state) {
    case 1:
        x = ((int (*)(void *, void *))WcmConfigure)(a, b);
        break;
    case 2:
        OS_RestoreInterrupts(en);
        return 2;
    case 3:
        OS_RestoreInterrupts(en);
        return 0;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    }
    if (!((BOOL (*)(int))WM_GetAllowedChannel)(x)) {
        return 5;
    }
    if ((*(W39CtxHolder_WCM_StartupAsync *)wcmw).ctx->f12df == 1) {
        r = WcmWmStartup();
    } else {
        r = 7;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WCM_CleanupAsync(void) {
    int en = OS_DisableInterrupts();
    W39Ctx *ctx = (*(W39CtxHolder_WCM_CleanupAsync *)wcmw).ctx;
    int r;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch (ctx->state) {
    case 4:
        OS_RestoreInterrupts(en);
        return 2;
    case 1:
        OS_RestoreInterrupts(en);
        return 0;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    case 3:
        break;
    }
    if (ctx->f12df == 1) {
        r = WcmWmCleanup();
    } else {
        r = 7;
    }
    OS_RestoreInterrupts(en);
    return r;
}

s32 WCM_SearchAsync(s32 p0, s32 p1, s32 p2) {
    if (p0 == 0 || p1 == 0) {
        return WCM_EndSearchAsync();
    }
    return WCM_BeginSearchAsync(p0, p1, p2);
}

s32 WCM_BeginSearchAsync(s32 p0, s32 p1, s32 p2) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)wcmw + 0x4);
    if (t1 == 0) {
        ((s32 (*)())OS_RestoreInterrupts)(t0, t1);
        return 1;
    }
    s32 v2 = (s32)p1;
    if (*(u8 *)((u8 *)t1 + 0x12df) == 1) {
        s32 t3 = WcmWmBeginSearch((void *)p0, (void *)v2, (void *)p2);
        v2 = t3;
    } else {
        v2 = 7;
    }
    ((s32 (*)())OS_RestoreInterrupts)(t0);
    return v2;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WCM_EndSearchAsync(void) {
    int en = OS_DisableInterrupts();
    if ((*(W39CtxHolder_WCM_EndSearchAsync *)wcmw).ctx == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch ((*(W39CtxHolder_WCM_EndSearchAsync *)wcmw).ctx->state) {
    case 6:
        WcmSetPhase(7);
        (*(W39CtxHolder_WCM_EndSearchAsync *)wcmw).ctx->f12da = 4;
        break;
    case 7:
        OS_RestoreInterrupts(en);
        return 2;
    case 3:
        OS_RestoreInterrupts(en);
        return 0;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    }
    OS_RestoreInterrupts(en);
    return 3;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* same object as W39Ctx (wcmw.ctx), with the 0x1240.. area named */

#pragma thumb on

int WCM_ConnectAsync(u16 *cfg, WCMWepDesc *key, void *cb) {
    int en = OS_DisableInterrupts();
    WCMWork *c = (WCMWork *)WCMi_GetSystemWork();
    int r;
    if (c == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch (c->phase) {
    case 3:
        if (cfg == 0) {
            OS_RestoreInterrupts(en);
            return 1;
        }
        if (cfg[0x3c / 2] != 0) {
            OS_RestoreInterrupts(en);
            return 1;
        }
        if (key != 0) {
            if ((key->mode <= 3 && key->keyLength >= 4) || c->wepKeyLength > 0x40) {
                OS_RestoreInterrupts(en);
                return 1;
            }
            c->wepMode = key->mode;
            if (key->mode == 0) {
                MI_CpuFill8(c->wepKey, 0, 0x50);
            } else if (key->mode <= 3) {
                c->wepKeyLength = key->keyLength;
                MI_CpuCopy8(key->key, c->wepKey, 0x50);
            } else {
                c->wepKeyLength = key->keyLength;
                MI_CpuCopy8(key->key, c->wepKey, c->wepKeyLength);
            }
        } else {
            MI_CpuFill8(c->wepKey, 0, 0x54);
        }
        MI_CpuCopy8(cfg, ((u8 *)&c->bssDesc), 0xc0);
        WCM_UpdateOption((u32)cb);
        break;
    case 8:
        OS_RestoreInterrupts(en);
        return 2;
    case 9:
        OS_RestoreInterrupts(en);
        return 0;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    }
    if (c->device == 1) {
        r = WcmWmConnect();
    } else {
        r = 7;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WCM_DisconnectAsync(void) {
    int en = OS_DisableInterrupts();
    WCMWork *ctx = (*(W39CtxHolder_WCM_DisconnectAsync *)wcmw).ctx;
    int r = 0;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch (ctx->phase) {
    case 10:
        OS_RestoreInterrupts(en);
        return 2;
    case 3:
        OS_RestoreInterrupts(en);
        return r;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    case 9:
        break;
    }
    if (ctx->isResetting == 1) {
        WcmSetPhase(10);
        (*(W39CtxHolder_WCM_DisconnectAsync *)wcmw).ctx->pendingEvent = 6;
    } else if (ctx->device == 1) {
        r = WcmWmDisconnect();
    } else {
        r = 7;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WCM_TerminateAsync(void) {
    int en = OS_DisableInterrupts();
    WCMWork *ctx = (*(W39CtxHolder_WCM_TerminateAsync *)wcmw).ctx;
    int r = 0;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch (ctx->phase) {
    case 13:
        OS_RestoreInterrupts(en);
        return 2;
    case 1:
        OS_RestoreInterrupts(en);
        return r;
    case 6:
        WcmSetPhase(13);
        (*(W39CtxHolder_WCM_TerminateAsync *)wcmw).ctx->pendingEvent = 9;
        OS_RestoreInterrupts(en);
        return 3;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    case 3:
    case 9:
    case 12:
        break;
    }
    if (ctx->isResetting == 1) {
        WcmSetPhase(13);
        (*(W39CtxHolder_WCM_TerminateAsync *)wcmw).ctx->pendingEvent = 9;
    } else if (ctx->device == 1) {
        r = WcmWmTerminate();
    } else {
        r = 7;
    }
    OS_RestoreInterrupts(en);
    return r;
}

s32 WCM_GetPhase(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)wcmw + 0x4);
    s32 v2 = (s32)wcmw;
    s32 v3 = 0;
    if (t1 != 0) {
        v2 = 0x12de;
        v3 = *(u8 *)((u8 *)t1 + 0x12de);
    }
    ((s32 (*)())OS_RestoreInterrupts)(t0, v2, t1);
    return v3;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

u32 WCM_UpdateOption(u32 flags) {
    int en = OS_DisableInterrupts();
    W39Ctx *ctx = (*(W39CtxHolder_WCM_UpdateOption *)wcmw).ctx;
    u32 mask = 0;
    u32 old = ctx->f12d4;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return mask;
    }
    if (flags & 0x8000) {
        mask |= 0x3ffe;
        if (!(flags & 0x3ffe)) {
            flags |= 0xa082;
        }
    }
    if (flags & 0x20000) {
        mask |= 0x10000;
    }
    if (flags & 0x80000) {
        mask |= 0x40000;
    }
    if (flags & 0x200000) {
        mask |= 0x100000;
    }
    if (flags & 0x800000) {
        mask |= 0x400000;
    }
    ctx->f12d4 = flags | (old & ~mask);
    OS_RestoreInterrupts(en);
    return old;
}

s32 WCM_GetAllowedChannel(void) {
    s32 t0 = WCMi_GetSystemWork();
    s32 t1 = *(u8 *)((u8 *)t0 + 0x12de);
    if ((u32)t1 >= (u32)3) {
        if ((u32)t1 <= (u32)0xa) {
            s32 t2 = *(u8 *)((u8 *)t0 + 0x12df);
            if (t2 == 1) {
                s32 t3 = ((s32 (*)())WcmWmGetAllowedChannel)(t2);
                return t3;
            }
        }
    }
    return 0;
}

s32 WCMi_GetSystemWork(void) {
    return *(u32 *)((u8 *)wcmw + 0x4);
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

void WcmConfigure(WCMConfig *c, void (*cb)(void *arg)) {
    if (c == 0) {
        (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12c0 = 3;
        (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12c4 = 0;
        (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12c8 = 0;
        (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12cc = 0;
    } else {
        (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12c0 = c->dmaNo & 3;
        if (((4 - ((u32)c->apListBuf & 3)) & 3) + 12 > c->apListBufSize) {
            (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12c4 = 0;
            (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12c8 = 0;
        } else {
            (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12c4 = ((u32)c->apListBuf + 3) & ~3;
            (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12c8 = c->apListBufSize - ((4 - ((u32)c->apListBuf & 3)) & 3);
            MI_CpuFill8((void *)(*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12c4, 0, (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12c8);
        }
        (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->f12cc = c->apListMode;
    }
    (*(W39CtxHolder_WcmConfigure *)wcmw).ctx->cb = cb;
}

void WcmInitOption(void) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)wcmw + 0x4) + 0x12d4) = 0xaaa082;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

u16 WcmGetNextScanChannel(int base) {
    int i;
    for (i = 0; i < 13; i++) {
        int ch = (base + i) % 13;
        if (((*(W39CtxHolder_WcmGetNextScanChannel *)wcmw).ctx->f12d4 & (1 << (ch + 1))) && (WCM_GetAllowedChannel() & (1 << ch))) {
            break;
        }
    }
    return (base + i) % 13 + 1;
}

void WcmNotify(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = *(s16 *)((u8 *)*(u32 *)((u8 *)wcmw + 0x4) + 0x12da);
    *(u16 *)((u8 *)*(u32 *)((u8 *)wcmw + 0x4) + 0x12da) = 0;
    ((s32 (*)())WcmNotifyEx)(t0, p0, p1, p2, p3);
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

void WcmNotifyEx(u16 a, u16 b, u32 c, u32 d, u32 e) {
    W39Ctx *ctx = (*(W39CtxHolder_WcmNotifyEx *)wcmw).ctx;
    if (ctx->cb != 0) {
        WCMNotify arg;
        arg.event = a;
        arg.result = b;
        arg.param0 = (void *)c;
        arg.param2 = e;
        arg.param1 = (void *)d;
        (*(void (*volatile *)(void *))&ctx->cb)(&arg);
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

void WcmSetPhase(int st) {
    int en = OS_DisableInterrupts();
    if ((*(W39CtxHolder_WcmSetPhase *)wcmw).ctx->state == 9 && st != 9) {
        OS_CancelAlarm((*(W39CtxHolder_WcmSetPhase *)wcmw).ctx->alarm);
    }
    if ((*(W39CtxHolder_WcmSetPhase *)wcmw).ctx->state != 11) {
        (*(W39CtxHolder_WcmSetPhase *)wcmw).ctx->state = st;
    }
    if (st == 9) {
        OS_CancelAlarm((*(W39CtxHolder_WcmSetPhase *)wcmw).ctx->alarm);
        OS_SetAlarm((OSiAlarm *)(*(W39CtxHolder_WcmSetPhase *)wcmw).ctx->alarm, 0x022f5341, ((void (*)(void *))WcmKeepAliveAlarm), 0);
    }
    OS_RestoreInterrupts(en);
}

void WCMi_ResetKeepAliveAlarm(void) {
    s32 t0 = OS_DisableInterrupts();
    OS_CancelAlarm((u8 *)(*(u32 *)((u8 *)wcmw + 0x4) + 0x1294));
    s32 t1 = *(u32 *)((u8 *)wcmw + 0x4);
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)wcmw + 0x4) + 0x12de) == 9) {
        ((s32 (*)())OS_SetAlarm)((t1 + 0x1294), 0x22f5341, 0, (u32)WcmKeepAliveAlarm, 0);
    }
    OS_RestoreInterrupts(t0);
}

void WcmKeepAliveAlarm(void) {
    WCMi_ResetKeepAliveAlarm();
}

s32 WcmGetDefaultDevice(void) {
    return 1;
}

#pragma thumb reset

