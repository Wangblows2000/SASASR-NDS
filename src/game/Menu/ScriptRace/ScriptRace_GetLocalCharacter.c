#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
typedef struct { u8 pad[0x14]; u8 f14[8]; } UnkMsg_0204d9c8;
extern UnkG_w13 *gGameData;
void ScriptVariant_SetInt(void *, u32);
void ScriptRace_GetLocalCharacter(void *o, UnkMsg_0204d9c8 *m) {
    UnkG_w13 *g = gGameData;
    u32 *fl = g->flags;
    u32 i;
    for (i = 0; i < 8; i++) {
        if (fl[i] == 0) {
            ScriptVariant_SetInt(m->f14, g->vals[i]);
            return;
        }
    }
}
#pragma thumb reset
