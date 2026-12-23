#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
typedef struct { u32 f0; } UnkArgs_0204d150;
typedef struct { u8 pad[0xc]; UnkArgs_0204d150 *fc; } UnkMsg_0204d150;
extern UnkG_w13 *gGameData;
void ScriptRace_SetLocalRacer(void *o, UnkMsg_0204d150 *m) {
    u8 v = m->fc->f0;
    gGameData->n = 1;
    gGameData->flags[0] = 0;
    gGameData->vals[0] = v;
}
#pragma thumb reset
