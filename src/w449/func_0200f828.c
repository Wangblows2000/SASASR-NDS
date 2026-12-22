#include <nitro/types.h>

typedef struct { u32 v; } UnkHash;

typedef struct {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
} UnkRes_0200f828;

typedef struct {
    u8 pad0[8];
    void *f8;
    u8 padc[8];
} UnkDL_0200f828;

typedef struct {
    void *f0;
    UnkRes_0200f828 *f4;
    u32 f8;
    UnkDL_0200f828 dl;
} UnkGlobal_0200f828;

typedef struct {
    void *vtbl;
    u8 b4;
    u8 pad5[3];
    s32 f8;
    s16 hc;
    u8 be;
    u8 bf;
    s32 f10;
    s32 f14;
    s32 f18;
    s16 h1c;
    u8 pad1e[2];
    s32 f20;
    s32 f24;
} UnkStruct_0200f828;

extern u8 data_02103f84[];
extern UnkGlobal_0200f828 data_02114630;
extern u32 data_0211465c;
extern u32 data_02114658;
extern s32 data_02103f6c;
extern s32 data_02103f68;
extern s32 data_02103f64;
extern s32 data_02103f60;
extern const char data_02103fe0[];
extern u8 data_02103fe8[];

u32 func_0203b000(UnkHash *h, const char *s);
UnkRes_0200f828 *func_0203a4d0(UnkHash h, void *b, s32 c, s32 d, s32 e);
void func_0203a870(UnkRes_0200f828 *r, s32 a, s32 b);
void *func_02038338(u32 size);
void func_020ce59c(UnkDL_0200f828 *dl, void *buf, u32 size);
void func_020ce75c(UnkDL_0200f828 *dl, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u32 h);
void func_020ce7ac(UnkDL_0200f828 *dl, u32 a, s32 b);
void func_020ce7d4(UnkDL_0200f828 *dl, s32 a);
void func_020ce6b8(UnkDL_0200f828 *dl, s32 a, s32 b);
void func_020ce6e4(UnkDL_0200f828 *dl, s32 a, s32 b, s32 c);
void func_020ce714(UnkDL_0200f828 *dl, s32 a, s32 b);
void func_020ce7ec(UnkDL_0200f828 *dl);
u32 func_020ce5ac(UnkDL_0200f828 *dl);
void func_020d752c(void *addr, u32 size);

static inline void SetU(u32 *out, u32 v) {
    *out = v;
}

#pragma thumb on
UnkStruct_0200f828 *func_0200f828(UnkStruct_0200f828 *self) {
    UnkHash h;
    s32 none;
    s32 x;
    s32 y;
    s32 m1;
    s32 one;

    self->b4 = 1;
    self->f8 = -1;
    self->hc = -1;
    self->vtbl = data_02103f84;
    self->be = 0;
    self->f24 = 0x1000;
    self->bf = 1;
    self->f10 = 0;
    self->f14 = 0;
    self->f18 = 0;
    self->h1c = 0;
    self->f20 = 0;
    if (data_02114630.f4 == NULL) {
        if (!(data_0211465c & 1)) {
            data_02103f64 = 8 << data_02103f6c;
            data_0211465c |= 1;
        }
        if (!(data_02114658 & 1)) {
            data_02103f60 = 8 << data_02103f68;
            data_02114658 |= 1;
        }
        SetU((u32 *)&none, -1);
        h.v = func_0203b000(&h, data_02103fe0);
        data_02114630.f4 = func_0203a4d0(h, data_02103fe8, 6, 0, none);
        func_0203a870(data_02114630.f4, 0, 0);
        data_02114630.f0 = func_02038338(0x200);
        func_020ce59c(&data_02114630.dl, data_02114630.f0, 0x200);
        func_020ce75c(&data_02114630.dl, 6, 1, data_02103f6c, data_02103f68, 0, 0, 0, data_02114630.f4->f18);
        func_020ce7ac(&data_02114630.dl, data_02114630.f4->f1c, 6);
        func_020ce7d4(&data_02114630.dl, 1);
        func_020ce6b8(&data_02114630.dl, 0, 0);
        m1 = -0x1000;
        func_020ce6e4(&data_02114630.dl, m1, m1, 0);
        x = data_02103f64 << 12;
        func_020ce6b8(&data_02114630.dl, x, 0);
        one = 0x1000;
        func_020ce714(&data_02114630.dl, one, m1);
        y = data_02103f60 << 12;
        func_020ce6b8(&data_02114630.dl, x, y);
        func_020ce714(&data_02114630.dl, one, one);
        func_020ce6b8(&data_02114630.dl, 0, y);
        func_020ce714(&data_02114630.dl, m1, one);
        func_020ce7ec(&data_02114630.dl);
        data_02114630.f8 = func_020ce5ac(&data_02114630.dl);
        func_020d752c(data_02114630.dl.f8, data_02114630.f8);
    }
    return self;
}
#pragma thumb reset
