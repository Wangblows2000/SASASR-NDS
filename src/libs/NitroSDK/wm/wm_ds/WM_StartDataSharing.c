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
void MIi_CpuClearFast(u32 v, void *dst, u32 n);
u16 MATH_CountPopulation(u32 v);
void WM_SetPortCallback(u16 port, void (*cb)(void *), void *arg);
s32 WM_SetMPDataToPortEx(void (*cb)(void *), void *arg, void *buf, u16 size, u16 mask, u16 port, u16 flag);
void WmDataSharingReceiveCallback_Parent(void *);
void WmDataSharingSetDataCallback(void *);
void WmDataSharingReceiveCallback_Child(void *);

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
        mine = WM_GetConnectedAIDs();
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
        count = MATH_CountPopulation(bits);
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
        WM_SetPortCallback(port, WmDataSharingReceiveCallback_Parent, ctx);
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
        WM_SetPortCallback(port, WmDataSharingReceiveCallback_Child, ctx);
    }
    return 0;
}

#pragma thumb reset
