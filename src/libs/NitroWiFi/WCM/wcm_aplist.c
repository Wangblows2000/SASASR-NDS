#include <nitro/types.h>
#include "libs/NitroWiFi/WCM/wcm_aplist.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/mi/mi_memory_cpu.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"
#include "libs/NitroWiFi/WCM/wcm_util.h"

typedef struct UnkSub_020b58f8 UnkSub_020b58f8;
typedef struct W39Pool W39Pool;

struct W39Pool {
    u32 count;
    WCMApListEntry *f4;
    WCMApListEntry *f8;
    WCMApListEntry ents[1];
};

struct UnkSub_020b58f8 {
    u32 f0;
    u8 key[1];
};

#pragma thumb on

void WCM_ClearApList(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = WCMi_GetSystemWork();
    if (t1 == 0) {
        OS_RestoreInterrupts(t0);
        return;
    }
    s32 t2 = *(u32 *)((u8 *)t1 + 0x12c4);
    if (t2 != 0) {
        s32 t3 = *(u32 *)((u8 *)t1 + 0x12c8);
        if (t3 > 0) {
            ((s32 (*)())MI_CpuFill8)(t2, 0, t3, t2);
        }
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

u32 WCM_CountApList(void) {
    int en = OS_DisableInterrupts();
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    u32 r = 0;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return r;
    }
    if (ctx->apList != 0 && ctx->apListSize > 12) {
        r = *(u32 *)ctx->apList;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

BOOL WCM_LockApList(BOOL set) {
    int en = OS_DisableInterrupts();
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    BOOL r;
    if (ctx == 0) {
        OS_RestoreInterrupts(en);
        return FALSE;
    }
    if (set) {
        r = ctx->isApListLocked != 0;
        ctx->isApListLocked = 1;
    } else {
        r = ctx->isApListLocked != 0;
        ctx->isApListLocked = 0;
    }
    OS_RestoreInterrupts(en);
    return r;
}

void WCM_PointApList(void) {
    ((s32 (*)())WCMi_PointApList)();
}

s32 WCMi_PointApList(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = WCMi_GetSystemWork();
    if (t1 == 0) {
        OS_RestoreInterrupts(t0);
        return 0;
    }
    s32 t2 = (s32)WcmSearchIndexedApList(p0);
    if (t2 == 0) {
        OS_RestoreInterrupts(t0);
        return 0;
    }
    OS_RestoreInterrupts(t0);
    return (t2 + 0x10);
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

void WCMi_EntryApList(UnkObj_020b57f4 *o, u16 id) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    WCMApListEntry *e;
    if (ctx == 0) {
        return;
    }
    if (ctx->isApListLocked != 0) {
        return;
    }
    if (ctx->device == 1 && o->f3c != 0) {
        return;
    }
    e = WcmSearchApList(o->f4);
    if (e == 0) {
        e = WcmAllocApList();
    }
    if (e == 0 && ctx->apListMode == 1) {
        e = (WCMApListEntry *)WcmGetLastApList();
    }
    if (e != 0) {
        ((void (*)(UnkObj_020b57f4 *, void *))WCMi_CopyBssDesc)(o, (u8 *)e + 0x10);
        e->linkLevel = id;
        WcmAppendApList(e);
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

WCMApListEntry *WcmAllocApList(void) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    WCMApList *p;
    WCMApListEntry *e;
    e = 0;
    p = (WCMApList *)ctx->apList;
    if (p != 0 && ctx->apListSize > 12) {
        u32 n = (ctx->apListSize - 12) / 0xd0;
        if (n != 0 && n > p->count) {
            u32 i;
            for (i = 0; i < n; i++) {
                e = (WCMApListEntry *)((u32)p + 0xc + i * sizeof(WCMApListEntry));
                if (e->isUsed == 0) {
                    break;
                }
            }
            if (i < n) {
                e->isUsed = 1;
                e->index = p->count;
                e->next = 0;
                e->prev = p->tail;
                p->tail = e;
                if (e->prev != 0) {
                    e->prev->next = e;
                } else {
                    p->head = e;
                }
                p->count++;
            }
        }
    }
    return e;
}

s32 WcmGetLastApList(void) {
    s32 t0 = WCMi_GetSystemWork();
    s32 t1 = *(u32 *)((u8 *)t0 + 0x12c4);
    if (t1 != 0) {
        if ((u32)*(u32 *)((u8 *)t0 + 0x12c8) > (u32)0xc) {
            return *(u32 *)((u8 *)t1 + 0x4);
        }
    }
    return 0;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* pool at ctx->f12c4 (size ctx->f12c8): header + 0xd0-byte entries, doubly linked */

#pragma thumb on

WCMApListEntry *WcmSearchApList(void *key) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    WCMApListEntry *e = 0;
    W39Pool *p = (W39Pool *)ctx->apList;
    if (key == 0) {
        return e;
    }
    if (p != 0 && ctx->apListSize > 12) {
        for (e = p->f4; e != 0; e = e->next) {
            if (((BOOL (*)(void *, void *))WCM_CompareBssID)(((UnkSub_020b58f8 *)((u8 *)&e->bssDesc))->key, key)) {
                break;
            }
        }
    }
    return e;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* pool at ctx->f12c4 (size ctx->f12c8): header + 0xd0-byte entries, doubly linked */

#pragma thumb on

WCMApListEntry *WcmSearchIndexedApList(u32 key) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    WCMApListEntry *e = 0;
    W39Pool *p = (W39Pool *)ctx->apList;
    if (p != 0 && ctx->apListSize > 12) {
        for (e = p->f4; e != 0; e = e->next) {
            if (e->index == key) {
                break;
            }
        }
    }
    return e;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* pool at ctx->f12c4 (size ctx->f12c8): header + 0xd0-byte entries, doubly linked */

#pragma thumb on

void WcmAppendApList(WCMApListEntry *e) {
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    WCMApList *p = (WCMApList *)ctx->apList;
    WCMApListEntry *it;
    if (e != 0 && p != 0 && ctx->apListSize > 12) {
        for (it = p->head; it != 0; it = it->next) {
            if (it == e) {
                if (it->prev != 0) {
                    it->prev->next = it->next;
                } else {
                    p->head = it->next;
                }
                if (it->next != 0) {
                    it->next->prev = it->prev;
                } else {
                    p->tail = it->prev;
                }
                break;
            }
        }
        e->next = 0;
        e->prev = p->tail;
        p->tail = e;
        if (e->prev != 0) {
            e->prev->next = e;
        } else {
            p->head = e;
        }
        if (it == 0) {
            e->index = p->count;
            p->count++;
        }
    }
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

/* same object as W39Ctx (wcmw.ctx), with the 0x1240.. area named */

#pragma thumb on

void WCMi_CopyBssDesc(WMBssDesc *src, WMBssDesc *dst) {
    W68Oui4 oui4;
    W68Oui5 oui5;
    WCMWork *c = (WCMWork *)WCMi_GetSystemWork();
    u8 total;
    u16 i;
    u8 *p;
    u8 *q;
    MIi_CpuClearFast(0, dst, 0xc0);
    MIi_CpuCopyFast(src, dst, 0x40);
    dst->otherElementCount = 0;
    if (c->device == 1) {
        dst->length = 0x20;
    } else {
        dst->length = 0x40;
    }
    total = 0;
    p = src->elements;
    q = dst->elements;
    oui4 = kWcmWpaOui;
    oui5 = kWcmWmmOui;
    for (i = 0; i < src->otherElementCount; i++) {
        u8 id = p[0];
        u8 len = p[1];
        if (id == 0x32 || id == 0x2a || id == 0x2f || id == 7 || id == 0x30) {
            int n = len + 2;
            ((void (*)(const void *, void *, u8))MI_CpuCopy)(p, q, n);
            q += n;
            total += (u8)n;
            dst->otherElementCount++;
        } else if (id == 0xdd) {
            if (MI_CpuCompare(p + 2, &oui4, 4) == 0 || MI_CpuCompare(p + 2, &oui5, 5) == 0) {
                int n = len + 2;
                ((void (*)(const void *, void *, u8))MI_CpuCopy)(p, q, n);
                q += n;
                total += (u8)n;
                dst->otherElementCount++;
            }
        }
        p += len + 2;
    }
    if (c->device == 1) {
        dst->length += (u16)(u32)total;
    } else {
        dst->length += total;
    }
}

#pragma thumb reset

