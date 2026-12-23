#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

typedef struct { u32 v; } H5274;
typedef struct { H5274 h; s32 type; } V5274;
typedef struct { u32 a, b; } P5274;
typedef struct { P5274 key; u32 f8; } Val5274;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 *f8;
    Val5274 *val;
    s32 mode;
    u8 f14[4];
} UnkArg_02055274;
typedef struct {
    u32 f0;
    u8 pad4[0x38];
    u8 f3c;
    UnkVar_w15 f40;
} UnkTgt_02055274;
typedef struct {
    u32 *f0;
    UnkTgt_02055274 *f4;
} UnkSub_02055274;
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    UnkSub_02055274 *f28;
} UnkObj_02055274;

void ScriptValue_AddRef(H5274 h, s32 b);
BOOL ScriptManager_PostMessage(u32 a, u64 b, void *v, u32 e);

void Script_SendMessageAndWait(UnkObj_02055274 *p0, UnkArg_02055274 *p1) {
    UnkTgt_02055274 *o = p0->f28->f4;
    if (p1->f4) {
        V5274 t;
        H5274 h;
        u8 type = p1->f8[2];
        h.v = p1->val->f8;
        t.h = h;
        t.type = type;
        ScriptValue_AddRef(h, type);
        ScriptManager_PostMessage(o->f0, *(u64 *)&p1->val->key, &t, 1);
        ScriptVariant_dtor((UnkVar_w15 *)&t);
        p0->f24 = 2;
        return;
    }
    if (o->f3c) {
        o->f3c = 0;
        ScriptVariant_Assign(p1->f14, &o->f40);
        return;
    }
    p0->f24 = 2;
}

#pragma thumb reset
