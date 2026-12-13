#include <nitro/types.h>

typedef struct { u32 v; } UnkHash;
typedef struct { u8 pad0[4]; u8 f4; } UnkStruct_02036920_sub;
typedef struct {
    u8 pad0[4];
    fx32 x, y, z;
    u8 pad10[0x40 - 0x10];
    UnkStruct_02036920_sub *f40;
} UnkStruct_02036920_obj;
typedef struct {
    u8 pad0[4];
    fx32 x, y, z;
    u8 pad10[0x938 - 0x10];
    s32 f938;
} UnkStruct_02036920;

extern u32 data_02114cf0;
extern UnkHash data_02114cf4;
extern char data_021047c8[];
extern void *data_027e0060;
u32 func_0203b000(UnkHash *, const char *);
UnkStruct_02036920_obj *func_0200f718(void *, u32);
UnkStruct_02036920_obj *func_0200f778(void *, UnkStruct_02036920_obj *);

#define ABS_(x) ((x) < 0 ? -(x) : (x))
#define MAX_(a, b) ((a) >= (b) ? (a) : (b))

#pragma thumb on
static inline UnkHash getHash(void) {
    if (!(data_02114cf0 & 1)) {
        data_02114cf4.v = func_0203b000(&data_02114cf4, data_021047c8);
        data_02114cf0 |= 1;
    }
    return data_02114cf4;
}

static inline fx32 Dist_(const fx32 *a, const fx32 *b) {
    fx32 dx = ABS_(a[0] - b[0]);
    fx32 dy = ABS_(a[1] - b[1]);
    fx32 dz = ABS_(a[2] - b[2]);
    return MAX_(dx, MAX_(dy, dz));
}

BOOL func_02036920(UnkStruct_02036920 *o) {
    UnkStruct_02036920_obj *r;
    r = func_0200f718(data_027e0060, getHash().v);
    if (r != NULL) {
        while (r != NULL) {
            fx32 d = Dist_(&o->x, &r->x);
            if (r->f40->f4 == 0 && d > 0x64000) {
                r->f40->f4 = 1;
            }
            r = func_0200f778(data_027e0060, r);
        }
    }
    if (o->f938 != 0) return TRUE;
    return FALSE;
}
#pragma thumb reset
