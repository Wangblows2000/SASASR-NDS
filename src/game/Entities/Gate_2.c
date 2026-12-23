#include <nitro/types.h>
#include "game/Entities/Gate.h"
#include "engine/Core/NameHash.h"

#pragma thumb on

void Gate_Update(void) {
}

void Gate_GetTypeHash(NameHash *out) {
    if (!(sGateTypeHashGuard & 1)) {
        sGateTypeHash.hash = NameHash_FromString(&sGateTypeHash, data_02104218);
        sGateTypeHashGuard |= 1;
    }
    *out = sGateTypeHash;
}
#pragma thumb reset

