#include <nitro/types.h>

typedef struct {
    u8 f0[0x20];
    u8 f20[0x20];
    u32 f40;
    u16 f44;
    u8 f46[10];
} UnkOut_0206fe40;

typedef struct {
    u32 f0;
    u16 f4;
    u8 f6[0x20];
    u8 f26[0x24];
    u8 f4a[0x21];
    u8 f6b;
    u8 f6c;
    u8 pad6d[5];
    u16 f72;
    u8 pad74[4];
} UnkEnt_0206fe40;

typedef struct {
    UnkOut_0206fe40 *out;
    u64 tick;
    UnkEnt_0206fe40 ent[16];
    s32 best;
} UnkWork_0206fe40;

typedef struct {
    UnkWork_0206fe40 *w;
    void *f4;
    s32 state;
} UnkCtx_0206fe40;

extern UnkCtx_0206fe40 data_0211bf78;
s32 func_0206dfc8(void *w, void (*cb)(void), void *arg);
s32 func_0206e054(void (*cb)(void));
s32 func_0206e0d8(void (*cb)(void));
s32 func_0206e024(void (*cb)(void));
s32 func_0206e170(UnkEnt_0206fe40 *e);
BOOL func_0207007c(u8 *p);
u64 func_020d7dd8(void);
void func_020d5208(const void *src, void *dst, u32 size);
void func_02070098(void);
void func_020700a4(void);
void func_020700b0(void);
void func_020700bc(void);
void func_020700c8(void);

#pragma thumb on
s32 func_0206fe40(void) {
    s32 ret;
    if (data_0211bf78.f4 == NULL || data_0211bf78.w == NULL) {
        return 3;
    }
    ret = 1;
    switch (data_0211bf78.state) {
    case 0:
        data_0211bf78.state = 1;
        if (func_0206dfc8(data_0211bf78.f4, func_02070098, NULL) != 0) {
            data_0211bf78.state = 11;
        }
        break;
    case 2:
        data_0211bf78.state = 3;
        if (func_0206e054(func_020700a4) == 0) {
            if (data_0211bf78.w->tick == 0) {
                data_0211bf78.w->tick = func_020d7dd8();
            }
        } else {
            data_0211bf78.state = 10;
        }
        break;
    case 4:
        if (((func_020d7dd8() - data_0211bf78.w->tick) * 64) / 0x82ea < 3000) {
            data_0211bf78.state = 2;
        } else {
            data_0211bf78.state = 5;
        }
        break;
    case 5:
        data_0211bf78.state = 6;
        if (func_0206e0d8(func_020700b0) != 0) {
            data_0211bf78.state = 10;
        }
        break;
    case 7: {
        s32 i;
        u16 best;
        if (func_0206e170(data_0211bf78.w->ent) != 0) {
            data_0211bf78.state = 10;
        }
        i = 0;
        data_0211bf78.w->best = -1;
        best = 0;
        for (; i < 16; i++) {
            if (data_0211bf78.w->ent[i].f0 != 0 && (data_0211bf78.w->ent[i].f6c & 2) && data_0211bf78.w->ent[i].f6b <= 3 &&
                func_0207007c(data_0211bf78.w->ent[i].f26)) {
                if (data_0211bf78.w->ent[i].f4 >= best) {
                    data_0211bf78.w->best = i;
                    best = data_0211bf78.w->ent[i].f4;
                }
            }
        }
        data_0211bf78.state = 8;
        if (func_0206e024(func_020700bc) != 0) {
            data_0211bf78.state = 11;
        }
        break;
    }
    case 9:
        if (data_0211bf78.w->best >= 0) {
            func_020d5208(data_0211bf78.w->ent[data_0211bf78.w->best].f6, data_0211bf78.w->out->f0, 0x20);
            func_020d5208(data_0211bf78.w->ent[data_0211bf78.w->best].f4a, data_0211bf78.w->out->f20, 0x20);
            data_0211bf78.w->out->f40 = data_0211bf78.w->ent[data_0211bf78.w->best].f6b;
            data_0211bf78.w->out->f44 = data_0211bf78.w->ent[data_0211bf78.w->best].f72;
            func_020d5208(data_0211bf78.w->ent[data_0211bf78.w->best].f26, data_0211bf78.w->out->f46, 10);
            ret = 2;
        } else {
            data_0211bf78.state = 11;
        }
        break;
    case 10:
        data_0211bf78.state = 8;
        if (func_0206e024(func_020700c8) != 0) {
            data_0211bf78.state = 11;
        }
        break;
    case 11:
        ret = 3;
        break;
    case 1:
    case 3:
    case 6:
    case 8:
        break;
    }
    return ret;
}
#pragma thumb reset
