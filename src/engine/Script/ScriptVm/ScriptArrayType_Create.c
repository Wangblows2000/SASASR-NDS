// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkVal_0206cdf4 {
    u32 p;
};
extern "C" void ScriptValue_AddRef(UnkVal_0206cdf4 v, s32 type);
static inline UnkVal_0206cdf4 ToVal_0206cdf4(u32 p) {
    UnkVal_0206cdf4 v;
    v.p = p;
    return v;
}
struct UnkVar_0206cdf4 {
    UnkVal_0206cdf4 a;
    s32 type;
    UnkVar_0206cdf4() {}
    UnkVar_0206cdf4(UnkVal_0206cdf4 v, s32 t) {
        type = t;
        a = v;
        ScriptValue_AddRef(a, t);
    }
};
typedef struct {
    s32 n;
    s32 cap;
    UnkVar_0206cdf4 *e;
    u16 ref;
} UnkTab_0206cdf4;
typedef struct {
    u32 f0;
    u32 f4;
    u8 *types;
    UnkVal_0206cdf4 *vals;
    s32 n;
    UnkVar_0206cdf4 out;
} UnkSrc_0206cdf4;
typedef struct {
    u32 f0;
    s32 type;
} UnkSelf_0206cdf4;
extern "C" void *ScriptHeap_Alloc(u32 size, u32 flags);
extern "C" void *_ZnwmPv(u32 size, void *p);
extern "C" void ScriptVariant_Assign(UnkVar_0206cdf4 *dst, UnkVar_0206cdf4 *src);
extern "C" void ScriptVariant_dtor(UnkVar_0206cdf4 *v);
static inline void Set_0206cdf4(u32 *o, void *v) { *o = (u32)v; }
#pragma thumb on
extern "C" BOOL ScriptArrayType_Create(UnkSelf_0206cdf4 *self, UnkSrc_0206cdf4 *src) {
    UnkTab_0206cdf4 *t;
    s32 i = 0;
    UnkVar_0206cdf4 *p;
    t = (UnkTab_0206cdf4 *)ScriptHeap_Alloc(0x10, 0);
    t->n = src->n;
    t->cap = src->n;
    t->ref = 0;
    if (t->n == 0) {
        t->e = 0;
    } else {
        t->e = (UnkVar_0206cdf4 *)ScriptHeap_Alloc(t->n * 8, 0);
        if (src->vals == 0 || src->types == 0) {
            for (i = 0; i < src->n; i++) {
                p = (UnkVar_0206cdf4 *)_ZnwmPv(8, &t->e[i]);
                if (p != 0) {
                    p->a.p = 0;
                    p->type = 0;
                }
            }
        } else {
            for (i = 0; i < src->n; i++) {
                p = (UnkVar_0206cdf4 *)_ZnwmPv(8, &t->e[i]);
                if (p != 0) {
                    u8 ty = src->types[i];
                    p->a = src->vals[i];
                    p->type = ty;
                    ScriptValue_AddRef(p->a, ty);
                }
            }
        }
    }
    UnkVar_0206cdf4 tmp;
    s32 x;
    Set_0206cdf4((u32 *)&x, t);
    tmp.type = self->type;
    tmp.a.p = x;
    ScriptValue_AddRef(tmp.a, tmp.type);
    ScriptVariant_Assign(&src->out, &tmp);
    ScriptVariant_dtor(&tmp);
    return TRUE;
}
#pragma thumb reset
