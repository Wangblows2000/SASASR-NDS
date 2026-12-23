#include <nitro/types.h>
#include "libs/NitroSDK/wm/wm_ds.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/NitroSDK/math/pop.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/wm/wm_mp.h"
#include "libs/NitroSDK/wm/wm_sync.h"
#include "libs/NitroSDK/wm/wm_system.h"

typedef struct UnkCtx_020df98c UnkCtx_020df98c;

struct UnkCtx_020df98c {
    u8 buf[4][0x200];
    u16 seq[4];       /* 0x800 */
    u16 cur;          /* 0x808 */
    u16 sendIdx;      /* 0x80a */
    u8 _80c[0x814 - 0x80c];
    u16 size;         /* 0x814 */
    u8 _816[0x81c - 0x816];
    u16 state;        /* 0x81c */
};

#pragma thumb on

s32 WM_StartDataSharing(UnkStruct_020df3dc *ctx, u16 port, u16 aidBits, u16 size, BOOL dbl) {
    s32 ret;
    u16 mine = 1;
    s32 parent;
    int i;

    ret = WMi_CheckStateEx(2, 9, 10);
    if (ret != 0) {
        return ret;
    }
    if (ctx == NULL) {
        return 6;
    }
    if (port >= 16) {
        return 6;
    }
    if (aidBits == 0) {
        return 6;
    }
    parent = WM_GetAID();
    if (parent == 0) {
        mine = ((u16 (*)(void))WM_GetConnectedAIDs)();
    }
    MIi_CpuClearFast(0, ctx, sizeof(UnkStruct_020df3dc));
    ctx->cur = 0;
    ctx->f80a = 0;
    ctx->f80c = 0;
    ctx->size = size;
    ctx->port = port;
    ctx->aidBits = 0;
    ctx->dbl = dbl != 0 ? 1 : 0;
    {
        u32 bits = aidBits | (u16)(1 << parent);
        u16 count;
        ctx->aidBits = bits;
        count = ((u16 (*)(u32))MATH_CountPopulation)(bits);
        ctx->count = count;
        ctx->total = size * count;
    }
    if (ctx->total > 0x1fc) {
        ctx->aidBits = 0;
        return 6;
    }
    ctx->total += 4;
    ctx->state = 1;
    if (parent == 0) {
        for (i = 0; i < 4; i++) {
            ctx->buf[i][0] = ctx->aidBits & (mine | 1);
        }
        WM_SetPortCallback(port, ((void (*)(void *))WmDataSharingReceiveCallback_Parent), (u32)ctx);
        for (i = 0; i < (ctx->dbl == 1 ? 2 : 1); i++) {
            ctx->cur = (ctx->cur + 1) & 3;
            ret = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, ctx, ctx->buf[i], ctx->total, (u16)(mine & ctx->aidBits), ctx->port, 1);
            if (ret == 7) {
                ctx->slotAid[i] = 0xffff;
                ctx->f80a = (ctx->f80a + 1) & 3;
            } else if (ret != 0 && ret != 2) {
                ctx->state = 5;
                return 1;
            }
        }
    } else {
        ctx->f80a = 3;
        WM_SetPortCallback(port, ((void (*)(void *))WmDataSharingReceiveCallback_Child), (u32)ctx);
    }
    return 0;
}

s32 WM_EndDataSharing(s32 p0) {
    if ((s32)p0 == 0) {
        return 6;
    }
    if (*(u16 *)((u8 *)p0 + 0x80e) == 0) {
        return 3;
    }
    WM_SetPortCallback(*(u16 *)((u8 *)p0 + 0x816), 0, 0);
    *(u16 *)((u8 *)p0 + 0x80e) = 0;
    *(u16 *)((u8 *)p0 + 0x81c) = 0;
    return 0;
}

