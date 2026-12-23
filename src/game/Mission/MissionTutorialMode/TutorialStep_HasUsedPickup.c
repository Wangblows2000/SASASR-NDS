#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_020369c8;
typedef struct { u8 pad0[4]; u8 f4; } UnkSub_020369c8;
typedef struct {
    u8 pad0[0x40];
    UnkSub_020369c8 *f40;
} UnkObj_020369c8;
typedef struct {
    u8 pad0[0x938];
    s32 f938;
} UnkStruct_020369c8;

extern u32 sPickupTypeHashGuard;
extern UnkHash_020369c8 sPickupTypeHash;
extern char data_021047c8[];
extern void *data_027e0060;
u32 NameHash_FromString(UnkHash_020369c8 *, const char *);
UnkObj_020369c8 *EntityManager_FindFirstByType(void *, u32);
UnkObj_020369c8 *EntityManager_FindNextByType(void *, UnkObj_020369c8 *);

#pragma thumb on
static inline UnkHash_020369c8 getHash_020369c8(void) {
    if (!(sPickupTypeHashGuard & 1)) {
        sPickupTypeHash.v = NameHash_FromString(&sPickupTypeHash, data_021047c8);
        sPickupTypeHashGuard |= 1;
    }
    return sPickupTypeHash;
}

BOOL TutorialStep_HasUsedPickup(UnkStruct_020369c8 *o) {
    UnkObj_020369c8 *r;
    r = EntityManager_FindFirstByType(data_027e0060, getHash_020369c8().v);
    if (r != NULL) {
        while (r != NULL) {
            if (r->f40->f4 == 0) {
                r->f40->f4 = 1;
            }
            r = EntityManager_FindNextByType(data_027e0060, r);
        }
    }
    if (o->f938 == 0) return TRUE;
    return FALSE;
}
#pragma thumb reset
