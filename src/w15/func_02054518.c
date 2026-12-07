#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

typedef struct { u8 pad[0x2c]; s32 f2c; } UnkObj_02054518;
BOOL func_020544a4(UnkObj_02054518 *o, UnkVar_w15 *t, s32 id, void *args);

BOOL func_02054518(UnkObj_02054518 *o, s32 a) {
    s32 c = o->f2c;
    if (c == 0) {
        struct { UnkObj_02054518 *o; s32 a; } args;
        UnkVar_w15 t;
        args.a = a;
        t.a = 0;
        t.b = 0;
        args.o = o;
        if (func_020544a4(o, &t, 2, &args)) {
            func_0206c784(&t);
            return TRUE;
        }
        o->f2c = t.a;
        func_0206c784(&t);
    } else if (c != -1) {
        o->f2c = c - 1;
    }
    return FALSE;
}

#pragma thumb reset