s32 WM_StepDataSharing(UnkStruct_020df3dc *ctx, const void *send, void *recv) {
    s32 ret;
    s32 parent;
    u16 mine;
    u16 st;
    BOOL next;
    s32 result;

    ret = WMi_CheckStateEx(2, 9, 10);
    if (ret != 0) {
        return ret;
    }
    if (ctx == NULL) {
        return 6;
    }
    if (send == NULL) {
        return 6;
    }
    if (recv == NULL) {
        return 6;
    }
    parent = WM_GetAID();
    if (parent == 0) {
        mine = ((u16 (*)(void))WM_GetConnectedAIDs)();
    }
    st = ctx->state;
    if (st == 5) {
        return 1;
    }
    if (st != 1 && st != 4) {
        return 3;
    }
    result = 5;
    if (parent == 0) {
        BOOL got = FALSE;
        next = FALSE;
        if (st == 4) {
            u16 slot;
            ctx->state = 1;
            slot = (ctx->cur + 3) & 3;
            ret = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, ctx, ctx->buf[slot], ctx->total, (u16)(mine & ctx->aidBits), ctx->port, 1);
            if (ret == 7) {
                ctx->slotAid[slot] = 0xffff;
                ctx->f80a = (ctx->f80a + 1) & 3;
            } else if (ret != 0 && ret != 2) {
                ctx->state = 5;
                return 1;
            }
        }
        if (ctx->f80c != ctx->f80a) {
            u16 rd;
            got = TRUE;
            ctx->buf[ctx->f80c][0] |= 1;
            MIi_CpuCopy16(ctx->buf[ctx->f80c], recv, 0x200);
            rd = ctx->f80c;
            ctx->f81a = ctx->slotAid[rd];
            ctx->f80c = (rd + 1) & 3;
            result = 0;
            if (ctx->dbl == 0 && mine != 0 && ctx->buf[ctx->cur][0] == 1) {
                next = TRUE;
            } else {
                next = FALSE;
            }
        }
        WmDataSharingSendDataSet((WMDataSharingInfo *)ctx, FALSE);
        if (got) {
            WmDataSharingReceiveData((WMDataSharingInfo *)ctx, 0, send);
            if (ctx->dbl == 0) {
                WmDataSharingSendDataSet((WMDataSharingInfo *)ctx, next);
            }
        }
    } else {
        BOOL doSend = FALSE;
        if (st == 4) {
            ctx->state = 1;
            doSend = TRUE;
        } else if (ctx->f80c != ctx->cur) {
            if (!(ctx->buf[ctx->f80c][0] & 1)) {
                ctx->buf[ctx->f80c][0] |= 1;
            } else {
                u16 rd;
                MIi_CpuCopy16(ctx->buf[ctx->f80c], recv, 0x200);
                doSend = TRUE;
                result = 0;
                rd = ctx->f80c;
                ctx->f81a = ctx->slotAid[rd];
                ctx->f80c = (rd + 1) & 3;
            }
        }
        if (doSend) {
            u16 *dst = &ctx->buf[ctx->f80a][0x10];
            MIi_CpuCopy16(send, dst, ctx->size);
            ret = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, ctx, dst, ctx->size, ctx->aidBits, ctx->port, 1);
            ctx->f80a = (ctx->f80a + 1) & 3;
            if (ret != 2 && ret != 0) {
                ctx->state = 5;
                result = 1;
            }
        }
    }
    return result;
}

void WmDataSharingSetDataCallback(WMPortSendCallback *a) {
    WMArm9Buf *wm = (WMArm9Buf *)WMi_GetSystemWork();
    WMDataSharingInfo *c = wm->portCallbackArg[a->port];
    void (*cb)(void *) = wm->portCallback[a->port];
    s32 x;

    if ((cb == ((void (*)(void *))WmDataSharingReceiveCallback_Parent) || cb == ((void (*)(void *))WmDataSharingReceiveCallback_Child)) && c != NULL && c == a->arg) {
        x = WM_GetAID();
        if (a->errcode == 0) {
            if (x == 0) {
                c->seqNum[c->sendIndex] = a->seqNo >> 1;
                c->sendIndex = (c->sendIndex + 1) & 3;
            }
        } else if (a->errcode == 10) {
            if (x != 0) {
                c->sendIndex = (c->sendIndex + 3) & 3;
            }
            c->state = 4;
        } else {
            c->state = 5;
        }
    }
}

void WmDataSharingReceiveCallback_Parent(WMPortRecvCallback *a) {
    WMDataSharingInfo *c = a->arg;

    if (c == NULL) {
        return;
    }
    if (a->errcode == 0) {
    switch (a->state) {
    case 0x15:
        WmDataSharingReceiveData(c, a->aid, (const void *)(u32)a->data);
        WmDataSharingSendDataSet(c, 0);
        break;
    case 7:
        WmDataSharingSendDataSet(c, 0);
        break;
    case 9:
    case 0x1a: {
        s32 bit = 1 << a->aid;
        u32 e = OS_DisableInterrupts();
        u16 cur = c->writeIndex;
        c->ds[cur].aidBitmap &= (u16)~bit;
        if (c->doubleMode == 1) {
            c->ds[(u16)((cur + 1) & 3)].aidBitmap &= (u16)~bit;
        }
        OS_RestoreInterrupts(e);
        WmDataSharingSendDataSet(c, 0);
        if (c->doubleMode == 1) {
            WmDataSharingSendDataSet(c, 0);
        }
        break;
    }
    case 0x19:
        break;
    }
    } else {
        c->state = 5;
    }
}

