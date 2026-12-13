#include <nitro/types.h>

typedef struct {
    u8 pad0[4];
    u32 state;
    const u8 *action;
    u8 pad1[0xc];
    u8 sub[1];
} UnkCtx_020e97bc;

extern const u8 *func_020e9624(const u8 *p, u32 *out);
extern const u8 *func_020e9684(const u8 *p, u32 *out);
extern void *func_020ea5b4(void *sub, UnkCtx_020e97bc *ctx);
extern void func_020e9718(void *a, UnkCtx_020e97bc *ctx);
extern void func_020ea5f8(void *sub, UnkCtx_020e97bc *ctx);

#pragma thumb on
u8 func_020e97bc(UnkCtx_020e97bc *ctx)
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
            func_020e9718(func_020ea5b4(ctx->sub, ctx), ctx);
            if (ctx->state == 0)
                return 0xff;
            func_020ea5f8(ctx->sub, ctx);
            if (ctx->action == 0)
                continue;
            goto done;
        }
        break;
    }

    switch (*p & 0x1f) {
    case 2:
        p = func_020e9624(p + 1, &v9c);
        ctx->action = p + 4;
        break;
    case 3:
        p = func_020e9624(p + 1, &v94);
        p = func_020e9624(p, &v98);
        ctx->action = p + 4;
        break;
    case 4:
        p = func_020e9624(p + 1, &v90);
        ctx->action = p + 4;
        break;
    case 5:
        p = func_020e9624(p + 1, &v84);
        p = func_020e9684(p, &v88);
        p = func_020e9684(p, &v8c);
        ctx->action = p + 4;
        break;
    case 6:
        p = func_020e9624(p + 1, &v7c);
        p = func_020e9624(p, &v80);
        ctx->action = p + 4;
        break;
    case 7:
        p = func_020e9624(p + 1, &v74);
        p = func_020e9624(p, &v78);
        ctx->action = p + 4;
        break;
    case 8:
        p = func_020e9624(p + 1, &v68);
        p = func_020e9624(p, &v6c);
        p = func_020e9624(p, &v70);
        ctx->action = p + 4;
        break;
    case 9:
        p = func_020e9624(p + 1, &v58);
        p = func_020e9624(p, &v5c);
        p = func_020e9684(p, &v60);
        p = func_020e9684(p, &v64);
        ctx->action = p + 4;
        break;
    case 10:
        p = func_020e9624(p + 1, &v54);
        ctx->action = p + 4;
        break;
    case 11:
        p = func_020e9624(p + 1, &v4c);
        p = func_020e9624(p, &v50);
        ctx->action = p + 4;
        break;
    case 12:
        p = func_020e9684(p + 5, &v44);
        p = func_020e9624(p, &v48);
        ctx->action = p;
        break;
    case 13:
        p = func_020e9624(p + 1, &v40);
        ctx->action = p;
        break;
    case 15:
        p = func_020e9684(p + 1, &v34);
        p = func_020e9684(p, &v38);
        p = func_020e9624(p, &v3c);
        ctx->action = p + v34 * 4;
        break;
    case 16:
        p = func_020e9624(p + 1, &v24);
        p = func_020e9624(p, &v28);
        (void)&v30;
        p += 4;
        p = func_020e9624(p, &v2c);
        ctx->action = p + 4;
        break;
    case 17:
        p = func_020e9624(p + 1, &v14);
        p = func_020e9624(p, &v1c);
        p += 1;
        p = func_020e9624(p, &v18);
        p = func_020e9624(p, &v20);
        ctx->action = p + 4;
        break;
    case 18:
        p = func_020e9624(p + 1, &v08);
        p += 1;
        p = func_020e9624(p, &v0c);
        p = func_020e9684(p, &v10);
        ctx->action = p + 4;
        break;
    case 19:
        p = func_020e9624(p + 1, &v04);
        ctx->action = p;
        break;
    default:
        return 0xff;
    }

done:
    while ((k = *ctx->action & 0x1f) == 1) {
        func_020e9624(ctx->action + 1, &v);
        ctx->action += v;
    }
    return k;
}
#pragma thumb reset
