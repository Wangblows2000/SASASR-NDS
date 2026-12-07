#include <nitro/types.h>

typedef struct { u8 pad0[4]; s32 f4; } UnkInfo_0202f828;
typedef struct { u8 pad0[0xc]; UnkInfo_0202f828 *fc; } UnkTrk_0202f828;

typedef struct {
    u8 pad0[8];
    UnkTrk_0202f828 *f8;
    u8 padc[0x14 - 0xc];
    fx32 f14;
    u8 pad18[0x38 - 0x18];
    void *f38;
    u8 pad3c[0x64 - 0x3c];
    u8 f64;
} UnkPl_0202f828;

typedef struct {
    u8 pad0[0x10];
    UnkPl_0202f828 *f10;
} UnkRes_0202f828;

typedef struct {
    u8 pad0[0x40];
    UnkRes_0202f828 *f40;
    u8 pad44[0xc4c - 0x44];
    UnkRes_0202f828 *fc4c;
    u8 fc50;
} UnkOwner_0202f828;

typedef struct {
    u8 pad0[0x9c];
    void *f9c;
    u8 pada0[0x100 - 0xa0];
    UnkOwner_0202f828 *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
} UnkStruct_0202f828;

typedef struct { s32 f0; fx32 f4; } UnkGlob_0202f828;
extern UnkGlob_0202f828 data_021067c0;

fx32 func_020ce1a4(fx32 a, fx32 b);

#pragma thumb on
static inline UnkRes_0202f828 *res_0202f828(UnkOwner_0202f828 *w)
{
    if (w->fc50 != 0) {
        return w->fc4c;
    }
    return w->f40;
}

BOOL func_0202f828(UnkStruct_0202f828 *o)
{
    UnkPl_0202f828 *p;
    BOOL busy;
    if (o->f114 != 0) {
        return TRUE;
    }
    if (o->f108 != 0x13) {
        return TRUE;
    }
    p = res_0202f828(o->f100)->f10;
    if (p->f64 != 0 && p->f38 == o->f9c) {
        return FALSE;
    }
    busy = FALSE;
    if (p->f8 == o->f9c) {
        if (func_020ce1a4(p->f8->fc->f4 << 12, data_021067c0.f4) > p->f14) {
            busy = TRUE;
        }
    }
    return !busy;
}
#pragma thumb reset
