#include <nitro/types.h>
#include "w93/ctx43c.h"

typedef struct {
    u32 id;
    u8 pad4[0xa8];
} UnkEnt93_020902fc;

typedef struct {
    s32 result;             /* 0x0 */
    s32 count;              /* 0x4 */
    u32 status;             /* 0x8 */
    UnkEnt93_020902fc *ents; /* 0xc */
} UnkRes93_020902fc;

s32 func_02074e40(UnkItem93_0212043c *item);
BOOL func_020900d8(UnkItem93_0212043c *items, s32 idx, u32 id);
void func_020a3588(u32 a, u32 id, s32 *out);
BOOL func_020902a8(void);
void func_02090218(u32 id);
void func_02074ef4(UnkItem93_0212043c *item, u32 v);
void func_02075400(UnkItem93_0212043c *item, u32 id);
void func_02074e74(UnkItem93_0212043c *item);
void func_02074eac(UnkItem93_0212043c *item, u32 v);
BOOL func_02074da8(UnkItem93_0212043c *item);
void func_02074ed0(UnkItem93_0212043c *item, u32 v);
void func_0208fe10(s32 idx);


#pragma thumb on
void func_020902fc(u32 a0, UnkRes93_020902fc *res, u8 idx)
{
    s32 i;
    s32 out;

    if (res->result == 0 && res->count != 0 && func_02074e40(&data_0212043c.ctx->items[idx]) != 0) {
        if (data_0212043c.ctx->unk0 != 1) {
            return;
        }
        for (i = 0; i < res->count; i++) {
            if (func_020900d8(data_0212043c.ctx->items, idx, res->ents[i].id) != 0) {
                data_0212043c.ctx->unk1C++;
                data_0212043c.ctx->unk1E = 1;
                res->status = 0x601;
                return;
            }
        }
        for (i = 0; i < res->count; i++) {
            func_020a3588(a0, res->ents[i].id, &out);
            func_020902a8();
            if (out == -1) {
                func_02090218(res->ents[i].id);
                func_02074ef4(&data_0212043c.ctx->items[idx], 1);
            } else {
                func_02075400(&data_0212043c.ctx->items[idx], res->ents[0].id);
                func_02074e74(&data_0212043c.ctx->items[idx]);
                func_02074eac(&data_0212043c.ctx->items[idx], 1);
                if (func_02074da8(&data_0212043c.ctx->items[idx]) != 0) {
                    func_02074ed0(&data_0212043c.ctx->items[idx], 1);
                }
                func_0208fe10(idx);
                data_0212043c.ctx->unk1C++;
                data_0212043c.ctx->unk1E = 1;
                res->status = 0x601;
                data_0212043c.ctx->unk1D = 1;
                return;
            }
        }
        if (res->status != 0x600) {
            data_0212043c.ctx->unk1C++;
            data_0212043c.ctx->unk1E = 1;
        }
    } else if (res->result != 0) {
        if (func_020902a8() != 0) {
            return;
        }
    } else if (data_0212043c.ctx->unk0 == 1 || func_02074e40(&data_0212043c.ctx->items[idx]) == 0) {
        data_0212043c.ctx->unk1C++;
        data_0212043c.ctx->unk1E = 1;
    }
}
#pragma thumb reset
