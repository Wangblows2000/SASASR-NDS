#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
extern u32 sJumpLauncherTypeHashGuard;
extern UnkHash sJumpLauncherTypeHash;
extern char data_02104344[];
u32 NameHash_FromString(UnkHash *h, const char *s);

#pragma thumb on
void JumpLauncher_GetTypeHash(UnkHash *out) {
    if (!(sJumpLauncherTypeHashGuard & 1)) {
        sJumpLauncherTypeHash.v = NameHash_FromString(&sJumpLauncherTypeHash, data_02104344);
        sJumpLauncherTypeHashGuard |= 1;
    }
    *out = sJumpLauncherTypeHash;
}
#pragma thumb reset
