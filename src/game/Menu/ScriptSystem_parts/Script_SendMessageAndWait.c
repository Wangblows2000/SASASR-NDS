#include <nitro/types.h>
#include "game/Menu/ScriptSystem.h"
#include "engine/Script/ScriptVm.h"
#include "game/Menu/ScriptManager.h"

typedef struct H5274 H5274;

struct H5274 { u32 v; };

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_SendMessageAndWait(UnkObj_02055274 *p0, UnkArg_02055274 *p1) {
    ScriptSlot *o = p0->f28->f4;
    if (p1->f4) {
        ScriptVariant t;
        H5274 h;
        u8 type = p1->f8[2];
        h.v = p1->val->f8;
        (*(H5274 *)&t.value) = h;
        t.type = type;
        ((void (*)(H5274, s32))ScriptValue_AddRef)(h, type);
        ((BOOL (*)(u32, u64, void *, u32))ScriptManager_PostMessage)(o->key, *(u64 *)&p1->val->key, &t, 1);
        ScriptVariant_dtor((s32)&t);
        p0->f24 = 2;
        return;
    }
    if (o->hasReply) {
        o->hasReply = 0;
        ScriptVariant_Assign(p1->f14, (u8 *)&o->reply);
        return;
    }
    p0->f24 = 2;
}

#pragma thumb reset
