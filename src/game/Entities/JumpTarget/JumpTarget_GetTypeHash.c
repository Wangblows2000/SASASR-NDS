#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
extern u32 sJumpTargetTypeHashGuard;
extern UnkHash sJumpTargetTypeHash;
extern char data_02104398[];
u32 NameHash_FromString(UnkHash *h, const char *s);

#pragma thumb on
void JumpTarget_GetTypeHash(UnkHash *out) {
    if (!(sJumpTargetTypeHashGuard & 1)) {
        sJumpTargetTypeHash.v = NameHash_FromString(&sJumpTargetTypeHash, data_02104398);
        sJumpTargetTypeHashGuard |= 1;
    }
    *out = sJumpTargetTypeHash;
}
#pragma thumb reset
