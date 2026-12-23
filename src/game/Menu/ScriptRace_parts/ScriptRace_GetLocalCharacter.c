#include <nitro/types.h>
#include "base.h"

typedef struct UnkG_w13 UnkG_w13;
typedef struct UnkMsg_0204d9c8 UnkMsg_0204d9c8;

struct UnkG_w13 {
    u8 pad[0xadc];
    u32 fadc;
    u32 fae0;
    u8 padae4[0x28];
    s32 n;
    u8 padb10[0x14];
    u32 flags[8];
    u32 vals[8];
    u32 extra[8];
};

struct UnkMsg_0204d9c8 { u8 pad[0x14]; u8 f14[8]; };

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

#pragma thumb on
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
