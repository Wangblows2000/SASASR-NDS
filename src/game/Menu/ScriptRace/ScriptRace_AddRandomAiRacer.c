#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
extern UnkG_w13 *gGameData;
extern UnkRand_w13 gRandom;
void ScriptRace_AddRandomAiRacer(void) {
    u32 buf[20];
    UnkG_w13 *g;
    s32 cnt;
    s32 v;
    BOOL ok;
    s32 i;
    u32 r;
    s32 n;
    g = gGameData;
    cnt = 0;
    for (v = 0; v < 20; v++) {
        ok = TRUE;
        for (i = 0; i < g->n; i++) {
            if (v == g->vals[i]) {
                ok = FALSE;
                break;
            }
        }
        if (ok) {
            buf[cnt] = v;
            cnt++;
        }
    }
    r = Rand32_w13(&gRandom, cnt);
    n = gGameData->n;
    gGameData->flags[n] = 1;
    gGameData->vals[n] = buf[r];
    gGameData->n++;
}
#pragma thumb reset
