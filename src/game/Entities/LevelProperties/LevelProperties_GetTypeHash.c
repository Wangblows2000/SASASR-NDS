#include <w5/param.h>
extern u32 sLevelPropertiesTypeHashGuard;
extern UnkHash sLevelPropertiesTypeHash;
extern char data_021043e8[];
u32 NameHash_FromString(UnkHash *h, const char *s);

#pragma thumb on
void LevelProperties_GetTypeHash(UnkHash *out) {
    if (!(sLevelPropertiesTypeHashGuard & 1)) {
        sLevelPropertiesTypeHash.v = NameHash_FromString(&sLevelPropertiesTypeHash, data_021043e8);
        sLevelPropertiesTypeHashGuard |= 1;
    }
    *out = sLevelPropertiesTypeHash;
}
#pragma thumb reset
