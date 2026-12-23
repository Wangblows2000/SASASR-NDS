// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;

extern u32 sBoostPadTypeHashGuard;
extern UnkHash sBoostPadTypeHash;
extern char data_02103d3c[];

u32 NameHash_FromString(UnkHash *h, const char *s);

void BoostPad_GetTypeHash(UnkHash *out) {
    if (!(sBoostPadTypeHashGuard & 1)) {
        sBoostPadTypeHash.v = NameHash_FromString(&sBoostPadTypeHash, data_02103d3c);
        sBoostPadTypeHashGuard |= 1;
    }
    *out = sBoostPadTypeHash;
}

#pragma thumb reset
