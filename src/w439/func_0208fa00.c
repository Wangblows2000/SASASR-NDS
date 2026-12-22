#include <nitro/types.h>
#include "w93/ctx43c.h"

BOOL func_02075744(void);
BOOL func_0208fe6c(void);
BOOL func_02090744(void);
BOOL func_020ac2a4(void);
void func_020ac2bc(void);
void func_020ac260(void);
void func_0208fee0(UnkItem93_0212043c *items, s32 count);
s32 func_02074e40(UnkItem93_0212043c *item);
void func_02090088(void);
void *func_020758c0(u32 heap, u32 size);
void func_0208fc00(s32 code, s32 err);
u32 func_020909ac(void);
u32 func_0207534c(u32 a, UnkItem93_0212043c *item);
void func_02090768(void);
void func_020a38b0(u32 **a, u32 *ids, s32 n, u32 d, void (*cb)(void), u32 e);
BOOL func_020902a8(void);

#pragma thumb on
void func_0208fa00(void)
{
    s32 cnt;
    s32 i;
    s32 j;
    UnkCtx93_0212043c *c;

    if (data_0212043c.ctx == 0 || func_02075744() != 0) {
        return;
    }
    if (data_0212043c.ctx->items == 0) {
        if (data_0212043c.ctx->unk4 != 0 && *data_0212043c.ctx->unk4 != 0) {
            func_0208fe6c();
        }
        return;
    }
    if (func_02090744() != 0 || func_020ac2a4() != 0) {
        data_0212043c.unk4 = 1;
        data_0212043c.unk0 = 0;
        func_020ac2bc();
        data_0212043c.unk4 = 0;
        if (data_0212043c.unk0 == 1) {
            data_0212043c.unk0 = 0;
            func_020ac260();
        }
    }
    if (data_0212043c.ctx->unk4 != 0 && *data_0212043c.ctx->unk4 != 0) {
        if (func_0208fe6c() != 0) {
            return;
        }
        if (data_0212043c.ctx->unk0 == 0) {
            return;
        }
        if (data_0212043c.ctx->items != 0 && data_0212043c.ctx->unk1E != 3 && data_0212043c.ctx->unk8 > 7) {
            if (data_0212043c.ctx->unk1E <= 1) {
                func_0208fee0(data_0212043c.ctx->items, data_0212043c.ctx->count);
            }
            if (data_0212043c.ctx->unk1C >= data_0212043c.ctx->count) {
                data_0212043c.ctx->unk1E = 3;
                data_0212043c.ctx->unk1F++;
            }
        }
    }
    if (data_0212043c.ctx->unk1F < 2) {
        return;
    }
    if (data_0212043c.ctx->unk4 != 0 && *data_0212043c.ctx->unk4 != 0) {
        cnt = 0;
        j = 0;
        for (i = 0; i < data_0212043c.ctx->count; i++) {
            if (func_02074e40(&data_0212043c.ctx->items[i]) == 3) {
                cnt++;
            }
        }
        if (cnt == 0) {
            data_0212043c.ctx->unk1F = 0;
            func_02090088();
            return;
        }
        data_0212043c.ctx->unk5C = func_020758c0(4, cnt * 4);
        if (data_0212043c.ctx->unk5C == 0) {
            func_0208fc00(9, -0x11171);
            return;
        }
        for (i = 0; i < data_0212043c.ctx->count; i++) {
            if (func_02074e40(&data_0212043c.ctx->items[i]) == 3) {
                data_0212043c.ctx->unk5C[j] = func_0207534c(func_020909ac(), &data_0212043c.ctx->items[i]);
                j++;
            }
        }
        c = *(UnkCtx93_0212043c * volatile *)&data_0212043c.ctx;
        func_020a38b0(c->unk4, c->unk5C, cnt, 0, func_02090768, 0);
        if (func_020902a8() != 0) {
            return;
        }
    }
    data_0212043c.ctx->unk1F = 0;
}
#pragma thumb reset
