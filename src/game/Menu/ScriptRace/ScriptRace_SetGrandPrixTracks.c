#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 a; u32 b; } UnkVar_0204d254;
typedef struct { u32 arr[4]; s32 n; } UnkSub_0204d254;
typedef struct { u8 pad[0xacc]; UnkSub_0204d254 sub; } UnkG_0204d254;
typedef struct { u32 f0; } UnkArgs_0204d254;
typedef struct { u8 pad[8]; u8 *f8; UnkArgs_0204d254 *fc; } UnkMsg_0204d254;
extern UnkG_0204d254 *gGameData;
extern u8 gScriptArrayType[];
void ScriptValue_AddRef(u32, u32);
void *ScriptArrayType_GetAt(void *, UnkVar_0204d254 *, s32);
u32 ScriptVariant_ToInt(void *);
void ScriptVariant_dtor(UnkVar_0204d254 *);
static inline void VarInit_0204d254(UnkVar_0204d254 *t, u32 a, u8 b) {
    t->a = a;
    t->b = b;
    ScriptValue_AddRef(a, b);
}
void ScriptRace_SetGrandPrixTracks(void *o, UnkMsg_0204d254 *m) {
    s32 i;
    UnkSub_0204d254 *s;
    u32 x;
    UnkVar_0204d254 t;
    s32 y;
    s = &gGameData->sub;
    for (i = 0; i < s->n; i++) {
        VarInit_0204d254(&t, m->fc->f0, *m->f8);
        x = ScriptVariant_ToInt(ScriptArrayType_GetAt(gScriptArrayType, &t, *(s32 *)&y = i));
        ScriptVariant_dtor(&t);
        s->arr[i] = x;
    }
}
#pragma thumb reset
