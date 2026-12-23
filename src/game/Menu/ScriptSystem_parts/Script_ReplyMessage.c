#include <nitro/types.h>
#include "game/Menu/ScriptSystem.h"
#include "engine/Script/ScriptVm.h"
#include "game/Menu/ScriptManager.h"

typedef struct H52e0 H52e0;

struct H52e0 { u32 v; };

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_ReplyMessage(UnkObj_020552e0 *p0, UnkArg_020552e0 *p1) {
    ScriptVariant t;
    BOOL ok;
    H52e0 h;
    u8 type = p1->f8[1];
    h.v = p1->val[1];
    (*(H52e0 *)&t.value) = h;
    t.type = type;
    ((void (*)(H52e0, s32))ScriptValue_AddRef)(h, type);
    ok = ScriptManager_Reply(p1->val[0], &t) == 0;
    ScriptVariant_dtor((s32)&t);
    if (ok) {
        p0->f24 = 2;
    }
}

#pragma thumb reset
