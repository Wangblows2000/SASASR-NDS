#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

typedef struct { u32 v; } H5320;
typedef struct { H5320 h; s32 type; } V5320;
typedef struct { u32 a, b; } P5320;
typedef struct { P5320 key; u32 f8; } Val5320;
typedef struct {
    u8 pad0[8];
    u8 *f8;
    Val5320 *val;
    s32 mode;
    u8 f14[4];
} UnkArg_02055320;
typedef struct {
    u32 *f0;
    u32 *f4;
} UnkSub_02055320;
typedef struct {
    u8 pad0[0x28];
    UnkSub_02055320 *f28;
} UnkObj_02055320;

void func_0206c1e8(H5320 h, s32 b);
BOOL func_0204b314(u32 a, u64 b, void *v, u32 e);
void func_0206c650(void *out, s32 x);

void func_02055320(UnkObj_02055320 *p0, UnkArg_02055320 *p1) {
    V5320 t;
    H5320 h;
    u32 *o = p0->f28->f4;
    u8 type = p1->f8[2];
    BOOL ok;
    h.v = p1->val->f8;
    t.h = h;
    t.type = type;
    func_0206c1e8(h, type);
    ok = FALSE;
    if (func_0204b314(*o, *(u64 *)&p1->val->key, &t, 0) == 0) {
        ok = TRUE;
    }
    func_0206c650(p1->f14, ok);
    func_0206c784((UnkVar_w15 *)&t);
}

#pragma thumb reset
