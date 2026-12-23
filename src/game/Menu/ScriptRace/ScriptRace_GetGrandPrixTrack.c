#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 a; u32 b; } UnkVar_0204d2ac;
typedef struct { u8 pad[0xacc]; u32 arr[4]; } UnkG_0204d2ac;
typedef struct { s32 f0; } UnkArgs_0204d2ac;
typedef struct { u8 pad[0xc]; UnkArgs_0204d2ac *fc; u32 f10; UnkVar_0204d2ac f14; } UnkMsg_0204d2ac;
extern UnkG_0204d2ac *gGameData;
void ScriptVariant_Assign(UnkVar_0204d2ac *, UnkVar_0204d2ac *);
void ScriptVariant_dtor(UnkVar_0204d2ac *);
void ScriptRace_GetGrandPrixTrack(void *o, UnkMsg_0204d2ac *m) {
    UnkVar_0204d2ac t;
    t.a = gGameData->arr[m->fc->f0];
    t.b = 2;
    ScriptVariant_Assign(&m->f14, &t);
    ScriptVariant_dtor(&t);
}
#pragma thumb reset
