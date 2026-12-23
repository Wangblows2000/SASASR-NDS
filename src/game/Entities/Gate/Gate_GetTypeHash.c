#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
extern u32 sGateTypeHashGuard;
extern UnkHash sGateTypeHash;
extern char data_02104218[];
u32 NameHash_FromString(UnkHash *h, const char *s);

#pragma thumb on
void Gate_GetTypeHash(UnkHash *out) {
    if (!(sGateTypeHashGuard & 1)) {
        sGateTypeHash.v = NameHash_FromString(&sGateTypeHash, data_02104218);
        sGateTypeHashGuard |= 1;
    }
    *out = sGateTypeHash;
}
#pragma thumb reset
