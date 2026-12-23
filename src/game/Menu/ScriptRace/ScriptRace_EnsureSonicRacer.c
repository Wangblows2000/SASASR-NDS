#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
extern UnkG_w13 *gGameData;
extern UnkRand_w13 gRandom;
void ScriptRace_EnsureSonicRacer(void) {
    UnkG_w13 *g = gGameData;
    s32 i;
    if (g->n == 6) {
        for (i = 0; i < 6; i++) {
            if (g->vals[i] == 0) {
                return;
            }
        }
        i = Rand32_w13(&gRandom, 5) + 1;
        g->vals[i] = 0;
    }
}
#pragma thumb reset
