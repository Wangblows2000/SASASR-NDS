#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; } UnkArgs_0204d180;
typedef struct { u8 pad[0xc]; UnkArgs_0204d180 *fc; } UnkMsg_0204d180;
extern UnkG_w13 *gGameData;
void ScriptRace_AddRacer(void *o, UnkMsg_0204d180 *m) {
    UnkArgs_0204d180 *a;
    u8 b;
    u32 c;
    s32 n;
    a = m->fc;
    b = a->f4;
    c = a->f8;
    n = gGameData->n;
    gGameData->flags[n] = a->f0;
    gGameData->extra[n] = b;
    gGameData->vals[n] = c;
    gGameData->n++;
}
#pragma thumb reset