void WmDataSharingReceiveCallback_Child(WMPortRecvCallback *a) {
    UnkCtx_020df98c *c = a->arg;

    if (c == NULL) {
        return;
    }
    if (a->errcode == 0) {
        switch (a->state) {
        case 7:
        case 9:
        case 0x19:
        case 0x1a:
            break;
        case 0x15: {
            u16 *data = a->data;
            u32 len = a->length;
            u16 bits = *data;
            s32 aid = WM_GetAID();
            if (len != c->size && len > 0x200) {
                len = 0x200;
            }
            if (len < 4) {
                return;
            }
            if (!(bits & (1 << aid))) {
                return;
            }
            MIi_CpuCopy16(data, c->buf[c->cur], len);
            c->seq[c->cur] = a->seqNo >> 1;
            c->cur = (c->cur + 1) & 3;
            break;
        }
        }
    } else {
        c->state = 5;
    }
}
#pragma thumb reset

static inline BOOL HasBit(WMDataSharingInfo *c, u16 idx, u16 bit) {
    return (*(u16 *)((u8 *)c + idx * 0x200) & bit) != 0;
}

#pragma thumb on
void WmDataSharingReceiveData(WMDataSharingInfo *c, u32 aid, const void *src) {
    u16 bit = 1 << aid;
    u16 bits = c->aidBitmap;
    u16 cur;
    void *dst;
    u32 e;

    if (!(bits & bit)) {
        return;
    }
    cur = c->writeIndex;
    if (!HasBit(c, cur, bit)) {
        if (c->doubleMode != 1) {
            return;
        }
        cur = (u16)((cur + 1) & 3);
        if (!HasBit(c, cur, bit)) {
            return;
        }
    }
    dst = (void *)WmGetSharedDataAddress((s32)c, bits, (s32)((u8 *)&c->ds[cur].data), aid);
    if (src != NULL) {
        MIi_CpuCopy16(src, dst, c->dataLength);
    } else {
        MIi_CpuClear16(0, dst, c->dataLength);
    }
    e = OS_DisableInterrupts();
    c->ds[cur].aidBitmap &= (u16)~bit;
    c->ds[cur].receivedBitmap |= bit;
    OS_RestoreInterrupts(e);
}

void WmDataSharingSendDataSet(WMDataSharingInfo *c, u32 flag) {
    u32 e;
    u32 aids;
    u16 cur;
    u16 next;
    u32 fill;
    s32 r;

    e = OS_DisableInterrupts();
    if (c->ds[c->writeIndex].aidBitmap == 0) {
        aids = WM_GetConnectedAIDs();
        cur = c->writeIndex;
        next = (cur + 1) & 3;
        fill = (c->doubleMode == 1) ? (u16)((next + 1) & 3) : next;
        MIi_CpuClear16(0, &c->ds[fill], sizeof(WMDataSet));
        c->ds[fill].aidBitmap = c->aidBitmap & (aids | 1);
        c->writeIndex = next;
        c->ds[cur].aidBitmap = c->aidBitmap;
        if (flag == 1) {
            c->ds[cur].aidBitmap &= 0xfffe;
        }
        OS_RestoreInterrupts(e);
        r = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, c, (u16 *)&c->ds[cur], c->dataSetLength, aids & c->aidBitmap, c->port, 1);
        if (r == 7) {
            c->seqNum[cur] = 0xffff;
            c->sendIndex = (c->sendIndex + 1) & 3;
            return;
        }
        if (r != 0 && r != 2) {
            c->state = 5;
        }
    } else {
        OS_RestoreInterrupts(e);
    }
}

void *WM_GetSharedDataAddress(void *c, WMDataSet *b, u32 aid) {
    u32 bit = 1 << aid;
    u16 bits;
    u16 done;

    if (c == NULL) {
        return NULL;
    }
    if (b == NULL) {
        return NULL;
    }
    bits = b->aidBitmap;
    done = b->receivedBitmap;
    if (!(bits & bit)) {
        return NULL;
    }
    if (done & bit) {
        return (void *)WmGetSharedDataAddress((s32)c, bits, (s32)((u8 *)&b->data), aid);
    }
    return NULL;
}

s32 WmGetSharedDataAddress(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = MATH_CountPopulation((((1 << p3) - 0x1) & (s32)p1));
    return ((s32)p2 + (*(u16 *)((u8 *)p0 + 0x810) * t0));
}

#pragma thumb reset

