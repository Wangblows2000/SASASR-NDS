#include <nitro/types.h>
#include "game/Menu/ScriptSystem.h"
#include "engine/Script/ScriptVm.h"
#include "game/Menu/ScriptManager.h"

typedef struct H5320 H5320;

struct H5320 { u32 v; };

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_SendMessage(UnkObj_02055320 *p0, UnkArg_02055320 *p1) {
    ScriptVariant t;
    H5320 h;
    u32 *o = p0->f28->f4;
    u8 type = p1->f8[2];
    BOOL ok;
    h.v = p1->val->f8;
    (*(H5320 *)&t.value) = h;
    t.type = type;
    ((void (*)(H5320, s32))ScriptValue_AddRef)(h, type);
    ok = FALSE;
    if (((BOOL (*)(u32, u64, void *, u32))ScriptManager_PostMessage)(*o, *(u64 *)&p1->val->key, &t, 0) == 0) {
        ok = TRUE;
    }
    ScriptVariant_SetInt(p1->f14, ok);
    ScriptVariant_dtor((s32)&t);
}

#pragma thumb reset
