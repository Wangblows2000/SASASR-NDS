#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
extern u32 sDirectionalLightTypeHashGuard;
extern UnkHash sDirectionalLightTypeHash;
extern char data_0210449c[];
u32 NameHash_FromString(UnkHash *h, const char *s);

#pragma thumb on
void DirectionalLight_GetTypeHash(UnkHash *out) {
    if (!(sDirectionalLightTypeHashGuard & 1)) {
        sDirectionalLightTypeHash.v = NameHash_FromString(&sDirectionalLightTypeHash, data_0210449c);
        sDirectionalLightTypeHashGuard |= 1;
    }
    *out = sDirectionalLightTypeHash;
}
#pragma thumb reset
