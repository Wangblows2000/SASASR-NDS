#include <nitro/types.h>
#include "libs/DWC/ghttp/dwc_ghttp.h"
#include "libs/DWC/base/dwc_error.h"
#include "libs/DWC/base/dwc_memfunc.h"
#include "libs/GameSpy/ghttp/ghttpMain.h"

typedef struct UnkHdr_0208eeb0_DWCi_GetGHTTPDataEx UnkHdr_0208eeb0_DWCi_GetGHTTPDataEx;
typedef struct UnkStruct_0208eeb0_DWCi_GetGHTTPDataEx UnkStruct_0208eeb0_DWCi_GetGHTTPDataEx;
typedef struct UnkStruct_0208eeb0_DWCi_RemoveAllGHTTPRequests UnkStruct_0208eeb0_DWCi_RemoveAllGHTTPRequests;

struct UnkHdr_0208eeb0_DWCi_GetGHTTPDataEx { void *arg; Cb_0208ecb0 cb; s32 e; s32 c; };

struct UnkStruct_0208eeb0_DWCi_GetGHTTPDataEx {
    UnkHdr_0208eeb0_DWCi_GetGHTTPDataEx hdr;
    void *buf;
    s32 result;
    struct UnkStruct_0208eeb0_DWCi_GetGHTTPDataEx *next;
};

struct UnkStruct_0208eeb0_DWCi_RemoveAllGHTTPRequests {
    u32 w[4];
    void *unk10;
    u32 unk14;
    struct UnkStruct_0208eeb0_DWCi_RemoveAllGHTTPRequests *next;
};

#pragma thumb on

BOOL DWC_InitGHTTP(void) {
    ghttpStartup();
    sWork_dwc_ghttp.count++;
    return TRUE;
}

s32 DWC_ShutdownGHTTP(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sWork_dwc_ghttp) + 0x4);
    if (t0 <= 0) {
        return 1;
    }
    ((s32 (*)())ghttpCleanup)(t0);
    s32 t1 = (*(u32 *)((u8 *)((u8 *)&sWork_dwc_ghttp) + 0x4) - 0x1);
    *(u32 *)((u8 *)((u8 *)&sWork_dwc_ghttp) + 0x4) = t1;
    if (t1 == 0) {
        ((s32 (*)())DWCi_RemoveAllGHTTPRequests)(t1);
    }
    return 1;
}

s32 DWC_ProcessGHTTP(void) {
    s32 t0 = DWCi_IsError();
    if (t0 != 0) {
        return 0;
    }
    ((s32 (*)())ghttpThink)(t0);
    return 1;
}

BOOL DWCi_GHTTPCompletedCallback(u32 a0, u32 err, u32 a2, u32 a3, UnkStruct_0208ec38 *ctx) {
    void (*cb)(u32, u32, u32, u32) = ctx->cb;
    s32 done = ctx->unkC;
    if (cb) {
        if (err == 0) {
            cb(a2, a3, err, ctx->unk0);
        } else {
            DWCi_HandleGHTTPError(err);
            cb(0, 0, err, ctx->unk0);
        }
    }
    if (err != 0 || done == 1) {
        if (ctx->unk10) {
            ((void (*)(u32, u32, u32))DWC_Free)(4, ctx->unk10, 0);
        } else {
            done = 1;
        }
    }
    DWCi_RemoveGHTTPRequest((UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *)ctx);
    return done != 0 ? TRUE : FALSE;
}

void DWCi_GHTTPProgressCallback(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, UnkStruct_0208ec8c *ctx) {
    void (*cb)(u32, u32, u32, u32, u32, u32) = ctx->cb;
    if (cb) {
        cb(a1, a2, a3, s0, s1, ctx->unk0);
    }
}

s32 DWCi_GetGHTTPDataEx(s32 a, s32 len, s32 c, u32 *d, s32 e, Cb_0208ecb0 cb, void *arg) {
    UnkHdr_0208eeb0_DWCi_GetGHTTPDataEx hdr;
    void *buf = 0;
    UnkStruct_0208eeb0_DWCi_GetGHTTPDataEx *node;
    s32 r;

    if (DWCi_IsError()) {
        return -8;
    }
    hdr.e = e;
    hdr.arg = arg;
    hdr.cb = cb;
    hdr.c = c;
    node = (UnkStruct_0208eeb0_DWCi_GetGHTTPDataEx *)DWCi_AddGHTTPRequest((UnkHdr_0208eeb0_DWCi_AddGHTTPRequest *)&hdr);
    if (node == 0) {
        DWCi_HandleGHTTPError(-5);
        cb(0, 0, -5, arg);
        return -5;
    }
    if (len > 0) {
        buf = ((void * (*)(u32, u32))DWC_Alloc)(4, len);
        if (buf == 0) {
            DWCi_HandleGHTTPError(-5);
            cb(0, 0, -5, arg);
            DWCi_RemoveGHTTPRequest((UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *)node);
            return -5;
        }
        node->buf = buf;
    }
    if (d) {
        r = ghttpGetExA((const char *)a, 0, buf, len, (void *)*d, 0, 0, DWCi_GHTTPProgressCallback, DWCi_GHTTPCompletedCallback, node);
    } else {
        r = ghttpGetExA((const char *)a, 0, buf, len, 0, 0, 0, DWCi_GHTTPProgressCallback, DWCi_GHTTPCompletedCallback, node);
    }
    if (r < 0) {
        DWCi_HandleGHTTPError(r);
        cb(0, 0, r, arg);
        if (node->buf) {
            ((void (*)(u32, void *, u32))DWC_Free)(4, node->buf, 0);
        }
        DWCi_RemoveGHTTPRequest((UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *)node);
    }
    node->result = r;
    return r;
}

