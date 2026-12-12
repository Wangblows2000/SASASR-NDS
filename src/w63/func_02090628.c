#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

typedef struct {
    u8 b[12];
} UnkEnt_02090628;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x86];
    char name[1];   /* 0x8e */
} UnkMsg_02090628;

#define ITEM(i) (&((UnkEnt_02090628 *)data_0212043c.ctx->items)[i])

s32 func_02074e40(UnkEnt_02090628 *e);
void *func_020909ac(void);
void func_02075420(void *a, UnkEnt_02090628 *e, char *out);
s32 func_020e3870(const char *a, const char *b);
s32 func_0207534c(void *a, UnkEnt_02090628 *e);
s32 func_02074dc8(UnkEnt_02090628 *e);
void func_02075400(UnkEnt_02090628 *e, s32 k);
void func_02074e74(UnkEnt_02090628 *e);
s32 func_0209014c(UnkEnt_02090628 *tab, s32 n, s32 key);
void func_02074eac(UnkEnt_02090628 *e, u32 v);
BOOL func_02074da8(UnkEnt_02090628 *e);
void func_02074ed0(UnkEnt_02090628 *e, u32 v);
void func_0208fe10(s32 i);

void func_02090628(void *unused, UnkMsg_02090628 *m) {
    char buf[0x18];
    s32 changed = 0;
    s32 keep = 0;
    s32 i;
    s32 r;

    if (m->f0 != 0) {
        return;
    }
    for (i = 0; i < data_0212043c.ctx->count; i++) {
        if (func_02074e40(ITEM(i)) == 1) {
            func_02075420(func_020909ac(), ITEM(i), buf);
            if (func_020e3870(buf, m->name) == 0) {
                func_02075400(ITEM(i), m->f4);
                func_02074e74(ITEM(i));
                changed = 1;
            }
        } else if (func_02074e40(ITEM(i)) == 3 || func_02074e40(ITEM(i)) == 2) {
            if (m->f4 == func_0207534c(func_020909ac(), ITEM(i))) {
                if (func_02074dc8(ITEM(i)) == 1) {
                    keep = 1;
                } else {
                    func_02075400(ITEM(i), m->f4);
                    func_02074e74(ITEM(i));
                    changed = 1;
                }
            }
        }
    }
    if (changed) {
        r = func_0209014c((UnkEnt_02090628 *)data_0212043c.ctx->items, data_0212043c.ctx->count, m->f4);
        if (!keep) {
            func_02074eac(ITEM(r), 1);
            if (func_02074da8(ITEM(r))) {
                func_02074ed0(ITEM(r), 1);
            }
            func_0208fe10(r);
        }
        data_0212043c.ctx->unk1D = 1;
    }
}

#pragma thumb reset
