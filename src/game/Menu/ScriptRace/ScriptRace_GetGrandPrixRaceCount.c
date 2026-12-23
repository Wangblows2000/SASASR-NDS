#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
typedef struct { u32 a; u32 b; } UnkVar_0204d1c8;
typedef struct { u8 pad[0x14]; UnkVar_0204d1c8 f14; } UnkMsg_0204d1c8;
extern UnkG_w13 *gGameData;
void ScriptVariant_Assign(UnkVar_0204d1c8 *, UnkVar_0204d1c8 *);
void ScriptVariant_dtor(UnkVar_0204d1c8 *);
void ScriptRace_GetGrandPrixRaceCount(void *o, UnkMsg_0204d1c8 *m) {
    UnkVar_0204d1c8 t;
    t.a = gGameData->fadc;
    t.b = 2;
    ScriptVariant_Assign(&m->f14, &t);
    ScriptVariant_dtor(&t);
}
#pragma thumb reset
