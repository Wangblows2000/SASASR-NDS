#include <nitro/types.h>

typedef struct {
    s32 a;
    s32 b;
} UnkStr_0204fc90;

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_0204fc90;

extern void *gFrontEnd;
extern u8 kScriptNil[];
BOOL FrontEnd_GetEvents(void *, UnkStr_0204fc90 *);
void ScriptVariant_Assign(void *, void *);
void ScriptVariant_SetInt(void *, s32);
void ScriptVariant_dtor(UnkStr_0204fc90 *);

#pragma thumb on
void ScriptNet_GetEvents(u8 *a, UnkReq_0204fc90 *o)
{
    UnkStr_0204fc90 s;
    s.a = 0;
    s.b = 0;
    if (FrontEnd_GetEvents(gFrontEnd, &s)) {
        ScriptVariant_Assign(o->f14, &s);
    } else if (o->f10 > 0 && *o->fc == 1) {
        *(s32 *)(a + 0x24) = 2;
        ScriptVariant_SetInt(o->f14, 0);
    } else {
        ScriptVariant_Assign(o->f14, kScriptNil);
    }
    ScriptVariant_dtor(&s);
}
#pragma thumb reset
