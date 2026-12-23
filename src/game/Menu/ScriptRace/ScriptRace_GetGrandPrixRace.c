#include <nitro/types.h>
#include "w13/rand.h"
#pragma thumb on
typedef struct { u32 a; u32 b; } UnkVar_0204d1f8;
typedef struct { u8 pad[0x14]; UnkVar_0204d1f8 f14; } UnkMsg_0204d1f8;
extern UnkG_w13 *gGameData;
void ScriptVariant_Assign(UnkVar_0204d1f8 *, UnkVar_0204d1f8 *);
void ScriptVariant_dtor(UnkVar_0204d1f8 *);
void ScriptRace_GetGrandPrixRace(void *o, UnkMsg_0204d1f8 *m) {
    UnkVar_0204d1f8 t;
    t.a = gGameData->fae0;
    t.b = 2;
    ScriptVariant_Assign(&m->f14, &t);
    ScriptVariant_dtor(&t);
}
#pragma thumb reset
