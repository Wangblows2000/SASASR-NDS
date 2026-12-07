#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

typedef struct { u8 pad[0x2c]; s32 f2c; } UnkObj_020544ec;
s32 func_02054498(UnkObj_020544ec *o, UnkVar_w15 *t, s32 id, void *args);

s32 func_020544ec(UnkObj_020544ec *o, s32 a) {
    struct { UnkObj_020544ec *o; s32 a; } args;
    UnkVar_w15 t;
    s32 r;
    args.a = a;
    args.o = o;
    o->f2c = 0;
    t.a = 0;
    t.b = 0;
    r = func_02054498(o, &t, 7, &args);
    func_0206c784(&t);
    return r;
}

#pragma thumb reset
