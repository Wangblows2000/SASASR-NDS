#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

typedef struct { u8 pad[0x2c]; s32 f2c; } UnkObj_02054518;
BOOL ScriptThread_Resume(UnkObj_02054518 *o, UnkVar_w15 *t, s32 id, void *args);

BOOL ScriptThread_Update(UnkObj_02054518 *o, s32 a) {
    s32 c = o->f2c;
    if (c == 0) {
        struct { UnkObj_02054518 *o; s32 a; } args;
        UnkVar_w15 t;
        args.a = a;
        t.a = 0;
        t.b = 0;
        args.o = o;
        if (ScriptThread_Resume(o, &t, 2, &args)) {
            ScriptVariant_dtor(&t);
            return TRUE;
        }
        o->f2c = t.a;
        ScriptVariant_dtor(&t);
    } else if (c != -1) {
        o->f2c = c - 1;
    }
    return FALSE;
}

#pragma thumb reset
