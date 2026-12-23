#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

typedef struct UnkArg_02055368 {
    u8 pad0[0xc];
    s32 *val;      /* 0x0c */
    s32 count;     /* 0x10 */
    u8 f14[4];     /* 0x14 */
} UnkArg_02055368;

typedef struct UnkItem_02055368 {
    s32 f0;
} UnkItem_02055368;

typedef struct UnkSub_02055368 {
    u8 pad0[4];
    UnkItem_02055368 *item; /* 0x04 */
} UnkSub_02055368;

typedef struct UnkObj_02055368 {
    u8 pad0[0x24];
    s32 state;     /* 0x24 */
    UnkSub_02055368 *sub; /* 0x28 */
} UnkObj_02055368;

extern UnkVar_w15 kScriptNil;
BOOL ScriptManager_GetMessages(u32 key, UnkVar_w15 *v);
void ScriptVariant_SetInt(void *p, s32 v);

void Script_ReceiveMessages(UnkObj_02055368 *o, UnkArg_02055368 *p1) {
    UnkVar_w15 t;
    t.a = 0;
    t.b = 0;
    if (ScriptManager_GetMessages(o->sub->item->f0, &t)) {
        ScriptVariant_Assign(p1->f14, &t);
    } else if (p1->count > 0 && p1->val[0] == 1) {
        o->state = 2;
        ScriptVariant_SetInt(p1->f14, 0);
    } else {
        ScriptVariant_Assign(p1->f14, &kScriptNil);
    }
    ScriptVariant_dtor(&t);
}

#pragma thumb reset
