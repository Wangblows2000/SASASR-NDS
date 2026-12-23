#include <nitro/types.h>
#include "w15/arg.h"
#include "w15/var.h"

#pragma thumb on

typedef struct UnkObj_020553c8 {
    void *vtbl;    /* 0x00 */
    s32 f4;        /* 0x04 */
    char *f8;      /* 0x08 */
} UnkObj_020553c8;

extern u8 ScriptString_vtable[];
extern char data_02109048[];
void *ScriptHeap_Alloc(s32 a, s32 b);
void *_ZnwmPv(u32 size, void *heap);
void OS_SPrintf(char *dst, const char *fmt, ...);
typedef struct { u32 v; } H553;
typedef struct { H553 h; s32 type; } V553;
void ScriptValue_AddRef(H553 h, s32 b);

void Script_CreateString(s32 p0, UnkStruct_w15arg *p1) {
    V553 t;
    void *h = ScriptHeap_Alloc(0xc, 0);
    UnkObj_020553c8 *x = _ZnwmPv(0xc, h);
    if (x != NULL) {
        s32 v = p1->val[0];
        x->vtbl = ScriptString_vtable;
        x->f4 = v;
        x->f8 = ScriptHeap_Alloc(v, 0);
        OS_SPrintf(x->f8, data_02109048);
    }
    t.type = 7;
    t.h.v = (u32)h;
    ScriptValue_AddRef(t.h, 7);
    ScriptVariant_Assign(p1->f14, (UnkVar_w15 *)&t);
    ScriptVariant_dtor((UnkVar_w15 *)&t);
}

#pragma thumb reset
