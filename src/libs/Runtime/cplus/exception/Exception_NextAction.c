#include <nitro/types.h>

typedef struct {
    u8 pad0[4];
    u32 state;
    const u8 *action;
    u8 pad1[0xc];
    u8 sub[1];
} UnkCtx_020e97bc;

extern const u8 *Exception_DecodeSigned(const u8 *p, u32 *out);
extern const u8 *Exception_DecodeUnsigned(const u8 *p, u32 *out);
extern void *Exception_PopStackFrame(void *sub, UnkCtx_020e97bc *ctx);
extern void Exception_FindRecord(void *a, UnkCtx_020e97bc *ctx);
extern void Exception_ReadFrameInfo(void *sub, UnkCtx_020e97bc *ctx);

#pragma thumb on
u8 Exception_NextAction(UnkCtx_020e97bc *ctx)
{
    u32 v9c;
    u32 v98;
    u32 v94;
    u32 v90;
    u32 v8c;
    u32 v88;
    u32 v84;
    u32 v80;
    u32 v7c;
    u32 v78;
    u32 v74;
    u32 v70;
    u32 v6c;
    u32 v68;
    u32 v64;
    u32 v60;
    u32 v5c;
    u32 v58;
    u32 v54;
    u32 v50;
    u32 v4c;
    u32 v48;
    u32 v44;
    u32 v40;
    u32 v3c;
    u32 v38;
    u32 v34;
    volatile u32 v30;
    u32 v2c;
    u32 v28;
    u32 v24;
    u32 v20;
    u32 v1c;
    u32 v18;
    u32 v14;
    u32 v10;
    u32 v0c;
    u32 v08;
    u32 v04;
    u32 v;
    const u8 *p;
    u8 k;

    for (;;) {
        p = ctx->action;
        if (p == 0 || (*p & 0x80)) {
            Exception_FindRecord(Exception_PopStackFrame(ctx->sub, ctx), ctx);
            if (ctx->state == 0)
                return 0xff;
            Exception_ReadFrameInfo(ctx->sub, ctx);
            if (ctx->action == 0)
                continue;
            goto done;
        }
        break;
    }

    switch (*p & 0x1f) {
    case 2:
        p = Exception_DecodeSigned(p + 1, &v9c);
        ctx->action = p + 4;
        break;
    case 3:
        p = Exception_DecodeSigned(p + 1, &v94);
        p = Exception_DecodeSigned(p, &v98);
        ctx->action = p + 4;
        break;
    case 4:
        p = Exception_DecodeSigned(p + 1, &v90);
        ctx->action = p + 4;
        break;
    case 5:
        p = Exception_DecodeSigned(p + 1, &v84);
        p = Exception_DecodeUnsigned(p, &v88);
        p = Exception_DecodeUnsigned(p, &v8c);
        ctx->action = p + 4;
        break;
    case 6:
        p = Exception_DecodeSigned(p + 1, &v7c);
        p = Exception_DecodeSigned(p, &v80);
        ctx->action = p + 4;
        break;
    case 7:
        p = Exception_DecodeSigned(p + 1, &v74);
        p = Exception_DecodeSigned(p, &v78);
        ctx->action = p + 4;
        break;
    case 8:
        p = Exception_DecodeSigned(p + 1, &v68);
        p = Exception_DecodeSigned(p, &v6c);
        p = Exception_DecodeSigned(p, &v70);
        ctx->action = p + 4;
        break;
    case 9:
        p = Exception_DecodeSigned(p + 1, &v58);
        p = Exception_DecodeSigned(p, &v5c);
        p = Exception_DecodeUnsigned(p, &v60);
        p = Exception_DecodeUnsigned(p, &v64);
        ctx->action = p + 4;
        break;
    case 10:
        p = Exception_DecodeSigned(p + 1, &v54);
        ctx->action = p + 4;
        break;
    case 11:
        p = Exception_DecodeSigned(p + 1, &v4c);
        p = Exception_DecodeSigned(p, &v50);
        ctx->action = p + 4;
        break;
    case 12:
        p = Exception_DecodeUnsigned(p + 5, &v44);
        p = Exception_DecodeSigned(p, &v48);
        ctx->action = p;
        break;
    case 13:
        p = Exception_DecodeSigned(p + 1, &v40);
        ctx->action = p;
        break;
    case 15:
        p = Exception_DecodeUnsigned(p + 1, &v34);
        p = Exception_DecodeUnsigned(p, &v38);
        p = Exception_DecodeSigned(p, &v3c);
        ctx->action = p + v34 * 4;
        break;
    case 16:
        p = Exception_DecodeSigned(p + 1, &v24);
        p = Exception_DecodeSigned(p, &v28);
        (void)&v30;
        p += 4;
        p = Exception_DecodeSigned(p, &v2c);
        ctx->action = p + 4;
        break;
    case 17:
        p = Exception_DecodeSigned(p + 1, &v14);
        p = Exception_DecodeSigned(p, &v1c);
        p += 1;
        p = Exception_DecodeSigned(p, &v18);
        p = Exception_DecodeSigned(p, &v20);
        ctx->action = p + 4;
        break;
    case 18:
        p = Exception_DecodeSigned(p + 1, &v08);
        p += 1;
        p = Exception_DecodeSigned(p, &v0c);
        p = Exception_DecodeUnsigned(p, &v10);
        ctx->action = p + 4;
        break;
    case 19:
        p = Exception_DecodeSigned(p + 1, &v04);
        ctx->action = p;
        break;
    default:
        return 0xff;
    }

done:
    while ((k = *ctx->action & 0x1f) == 1) {
        Exception_DecodeSigned(ctx->action + 1, &v);
        ctx->action += v;
    }
    return k;
}
#pragma thumb reset
