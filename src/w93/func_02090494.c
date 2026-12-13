#include <nitro/types.h>
#include "w93/ctx43c.h"

typedef struct {
    s32 result;     /* 0x00 */
    u32 id;         /* 0x04 */
    u8 pad8[0x86];
    char name[9];   /* 0x8e */
    char addr[4];   /* 0x97 */
} UnkRes93_02090494;

typedef struct {
    u8 pad0[0x24];
    u32 addr;       /* 0x24 */
} UnkSelf93_020909ac;

typedef struct {
    char addr[5];
    char name[0x17];
} UnkTmp93_02090494;

extern char data_0210ebb0[];

s32 func_02074e40(UnkItem93_0212043c *item);
UnkSelf93_020909ac *func_020909ac(void);
void func_02075420(UnkSelf93_020909ac *self, UnkItem93_0212043c *item, char *buf);
s32 func_020e3870(const char *a, const char *b);
BOOL func_02074da8(UnkItem93_0212043c *item);
void func_020a338c(u32 a, u32 id);
void func_02075400(UnkItem93_0212043c *item, u32 id);
s32 func_020d683c(char *buf, u32 size, const char *fmt, ...);
u32 func_0207534c(UnkSelf93_020909ac *self, UnkItem93_0212043c *item);
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_02090218(u32 id);
s32 func_0209014c(UnkItem93_0212043c *items, s32 count, u32 id);
void func_02074eac(UnkItem93_0212043c *item, u32 v);
void func_02074ed0(UnkItem93_0212043c *item, u32 v);
void func_0208fe10(s32 idx);
void func_020a33c8(u32 a, u32 id);

#pragma thumb on
void func_02090494(u32 a0, UnkRes93_02090494 *res)
{
    UnkTmp93_02090494 tmp;
    BOOL found = FALSE;
    BOOL flag = FALSE;
    s32 i;
    s32 n;
    u32 v;

    if (res->result != 0) {
        return;
    }
    for (i = 0; i < data_0212043c.ctx->count; i++) {
        if (func_02074e40(&data_0212043c.ctx->items[i]) == 1) {
            func_02075420(func_020909ac(), &data_0212043c.ctx->items[i], tmp.name);
            if (func_020e3870(tmp.name, res->name) == 0) {
                if (func_02074da8(&data_0212043c.ctx->items[i]) != 0) {
                    flag = TRUE;
                }
                func_020a338c(a0, res->id);
                func_02075400(&data_0212043c.ctx->items[i], res->id);
                found = TRUE;
            }
        } else if (func_02074e40(&data_0212043c.ctx->items[i]) == 3 || func_02074e40(&data_0212043c.ctx->items[i]) == 2) {
            v = func_020909ac()->addr;
            func_020d683c(tmp.addr, 5, data_0210ebb0, (u8)(v >> 24), (u8)(v >> 16), (u8)(v >> 8), (u8)v);
            if (res->id == func_0207534c(func_020909ac(), &data_0212043c.ctx->items[i]) && func_020e1324(tmp.addr, res->addr, 4) == 0) {
                if (func_02074da8(&data_0212043c.ctx->items[i]) != 0) {
                    flag = TRUE;
                }
                func_020a338c(a0, res->id);
                found = TRUE;
            }
        }
    }
    if (found) {
        func_02090218(res->id);
        n = func_0209014c(data_0212043c.ctx->items, data_0212043c.ctx->count, res->id);
        func_02074eac(&data_0212043c.ctx->items[n], 1);
        if (func_02074da8(&data_0212043c.ctx->items[n]) != 0) {
            func_02074ed0(&data_0212043c.ctx->items[n], 1);
            if (!flag) {
                func_0208fe10(n);
                data_0212043c.ctx->unk1D = 1;
            }
        }
    } else {
        func_020a33c8(a0, res->id);
    }
}
#pragma thumb reset
