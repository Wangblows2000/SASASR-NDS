#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

typedef struct { u8 pad[0x2c]; s32 f2c; } UnkObj_020544ec;
s32 ScriptThread_CallMain(UnkObj_020544ec *o, UnkVar_w15 *t, s32 id, void *args);

s32 ScriptThread_Start(UnkObj_020544ec *o, s32 a) {
    struct { UnkObj_020544ec *o; s32 a; } args;
    UnkVar_w15 t;
    s32 r;
    args.a = a;
    args.o = o;
    o->f2c = 0;
    t.a = 0;
    t.b = 0;
    r = ScriptThread_CallMain(o, &t, 7, &args);
    ScriptVariant_dtor(&t);
    return r;
}

#pragma thumb reset
