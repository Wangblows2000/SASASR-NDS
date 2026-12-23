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

extern u32 sPickupTypeHashGuard;
extern UnkHash sPickupTypeHash;
extern char data_021047c8[];
extern void *data_027e0060;
u32 NameHash_FromString(UnkHash *, const char *);
UnkStruct_02036920_obj *EntityManager_FindFirstByType(void *, u32);
UnkStruct_02036920_obj *EntityManager_FindNextByType(void *, UnkStruct_02036920_obj *);

#define ABS_(x) ((x) < 0 ? -(x) : (x))
#define MAX_(a, b) ((a) >= (b) ? (a) : (b))

#pragma thumb on
static inline UnkHash getHash(void) {
    if (!(sPickupTypeHashGuard & 1)) {
        sPickupTypeHash.v = NameHash_FromString(&sPickupTypeHash, data_021047c8);
        sPickupTypeHashGuard |= 1;
    }
    return sPickupTypeHash;
}

static inline fx32 Dist_(const fx32 *a, const fx32 *b) {
    fx32 dx = ABS_(a[0] - b[0]);
    fx32 dy = ABS_(a[1] - b[1]);
    fx32 dz = ABS_(a[2] - b[2]);
    return MAX_(dx, MAX_(dy, dz));
}

BOOL TutorialStep_HasPickup(UnkStruct_02036920 *o) {
    UnkStruct_02036920_obj *r;
    r = EntityManager_FindFirstByType(data_027e0060, getHash().v);
    if (r != NULL) {
        while (r != NULL) {
            fx32 d = Dist_(&o->x, &r->x);
            if (r->f40->f4 == 0 && d > 0x64000) {
                r->f40->f4 = 1;
            }
            r = EntityManager_FindNextByType(data_027e0060, r);
        }
    }
    if (o->f938 != 0) return TRUE;
    return FALSE;
}
#pragma thumb reset
