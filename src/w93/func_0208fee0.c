#include <nitro/types.h>
#include "w93/ctx43c.h"

typedef struct {
    u32 unk0;
    u8 pad4[0x210];
} UnkInfo93_0208fee0;

void func_020a3454(u32 **a, s32 *n);
void func_020902a8(void);
void func_020a3480(u32 **a, s32 idx, UnkInfo93_0208fee0 *info);
u32 func_0208fd10(s32 idx);
BOOL func_02074dc8(UnkItem93_0212043c *item);
void func_02075400(UnkItem93_0212043c *item, u32 id);
void func_02074e74(UnkItem93_0212043c *item);
BOOL func_02074da8(UnkItem93_0212043c *item);
void func_02074ed0(UnkItem93_0212043c *item, u32 v);
void func_020a3648(u32 **a, u32 id);
BOOL func_02074e28(UnkItem93_0212043c *item);
BOOL func_020900d8(UnkItem93_0212043c *items, u8 idx, u32 id);
void func_020a3588(u32 **a, u32 id, s32 *out);
void func_02090218(u32 id);
void func_02074ef4(UnkItem93_0212043c *item, u32 v);
u32 func_020909ac(void);
s32 func_0207534c(u32 a, UnkItem93_0212043c *item);
void func_02075420(u32 a, UnkItem93_0212043c *item, u8 *buf);
void func_020902fc(void);
void func_020a313c(u32 **a, u32 b, u32 c, u32 d, u32 e, u8 *buf, u32 g, u32 h, void (*cb)(void), u32 idx);

#pragma thumb on
void func_0208fee0(UnkItem93_0212043c *items, s32 count)
{
    UnkInfo93_0208fee0 info;
    u8 buf[0x18];
    s32 n;
    s32 k;
    s32 i;
    u32 id;

    if (data_0212043c.ctx->unk1E == 0) {
        func_020a3454(data_0212043c.ctx->unk4, &n);
        func_020902a8();
        for (k = 0; k < n; k++) {
            func_020a3480(data_0212043c.ctx->unk4, k, &info);
            func_020902a8();
            for (i = 0; i < count; i++) {
                if (info.unk0 == func_0208fd10(i)) {
                    if (func_02074dc8(&items[i]) == 0) {
                        func_02075400(&items[i], info.unk0);
                        func_02074e74(&items[i]);
                        if (func_02074da8(&data_0212043c.ctx->items[i]) != 0) {
                            func_02074ed0(&data_0212043c.ctx->items[i], 1);
                        }
                        data_0212043c.ctx->unk1D = 1;
                    }
                    break;
                }
            }
            if (i == count) {
                func_020a3648(data_0212043c.ctx->unk4, info.unk0);
                func_020902a8();
                n--;
                k--;
            }
        }
        data_0212043c.ctx->unk1E = 1;
    }
    for (; data_0212043c.ctx->unk1C < count; data_0212043c.ctx->unk1C++) {
        if (func_02074e28(&items[data_0212043c.ctx->unk1C]) != 0) {
            continue;
        }
        id = func_0208fd10(data_0212043c.ctx->unk1C);
        if (id != 0) {
            if (func_020900d8(items, data_0212043c.ctx->unk1C, id) == 0) {
                func_020a3588(data_0212043c.ctx->unk4, id, &k);
                func_020902a8();
                if (k == -1) {
                    func_02090218(id);
                    func_02074ef4(&items[data_0212043c.ctx->unk1C], 1);
                }
            }
        } else if (func_0207534c(func_020909ac(), &items[data_0212043c.ctx->unk1C]) == -1) {
            func_02075420(func_020909ac(), &items[data_0212043c.ctx->unk1C], buf);
            func_020a313c(data_0212043c.ctx->unk4, 0, 0, 0, 0, buf, 0, 0, func_020902fc, data_0212043c.ctx->unk1C);
            data_0212043c.ctx->unk1E = 2;
            return;
        }
    }
}
#pragma thumb reset
