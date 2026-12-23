#include <nitro/types.h>

typedef struct UnkStruct_020df3dc {
    u16 buf[4][0x100];  /* 0x000 */
    u16 slotAid[4];     /* 0x800 */
    u16 cur;            /* 0x808 */
    u16 f80a;           /* 0x80a */
    u16 f80c;           /* 0x80c */
    u16 aidBits;        /* 0x80e */
    u16 size;           /* 0x810 */
    u16 count;          /* 0x812 */
    u16 total;          /* 0x814 */
    u16 port;           /* 0x816 */
    u16 dbl;            /* 0x818 */
    u16 f81a;           /* 0x81a */
    u16 state;          /* 0x81c */
    u16 f81e;           /* 0x81e */
} UnkStruct_020df3dc;

s32 WMi_CheckStateEx(u32 n, u32 a, u32 b);
s32 WM_GetAID(void);
u16 WM_GetConnectedAIDs(void);
void MIi_CpuCopy16(const void *src, void *dst, u32 n);
s32 WM_SetMPDataToPortEx(void (*cb)(void *), void *arg, void *buf, u16 size, u16 mask, u16 port, u16 flag);
void WmDataSharingSetDataCallback(void *);
void WmDataSharingSendDataSet(UnkStruct_020df3dc *ctx, BOOL f);
void WmDataSharingReceiveData(UnkStruct_020df3dc *ctx, u32 a, const void *data);

#pragma thumb on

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
        mine = WM_GetConnectedAIDs();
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
        WmDataSharingSendDataSet(ctx, FALSE);
        if (got) {
            WmDataSharingReceiveData(ctx, 0, send);
            if (ctx->dbl == 0) {
                WmDataSharingSendDataSet(ctx, next);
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

#pragma thumb reset
