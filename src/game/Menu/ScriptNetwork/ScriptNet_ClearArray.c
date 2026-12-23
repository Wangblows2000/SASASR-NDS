#include <nitro/types.h>

typedef struct { u32 v; } H_02050a4c;
typedef struct { H_02050a4c h; s32 type; } V_02050a4c;

typedef struct UnkArg_02050a4c {
    u8 pad0[8];
    u8 *type;   /* 0x08 */
    u32 *val;   /* 0x0c */
} UnkArg_02050a4c;

extern u8 gScriptArrayType[];
void ScriptValue_AddRef(H_02050a4c h, s32 type);
s32 ScriptArrayType_GetLength(void *self, V_02050a4c *v);
void ScriptArrayType_RemoveAt(void *self, V_02050a4c *v, s32 i);
void ScriptVariant_dtor(V_02050a4c *v);

#pragma thumb on

static inline void Get(UnkArg_02050a4c *a, u32 *t) { *t = *a->type; }
static inline void MakeVar(V_02050a4c *v, UnkArg_02050a4c *a) {
    s32 type; Get(a, (u32 *)&type);
    v->h.v = *a->val;
    v->type = type;
    ScriptValue_AddRef(v->h, type);
}

void ScriptNet_ClearArray(s32 p0, UnkArg_02050a4c *p1) {
    V_02050a4c t;
    V_02050a4c u;
    s32 i;
    s32 n;
    MakeVar(&t, p1);
    n = ScriptArrayType_GetLength(gScriptArrayType, &t);
    ScriptVariant_dtor(&t);
    if (n > 0) {
        for (i = n - 1; i >= 0; i--) {
            MakeVar(&u, p1);
            ScriptArrayType_RemoveAt(gScriptArrayType, &u, i);
            ScriptVariant_dtor(&u);
        }
    }
}

#pragma thumb reset
