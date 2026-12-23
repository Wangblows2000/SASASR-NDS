#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

typedef struct { u32 v; } H52e0;
typedef struct { H52e0 h; s32 type; } V52e0;
typedef struct {
    u8 pad0[8];
    u8 *f8;
    u32 *val;
} UnkArg_020552e0;
typedef struct {
    u8 pad0[0x24];
    s32 f24;
} UnkObj_020552e0;

void ScriptValue_AddRef(H52e0 h, s32 b);
BOOL ScriptManager_Reply(u32 key, void *v);

void Script_ReplyMessage(UnkObj_020552e0 *p0, UnkArg_020552e0 *p1) {
    V52e0 t;
    BOOL ok;
    H52e0 h;
    u8 type = p1->f8[1];
    h.v = p1->val[1];
    t.h = h;
    t.type = type;
    ScriptValue_AddRef(h, type);
    ok = ScriptManager_Reply(p1->val[0], &t) == 0;
    ScriptVariant_dtor((UnkVar_w15 *)&t);
    if (ok) {
        p0->f24 = 2;
    }
}

#pragma thumb reset
