#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

typedef struct {
    u8 b[12];
} UnkEnt_02090768;

typedef struct {
    s32 key;
    u8 pad[0x18];
} UnkRec_02090768;

typedef struct {
    s32 f0;
    s32 count;
    UnkRec_02090768 *recs;
} UnkMsg_02090768;

#define ITEM(i) (&((UnkEnt_02090768 *)data_0212043c.ctx->items)[i])

BOOL func_0208fb90(void);
void func_020758ec(u32, void *, u32);
void func_02090088(void);
s32 func_02074e40(UnkEnt_02090768 *e);
void *func_020909ac(void);
s32 func_0207534c(void *a, UnkEnt_02090768 *e);
s32 func_02074e10(UnkEnt_02090768 *e);
void func_02074eac(UnkEnt_02090768 *e, u32 v);
BOOL func_02074da8(UnkEnt_02090768 *e);
void func_02074ed0(UnkEnt_02090768 *e, u32 v);

void func_02090768(void *unused, UnkMsg_02090768 *m) {
    u32 off;
    int i;
    s32 j;
    if (!func_0208fb90()) return;
    if (data_0212043c.ctx->unk5C != 0) {
        func_020758ec(4, (void *)data_0212043c.ctx->unk5C, 0);
        data_0212043c.ctx->unk5C = 0;
    }
    if (m->f0 != 0) {
        func_02090088();
        return;
    }
    for (i = 0; i < data_0212043c.ctx->count; i++) {
        if (func_02074e40(ITEM(i)) == 3) {
            for (j = 0; j < m->count; j++) {
                if (m->recs[j].key == func_0207534c(func_020909ac(), ITEM(i))) {
                    if (func_02074e10(ITEM(i)) == 0) {
                        data_0212043c.ctx->unk1D = 1;
                        off = i * sizeof(UnkEnt_02090768);
                        func_02074eac((UnkEnt_02090768 *)(data_0212043c.ctx->items + off), 1);
                        if (func_02074da8((UnkEnt_02090768 *)(data_0212043c.ctx->items + off))) func_02074ed0(ITEM(i), 1);
                    }
                    break;
                }
            }
            if (j == m->count && func_02074e10(ITEM(i)) == 1) {
                data_0212043c.ctx->unk1D = 1;
                func_02074eac(ITEM(i), 0);
            }
            if (func_02074da8(ITEM(i))) func_02074ed0(ITEM(i), 1);
        }
    }
    func_02090088();
}

#pragma thumb reset
