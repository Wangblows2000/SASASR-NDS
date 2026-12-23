// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;

extern u32 sDebrisTypeHashGuard;
extern UnkHash sDebrisTypeHash;
extern char data_02103e70[];

u32 NameHash_FromString(UnkHash *h, const char *s);

void Debris_GetTypeHash(UnkHash *out) {
    if (!(sDebrisTypeHashGuard & 1)) {
        sDebrisTypeHash.v = NameHash_FromString(&sDebrisTypeHash, data_02103e70);
        sDebrisTypeHashGuard |= 1;
    }
    *out = sDebrisTypeHash;
}

#pragma thumb reset
