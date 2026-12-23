#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkHash_02021298;

extern u32 sMissionEndMarkerTypeHashGuard;
extern UnkHash_02021298 sMissionEndMarkerTypeHash;
extern char data_021046f8[];
extern void *data_027e0060;
extern u8 *gGameData;
u32 NameHash_FromString(UnkHash_02021298 *, const char *);
u8 *EntityManager_FindFirstByType(void *, u32);

static inline UnkHash_02021298 GetHash_02021298(void) {
    if (!(sMissionEndMarkerTypeHashGuard & 1)) {
        sMissionEndMarkerTypeHash.v = NameHash_FromString(&sMissionEndMarkerTypeHash, data_021046f8);
        sMissionEndMarkerTypeHashGuard |= 1;
    }
    return sMissionEndMarkerTypeHash;
}

void MissionMode_Start(void) {
    u8 *r;
    UnkHash_02021298 h = GetHash_02021298();
    r = EntityManager_FindFirstByType(data_027e0060, h.v);
    if (r != NULL) {
        *(u32 *)(gGameData + 0xbe4) = *(u32 *)(r + 0x68);
    }
}

#pragma thumb reset