s32 DWC_GetGHTTPDataEx(s32 a, s32 b, s32 c, s32 e, s32 f, s32 g) {
    return DWCi_GetGHTTPDataEx(a, b, c, 0, e, (Cb_0208ecb0)f, (void *)g);
}

void DWC_CancelGHTTPRequest(s32 p0) {
    ghttpCancelRequest();
    s32 t0 = (s32)DWCi_FindGHTTPRequest(p0);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x10);
        if (t1 != 0) {
            ((s32 (*)())DWC_Free)(4, t1, 0);
        }
        DWCi_RemoveGHTTPRequest((UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *)t0);
    }
}

s32 DWCi_HandleGHTTPError(s32 err) {
    s32 code = -98000;
    s32 type = 7;

    if (err == 0) {
        return 0;
    }
    switch (err) {
    case -7:
        code -= 800;
        break;
    case -6:
        code -= 810;
        break;
    case -5:
        code -= 840;
        break;
    case -4:
    case -3:
    case -2:
        code -= 820;
        break;
    case -1:
        code -= 830;
        break;
    case 1:
    case 19:
        type = 9;
        code -= 1;
        break;
    case 2:
        code -= 840;
        break;
    case 3:
        code -= 850;
        break;
    case 4:
        code -= 30;
        break;
    case 5:
        code -= 50;
        break;
    case 6:
    case 11:
    case 12:
        code -= 20;
        break;
    case 7:
        code -= 860;
        break;
    case 8:
    case 9:
    case 10:
        code -= 870;
        break;
    case 13:
    case 14:
        code -= 880;
        break;
    case 15:
        code -= 890;
        break;
    case 16:
        code -= 900;
        break;
    case 17:
        code -= 910;
        break;
    }
    DWCi_SetError(type, code);
    return err;
}

UnkStruct_0208eeb0_DWCi_AddGHTTPRequest *DWCi_AddGHTTPRequest(UnkHdr_0208eeb0_DWCi_AddGHTTPRequest *src) {
    UnkStruct_0208eeb0_DWCi_AddGHTTPRequest *p = ((void * (*)(u32, u32))DWC_Alloc)(4, 0x1c);
    if (p == 0) {
        return 0;
    }
    p->hdr = *src;
    p->next = 0;
    p->unk10 = 0;
    if ((*(UnkStruct_0208eeb0_DWCi_AddGHTTPRequest * *)&sWork_dwc_ghttp) == 0) {
        (*(UnkStruct_0208eeb0_DWCi_AddGHTTPRequest * *)&sWork_dwc_ghttp) = p;
        return p;
    } else {
        p->next = (*(UnkStruct_0208eeb0_DWCi_AddGHTTPRequest * *)&sWork_dwc_ghttp);
        (*(UnkStruct_0208eeb0_DWCi_AddGHTTPRequest * *)&sWork_dwc_ghttp) = p;
        return p;
    }
}

void DWCi_RemoveGHTTPRequest(UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *node) {
    UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *p = (*(UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest * *)&sWork_dwc_ghttp);
    if (p == 0) {
        return;
    }
    if (p == node) {
        UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *next = p->next;
        ((void (*)(u32, void *, u32))DWC_Free)(4, p, 0);
        (*(UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest * *)&sWork_dwc_ghttp) = next;
        return;
    }
    while (p->next) {
        if (p->next != node) {
            p = p->next;
        } else {
            UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *q = *(UnkStruct_0208eeb0_DWCi_RemoveGHTTPRequest *volatile *)&p->next;
            p->next = q->next;
            ((void (*)(u32, void *, u32))DWC_Free)(4, q, 0);
            return;
        }
    }
}

UnkStruct_0208ef38 *DWCi_FindGHTTPRequest(s32 id) {
    UnkStruct_0208ef38 *p;
    p = (*(UnkStruct_0208ef38 * *)&sWork_dwc_ghttp);
    while (p != 0 && p->id != id) {
        p = p->next;
    }
    return p;
}

void DWCi_RemoveAllGHTTPRequests(void) {
    UnkStruct_0208eeb0_DWCi_RemoveAllGHTTPRequests *p = (*(UnkStruct_0208eeb0_DWCi_RemoveAllGHTTPRequests * *)&sWork_dwc_ghttp);
    while (p) {
        UnkStruct_0208eeb0_DWCi_RemoveAllGHTTPRequests *cur = p;
        p = p->next;
        if (cur->unk10) {
            ((void (*)(u32, void *, u32))DWC_Free)(4, cur->unk10, 0);
        }
        ((void (*)(u32, void *, u32))DWC_Free)(4, cur, 0);
    }
    (*(UnkStruct_0208eeb0_DWCi_RemoveAllGHTTPRequests * *)&sWork_dwc_ghttp) = 0;
}

#pragma thumb reset

