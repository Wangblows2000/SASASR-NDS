#include <nitro/types.h>

typedef struct { fx32 m[9]; } Mtx33_02027104;

typedef struct {
    u8 pad0[0xd0];
    s32 fd0;
    u8 padd4[0xe0 - 0xd4];
    fx32 fe0;
    u8 pade4[0xec - 0xe4];
    s32 fec;
    s32 ff0;
    u8 padf4[0x1d8 - 0xf4];
    s32 f1d8;
    u8 pad1dc[0x1ec - 0x1dc];
    s32 f1ec;
} UnkStruct_02105d50;

typedef struct {
    u8 pad0[0x114];
    s32 f114;
} UnkStruct_02027104_sub;

typedef struct {
    u8 pad0[0x10];
    Mtx33_02027104 f10;
    u8 pad34[0xf0 - 0x34];
    u8 ff0[0xc];
    u8 padfc[0x120 - 0xfc];
    u8 f120;
    u8 pad121[0x764 - 0x121];
    UnkStruct_02027104_sub *f764;
    u8 pad768[0x838 - 0x768];
    s32 f838;
    u8 pad83c[0x85a - 0x83c];
    u8 f85a;
    u8 pad85b[0x8c8 - 0x85b];
    s32 f8c8;
    s32 f8cc;
    u8 pad8d0[0x8e4 - 0x8d0];
    s32 f8e4;
    u8 pad8e8[0x8ec - 0x8e8];
    s32 f8ec;
} UnkStruct_02027104;

extern UnkStruct_02105d50 data_02105d50;
extern s16 data_020fe5b8[];

fx32 func_020ce1a4(fx32 a, fx32 b);
void func_020cc738(Mtx33_02027104 *out, const void *axis, fx32 s, fx32 c);
void func_01ffeb98(const Mtx33_02027104 *a, const Mtx33_02027104 *b, Mtx33_02027104 *ab);

static inline BOOL IsOk_02027104(UnkStruct_02027104_sub *p)
{
    BOOL ok = TRUE;
    if (p->f114 != 0 && p->f114 != 3)
        ok = FALSE;
    return ok;
}

void func_02027104(UnkStruct_02027104 *self)
{
    s32 v;
    s32 a;
    u16 idx;
    Mtx33_02027104 mtx;

    if (self->f120 == 0 || self->f838 == 3 || !IsOk_02027104(self->f764)) {
        v = 0;
    } else if (self->f85a) {
        v = self->f8cc * data_02105d50.ff0;
    } else {
        v = self->f8c8 * data_02105d50.fec;
    }
    self->f8ec = func_020ce1a4(self->f8ec, 0xecd);
    self->f8ec += func_020ce1a4(v, data_02105d50.fe0);
    if (data_02105d50.f1ec == v) {
        s32 *p = &self->f8ec;
        if (self->f8ec < data_02105d50.fd0) {
            a = -self->f8ec;
            p = &a;
        }
        if (*p < data_02105d50.f1d8)
            self->f8ec = 0;
    }
    if (self->f8ec != 0) {
        idx = (u16)(((s64)self->f8ec * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
        func_020cc738(&mtx, self->ff0, data_020fe5b8[(idx >> 4) * 2], data_020fe5b8[(idx >> 4) * 2 + 1]);
        func_01ffeb98(&self->f10, &mtx, &self->f10);
    }
    self->f8e4 = 0;
}
