// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;

extern u32 sCollectibleTypeHashGuard;
extern UnkHash sCollectibleTypeHash;
extern char data_02103dcc[];

u32 NameHash_FromString(UnkHash *h, const char *s);

void Collectible_GetTypeHash(UnkHash *out) {
    if (!(sCollectibleTypeHashGuard & 1)) {
        sCollectibleTypeHash.v = NameHash_FromString(&sCollectibleTypeHash, data_02103dcc);
        sCollectibleTypeHashGuard |= 1;
    }
    *out = sCollectibleTypeHash;
}

#pragma thumb reset
