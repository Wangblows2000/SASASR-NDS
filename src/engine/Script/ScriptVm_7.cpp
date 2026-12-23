// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"
#include "engine/Script/ScriptHeap.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/printf.h"
#include "libs/MSL/common/string.h"

typedef struct UnkCode_0206c950 UnkCode_0206c950;
typedef struct UnkHandle_0206c790 UnkHandle_0206c790;
typedef struct UnkMap_0206d07c UnkMap_0206d07c;
typedef struct UnkMap_0206d2d0 UnkMap_0206d2d0;
typedef struct UnkMap_0206d2fc UnkMap_0206d2fc;
typedef struct UnkMap_0206d32c UnkMap_0206d32c;
typedef struct UnkMap_0206d398 UnkMap_0206d398;
typedef struct UnkMap_0206d448 UnkMap_0206d448;
typedef struct UnkMap_0206d4d4 UnkMap_0206d4d4;
typedef struct UnkMap_0206d524 UnkMap_0206d524;
typedef struct UnkNode_0206d568 UnkNode_0206d568;
typedef struct UnkStr_0206c6bc UnkStr_0206c6bc;
typedef struct UnkTab_0206cad8 UnkTab_0206cad8;
typedef struct UnkTab_0206cb24 UnkTab_0206cb24;
typedef struct UnkTab_0206cc28 UnkTab_0206cc28;
typedef struct UnkTab_0206cc7c UnkTab_0206cc7c;
typedef struct UnkTab_0206ccb4 UnkTab_0206ccb4;
typedef struct UnkTab_0206cd30 UnkTab_0206cd30;
typedef struct UnkTab_0206cdbc UnkTab_0206cdbc;
typedef struct UnkTable_0206d568 UnkTable_0206d568;
typedef struct UnkVal_0206cdf4 UnkVal_0206cdf4;

struct UnkVal_0206cdf4 {
    u32 p;
};

struct UnkTab_0206ccb4 {
    s32 n;
    u32 f4;
    ScriptVariant *e;
};

struct UnkTab_0206cc28 {
    s32 n;
};

struct UnkTab_0206cc7c {
    s32 n;
    u32 f4;
    ScriptVariant *e;
};

struct UnkTab_0206cb24 {
    s32 n;
    u32 f4;
    ScriptVariant *e;
};

struct UnkTab_0206cad8 {
    s32 n;
    u32 f4;
    ScriptVariant *e;
    u16 ref;
};

struct UnkTab_0206cdbc {
    s32 n;
    u32 f4;
    u32 e;
};

struct UnkTab_0206cd30 {
    s32 n;
    u32 f4;
    ScriptVariant *e;
    u16 ref;
};

struct UnkNode_0206d568 {
    u32 f0[4];
    UnkVal_0206d568 key;
    UnkVal_0206d568 val;
};

struct UnkTable_0206d568 {
    s32 count;
    u8 f4[8];
    u16 fc;
};

struct UnkMap_0206d398 {
    s32 n;
    u32 root;
    ScriptMapPair *e;
    u16 ref;
};

struct UnkMap_0206d2d0 {
    s32 n;
    u32 root;
    void *e;
    u16 ref;
};

struct UnkMap_0206d32c {
    s32 n;
    u32 root;
    ScriptMapPair *e;
    u16 ref;
};

struct UnkMap_0206d2fc {
    s32 n;
    u32 root;
    void *e;
    u16 ref;
};

struct UnkMap_0206d07c {
    u32 f0;
    u32 root;
    u32 f8;
    u16 ref;
};

struct UnkMap_0206d524 {
    s32 n;
    u32 f4;
    u32 e;
};

struct UnkMap_0206d4d4 {
    s32 n;
    u32 root;
    void *e;
    u16 ref;
};

struct UnkMap_0206d448 {
    s32 n;
    u32 root;
    void *e;
    u16 ref;
};

struct UnkStr_0206c6bc {
    u32 p;
};

struct UnkHandle_0206c790 {
    u32 v;
};

struct UnkCode_0206c950 {
    u8 pad0[0x1c];
    u32 f1c;
};

#pragma thumb on

void ScriptVariant_Assign(u8 *p0, u8 *p1) {
    if ((s32)p0 != (s32)p1) {
        ((s32 (*)(...))ScriptVariant_Release)();
        *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
        *(u32 *)p0 = *(u32 *)p1;
        ScriptVariant_AddRef(p0);
    }
}

void ScriptVariant_SetFloat(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVariant_Release)();
    *(u32 *)((u8 *)p0 + 0x4) = 1;
    *(u32 *)p0 = p1;
}

void ScriptVariant_SetInt(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVariant_Release)();
    *(u32 *)((u8 *)p0 + 0x4) = 2;
    *(u32 *)p0 = p1;
}

void ScriptVariant_SetLong(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVariant_Release)();
    *(u32 *)((u8 *)p0 + 0x4) = 2;
    *(u32 *)p0 = p1;
}

void ScriptVariant_SetUint(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVariant_Release)();
    *(u32 *)((u8 *)p0 + 0x4) = 3;
    *(u32 *)p0 = p1;
}

void ScriptVariant_SetUlong(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVariant_Release)();
    *(u32 *)((u8 *)p0 + 0x4) = 3;
    *(u32 *)p0 = p1;
}

void ScriptVariant_SetConstString(ScriptVariant *v, void *p) {
    u32 h;
    ScriptVariant_Release((u8 *)v);
    v->type = 6;
    ScriptValue_ctorPointer((u8 *)&h, (s32)p);
    v->value = h;
}

void ScriptVariant_SetString(ScriptVariant *v, s32 x) {
    UnkStr_0206c6bc s;
    ScriptVariant_Release((u8 *)v);
    v->type = 5;
    ScriptValue_ctorText((u8 *)&s, x);
    v->value = s.p;
    ScriptVariant_AddRef((u8 *)v);
}

void ScriptVariant_SetRefString(u8 *p0, s32 p1) {
    ((s32 (*)(...))ScriptVariant_Release)();
    *(u32 *)((u8 *)p0 + 0x4) = 5;
    *(u32 *)p0 = (u32)((u8 *)p1 + 0x2);
    VMRefString_AddRef((u8 *)p1);
}

BOOL ScriptVariant_Less(UnkVar_0206c6fc *a, UnkVar_0206c6fc *b) {
    if (a->type != b->type) {
        return FALSE;
    }
    switch (a->type) {
    case 1:
        if (a->v.f < b->v.f) {
            return TRUE;
        }
        return FALSE;
    case 2:
        if (a->v.i < b->v.i) {
            return TRUE;
        }
        return FALSE;
    case 3:
    case 4:
        if (a->v.u < b->v.u) {
            return TRUE;
        }
        return FALSE;
    case 5:
    case 6:
    default:
        if (strcmp(a->v.s, b->v.s) < 0) {
            return TRUE;
        }
        return FALSE;
    }
}

ScriptVariant *ScriptVariant_ctorCopy(ScriptVariant *d, const ScriptVariant *s) {
    d->type = s->type;
    d->value = s->value;
    ScriptVariant_AddRef((u8 *)d);
    return d;
}

s32 ScriptVariant_dtor(s32 p0) {
    ((s32 (*)(...))ScriptVariant_Release)();
    return (s32)p0;
}

#pragma thumb reset

static inline UnkHandle_0206c790 MakeHandle_0206c790(u32 v) {
    UnkHandle_0206c790 h;
    h.v = v;
    return h;
}
static inline void Set_0206c790(u32 *p, u32 v) { *p = v; }
struct UnkVal_0206c790_ScriptVm_ConvertTop;
#pragma always_inline on
struct UnkVal_0206c790_ScriptVm_ConvertTop {
    UnkHandle_0206c790 h;
    u32 type;
    UnkVal_0206c790_ScriptVm_ConvertTop(u32 v, u32 t) {
        s32 x;
        Set_0206c790((u32 *)&x, v);
        h.v = x;
        type = t;
        UnkHandle_0206c790 tmp = h;
        ((void (*)(UnkHandle_0206c790, u32))ScriptValue_AddRef)(tmp, t);
    }
};
#pragma thumb on
extern "C" void ScriptVm_ConvertTop(ScriptVm *vm, s32 t) {
    s32 cur;
    s32 k;
    UnkConv_0206c790 conv;
    if (t >= 7) {
        return;
    }
    cur = vm->types[vm->top - 1];
    if (t == cur) {
        return;
    }
    if (cur > 5) {
        cur--;
    }
    switch (t) {
    case 1:
        k = 2;
        break;
    case 2:
        k = 3;
        break;
    case 3:
        k = 4;
        break;
    case 5:
    case 6:
        k = 5;
        break;
    case 4:
        ScriptVm_Printf(vm, data_0210bfa0, ((const char * *)kScriptTypeNames)[cur]);
        return;
    case 0:
    default:
        ScriptVm_Printf(vm, data_0210bfcc, ((const char * *)kScriptTypeNames)[cur]);
        return;
    }
    conv = kScriptUnaryOps[k][cur];
    if (conv != 0) {
        conv(vm);
        return;
    }
    ScriptVm_PopN(vm, 1);
    {
        s32 j = vm->top - 1;
        UnkVal_0206c790_ScriptVm_ConvertTop v(vm->values[j], vm->types[j]);
        ScriptVm_ReportUnaryError((s32)vm, k, (s32)&v);
        ScriptVariant_dtor((s32)&v);
    }
}
#pragma thumb reset
#pragma always_inline reset

struct UnkVm_0206c85c {
    virtual void v0();
    virtual void v1();
    virtual void *Alloc(u32 size, const void *tag);
    virtual void Free(void *p);
    u32 f4;
    void *f8;
    u32 *fc;
    u8 *f10;
    u16 cap;
    u16 sp;
    u16 f18;
    u8 pad1a[0xa];
    s32 state;
};
#pragma thumb on
extern "C" void ScriptVm_ClearStack(UnkVm_0206c85c *vm) {
    ScriptVm_PopN((ScriptVm *)vm, vm->sp);
    if (vm->fc != NULL) {
        vm->Free(vm->fc);
        vm->fc = 0;
    }
    if (vm->f10 != NULL) {
        vm->Free(vm->f10);
        vm->f10 = 0;
    }
    vm->f18 = 0;
    vm->state = 0;
    vm->cap = 0;
}

u32 ScriptData_ReadU32(u8 **pp) {
    u32 b0 = *(*pp)++;
    u32 b1 = *(*pp)++;
    u32 b2 = *(*pp)++;
    u32 b3 = *(*pp)++;
    return (b3 << 24 | b2 << 16) | b1 << 8 | b0;
}
#pragma thumb reset

inline void *operator new(unsigned long, void *p) { return p; }
typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
} UnkCode_0206c8c0;
struct UnkVm_0206c8c0 {
    virtual void v0();
    virtual void v1();
    virtual void *Alloc(u32 size, const void *tag);
    virtual void Free(void *p);
    u32 f4;
    UnkCode_0206c8c0 *f8;
};
struct UnkVar_0206c8c0 {
    s32 a;
    s32 b;
    UnkVar_0206c8c0() : a(0), b(0) {}
};
struct UnkEnt_0206c8c0 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    s32 ref;
    u32 key;
    UnkVar_0206c8c0 var;
    UnkEnt_0206c8c0(u32 k) : f0(0), f4(0), f8(0), fc(0), ref(1), key(k) {}
};
extern "C" u8 sScriptGlobals[];
extern "C" u8 data_0210bf64[];
#pragma thumb on
extern "C" void ScriptVm_AcquireGlobals(UnkVm_0206c8c0 *vm) {
    u8 *p;
    u32 key;
    s32 n;
    s32 i;
    UnkEnt_0206c8c0 *e;
    if (vm->f8->f1c == 0) {
        return;
    }
    p = (u8 *)vm->f8 + vm->f8->f1c;
    n = ScriptData_ReadU32(&p);
    for (i = 0; i < n; i++) {
        key = ScriptData_ReadU32(&p);
        e = ((UnkEnt_0206c8c0 * (*)(void *, u32 *))ScriptGlobalTree_Find)(sScriptGlobals, &key);
        if (e == 0) {
            e = new (vm->Alloc(0x20, data_0210bf64)) UnkEnt_0206c8c0(key);
            ScriptVariant_SetInt((u8 *)&e->var, 0);
            ((void (*)(void *, UnkEnt_0206c8c0 *))ScriptGlobalTree_Insert)(sScriptGlobals, e);
        } else if (e->ref != -1) {
            e->ref++;
        }
    }
}
#pragma thumb reset

struct UnkVm_0206c950 {
    virtual void v0();
    virtual void v1();
    virtual void *Alloc(u32 size, const void *tag);
    virtual void Free(void *p);
    u32 f4;
    UnkCode_0206c950 *f8;
};
struct UnkEnt_0206c950 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    s32 ref;
    BOOL Release() {
        if (ref != -1) {
            if (--ref == 0) {
                return TRUE;
            } else {
                return FALSE;
            }
        }
        return FALSE;
    }
};
#pragma thumb on
extern "C" void ScriptVm_ReleaseGlobals(UnkVm_0206c950 *vm) {
    u8 *p;
    u32 key;
    s32 n;
    s32 i;
    UnkEnt_0206c950 *e;
    if (vm->f8->f1c == 0) {
        return;
    }
    p = (u8 *)vm->f8 + vm->f8->f1c;
    n = ScriptData_ReadU32(&p);
    for (i = 0; i < n; i++) {
        key = ScriptData_ReadU32(&p);
        e = ((UnkEnt_0206c950 * (*)(void *, u32 *))ScriptGlobalTree_Find)(sScriptGlobals, &key);
        if (e != 0 && e->Release()) {
            ((void (*)(void *, UnkEnt_0206c950 *))ScriptGlobalTree_Remove)(sScriptGlobals, e);
            vm->Free(e);
        }
    }
}

void VMRefString_Create(s32 p0) {
    s32 t0 = ((s32 (*)(...))strlen)();
    VMRefString_CreateWithLength((const char *)p0, t0);
}

u8 *VMRefString_CreateWithLength(const char *src, u32 len) {
    u8 *s = ((u8 * (*)(u32))VMRefString_Alloc)(len + 1);
    u8 *d = s + 2;
    memcpy(d, src, len);
    d[len] = 0;
    return s;
}

void VMRefString_Alloc(s32 p0) {
    s32 t0 = ((s32 (*)(...))ScriptHeap_Alloc)(((u8 *)p0 + 0x2), data_0210bff4);
    *(u16 *)t0 = 0;
    *(u8 *)((u8 *)t0 + 0x2) = 0;
}

void ScriptVm_Print(u8 *p0, s32 p1) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x14))(p0, p1, *(u32 *)((u8 *)*(u32 *)p0 + 0x14));
}

void ScriptVm_Printf(void *o, const char *fmt, ...) {
    char *va = (char *)((u32)&fmt & ~3) + 4;
    ScriptVm_VPrintf(o, fmt, va);
}

void ScriptVm_VPrintf(void *o, const char *fmt, void *va) {
    char buf[0x400];
    vsnprintf(buf, 0x400, fmt, (char *)va);
    ScriptVm_Print((u8 *)o, (s32)buf);
}

void ScriptVm_SetSourceLine(ScriptVm *vm, s32 idx, s32 x) {
    u8 *p;
    vm->sourceLine = x;
    if (idx != -1 && vm->program != NULL) {
        p = (u8 *)vm->program + vm->program->sourceFilesOffset + idx * 4;
        vm->sourceFile = (const char *)((u32)vm->program + ScriptData_ReadU32(&p));
    }
}

s32 ScriptArrayType_dtor(s32 p0) {
    ScriptTypeHandler_dtorBase();
    return (s32)p0;
}

s32 ScriptArrayType_ctor(u8 *p0) {
    ScriptTypeHandler_ctor(p0, (s32)data_0210c000, 8);
    *(u32 *)p0 = (u32)ScriptArrayType_vtable;
    return (s32)p0;
}

s32 ScriptArrayType_unk_0206cabc(void) {
    return 1;
}

void ScriptArrayType_AddRef(void *a, UnkHandle_0206cac0 h) {
    if (h.p->ref != 0xffff) {
        h.p->ref++;
    }
}

extern "C" void ScriptArrayType_Release(void *self, ScriptVariant v) {
    UnkTab_0206cad8 *t = (UnkTab_0206cad8 *)v.value;
    s32 i;
    if (t->ref != 0xffff) {
        t->ref--;
        if (*(volatile u16 *)&t->ref == 0) {
            for (i = 0; i < t->n; i++) {
                ScriptVariant_dtor((s32)&t->e[i]);
            }
            ScriptHeap_Free((s32)t->e);
            ScriptHeap_Free((s32)t);
        }
    }
}

void ScriptArrayType_Print(void *self, void *out, UnkVal_0206cb24 v) {
    UnkTab_0206cb24 *t = (UnkTab_0206cb24 *)v.a;
    s32 i;
    ScriptVm_Print((u8 *)out, (s32)data_0210c008);
    for (i = 0; i < t->n; i++) {
        if (i > 0) {
            ScriptVm_Print((u8 *)out, (s32)data_0210c010);
        }
        ScriptVm_PrintVariant((ScriptVm *)out, &t->e[i]);
    }
    ScriptVm_Print((u8 *)out, (s32)data_0210c014);
}

BOOL ScriptArrayType_Convert(void *self, UnkVal_0206cb7c v, s32 type, void *out) {
    s32 *p = (s32 *)v.a;
    switch (type) {
    case 2:
        ScriptVariant_SetInt((u8 *)out, *p);
        return TRUE;
    case 1:
        ((void (*)(void *, float))ScriptVariant_SetFloat)(out, (float)*p);
        return TRUE;
    }
    return FALSE;
}

BOOL ScriptArrayType_BinaryOp(void *self, void *a, s32 op, ScriptVariant *b, ScriptVariant *c, ScriptVariant *out) {
    if (b->type == 0) {
        if (op == 0x14) {
            ScriptVariant_SetInt((u8 *)out, 0);
        } else if (op == 0x15) {
            ScriptVariant_SetInt((u8 *)out, 1);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL ScriptArrayType_BinaryOpRight(void *self, void *a, s32 op, ScriptVariant *b, ScriptVariant *c, ScriptVariant *out) {
    if (c->type == 0) {
        if (op == 0x14) {
            ScriptVariant_SetInt((u8 *)out, 0);
        } else if (op == 0x15) {
            ScriptVariant_SetInt((u8 *)out, 1);
        }
        return TRUE;
    }
    return FALSE;
}

s32 ScriptArrayType_UnaryOp(void) {
    return 0;
}

s32 ScriptArrayType_ToBool(void) {
    return 1;
}

BOOL ScriptArrayType_GetCount(void *a, UnkHandle_0206cc18 h, u32 *out) {
    *out = *h.p;
    return TRUE;
}

BOOL ScriptArrayType_GetKeys(void *self, UnkVal_0206cc28 v, void *vm) {
    UnkTab_0206cc28 *t = (UnkTab_0206cc28 *)v.a;
    s32 i;
    ScriptVariant tmp;
    ScriptArrayType_CreateArray((UnkObj_0206ceb4 *)self, (ScriptVariant *)vm, t->n);
    for (i = 0; i < t->n; i++) {
        tmp.type = 2;
        tmp.value = i;
        ScriptArrayType_SetAt((s32)self, (u8 *)vm, i, (s32)&tmp);
        ScriptVariant_dtor((s32)&tmp);
    }
    return TRUE;
}

s32 ScriptArrayType_IterBegin(void) {
    return 0;
}

void ScriptArrayType_IterNext(s32 p0, s32 p1, u8 *p2) {
    *(u32 *)p2 = (*(u32 *)p2 + 0x1);
}

BOOL ScriptArrayType_IterGet(void *self, UnkVal_0206cc7c v, s32 idx, ScriptVariant *key, ScriptVariant *val) {
    UnkTab_0206cc7c *t = (UnkTab_0206cc7c *)v.a;
    if (idx >= 0 && idx < t->n) {
        ScriptVariant_SetInt((u8 *)key, idx);
        ScriptVariant_Assign((u8 *)val, (u8 *)&t->e[idx]);
        return TRUE;
    }
    return FALSE;
}

BOOL ScriptArrayType_GetElement(void *self, UnkVal_0206ccb4 v, ScriptVariant *key, ScriptVariant *out) {
    UnkTab_0206ccb4 *t = (UnkTab_0206ccb4 *)v.a;
    s32 i = ScriptVariant_ToInt((const UnkVar_w15 *)key);
    if (i < 0 || i >= t->n) {
        return FALSE;
    }
    ScriptVariant_Assign((u8 *)out, (u8 *)&t->e[i]);
    return TRUE;
}

BOOL ScriptArrayType_SetElement(void *self, UnkVal_0206ccec v, ScriptVariant *key, ScriptVariant *src) {
    ScriptArray *t = (ScriptArray *)v.a;
    s32 i;
    if (t->refCount == 0xffff) {
        return FALSE;
    }
    i = ScriptVariant_ToInt((const UnkVar_w15 *)key);
    ScriptArray_Grow(t, i + 1);
    ScriptVariant_Assign((u8 *)&t->items[i], (u8 *)src);
    return TRUE;
}
#pragma thumb reset

extern "C" void *_ZnwmPv(u32 size, void *p);
#pragma thumb on
BOOL ScriptArrayType_RemoveElement(void *self, UnkVal_0206cd30 v, ScriptVariant *key) {
    UnkTab_0206cd30 *t = (UnkTab_0206cd30 *)v.a;
    s32 i;
    s32 j;
    void *p;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    i = ScriptVariant_ToInt((const UnkVar_w15 *)key);
    if (i < 0 || i > t->n) {
        return FALSE;
    }
    if (i < t->n) {
        for (j = i; j < t->n - 1; j++) {
            ScriptVariant_dtor((s32)&t->e[i]);
            p = _ZnwmPv(8, &t->e[i]);
            if (p != NULL) {
                ScriptVariant_ctorCopy((ScriptVariant *)p, &t->e[i + 1]);
            }
        }
        ScriptVariant_dtor((s32)(&t->e[t->n] - 1));
        t->n--;
    }
    return TRUE;
}

void ScriptArrayType_Relocate(void *self, u32 *pv) {
    UnkTab_0206cdbc *t = (UnkTab_0206cdbc *)((u32)pv + *pv);
    u32 e;
    s32 i;
    *pv = (u32)t;
    e = t->e;
    if (e & 1) {
        t->e = (u32)&t->e + (e & ~1);
        for (i = 0; i < t->n; i++) {
            ScriptVariant_Relocate(&((ScriptVariant *)t->e)[i]);
        }
    }
}
#pragma thumb reset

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
        ((void (*)(UnkVal_0206cdf4, s32))ScriptValue_AddRef)(a, t);
    }
};
typedef struct {
    s32 n;
    s32 cap;
    UnkVar_0206cdf4 *e;
    u16 ref;
} UnkTab_0206cdf4_ScriptArrayType_Create;
struct UnkSrc_0206cdf4_ScriptArrayType_Create {
    u32 f0;
    u32 f4;
    u8 *types;
    UnkVal_0206cdf4 *vals;
    s32 n;
    UnkVar_0206cdf4 out;
};
static inline void Set_0206cdf4(u32 *o, void *v) { *o = (u32)v; }
#pragma thumb on
extern "C" BOOL ScriptArrayType_Create(ScriptArrayType *self, UnkSrc_0206cdf4_ScriptArrayType_Create *src) {
    UnkTab_0206cdf4_ScriptArrayType_Create *t;
    s32 i = 0;
    UnkVar_0206cdf4 *p;
    t = (UnkTab_0206cdf4_ScriptArrayType_Create *)((void * (*)(u32, u32))ScriptHeap_Alloc)(0x10, 0);
    t->n = src->n;
    t->cap = src->n;
    t->ref = 0;
    if (t->n == 0) {
        t->e = 0;
    } else {
        t->e = (UnkVar_0206cdf4 *)((void * (*)(u32, u32))ScriptHeap_Alloc)(t->n * 8, 0);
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
                    ((void (*)(UnkVal_0206cdf4, s32))ScriptValue_AddRef)(p->a, ty);
                }
            }
        }
    }
    UnkVar_0206cdf4 tmp;
    s32 x;
    Set_0206cdf4((u32 *)&x, t);
    tmp.type = self->base.typeId;
    tmp.a.p = x;
    ((void (*)(UnkVal_0206cdf4, s32))ScriptValue_AddRef)(tmp.a, tmp.type);
    ScriptVariant_Assign((u8 *)&src->out, (u8 *)&tmp);
    ScriptVariant_dtor((s32)&tmp);
    return TRUE;
}
#pragma thumb reset

struct UnkObj_0206ceb4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual s32 Call(ScriptCall *req);
};
extern "C" ScriptVariant kScriptNil;
#pragma thumb on
extern "C" BOOL ScriptArrayType_CreateArray(UnkObj_0206ceb4 *o, ScriptVariant *out, s32 n) {
    ScriptCall req;
    req.result.value = 0;
    req.result.type = 0;
    req.isFirstCall = 1;
    req.functionId = 0;
    req.argTypes = 0;
    req.args = 0;
    req.argCount = n;
    if (o->Call(&req) == 0) {
        ScriptVariant_Assign((u8 *)out, (u8 *)&kScriptNil);
        ScriptVariant_dtor((s32)&req.result);
        return FALSE;
    }
    ScriptVariant_Assign((u8 *)out, (u8 *)&req.result);
    ScriptVariant_dtor((s32)&req.result);
    return TRUE;
}

s32 ScriptArrayType_GetLength(s32 p0, u8 *p1) {
    return *(u32 *)*(u32 *)p1;
}

ScriptVariant *ScriptArrayType_GetAt(void *a, UnkTab_0206cf10 **h, s32 i) {
    UnkTab_0206cf10 *t = *h;
    if (i >= 0 && i < t->n) {
        return &t->e[i];
    }
    return &kScriptNil;
}

s32 ScriptArrayType_SetAt(s32 p0, u8 *p1, s32 p2, s32 p3) {
    s32 t0 = *(u32 *)p1;
    s32 v1 = (s32)p0;
    if ((s32)p2 >= 0) {
        s32 t2 = *(u32 *)t0;
        s32 v3 = t2;
        if ((s32)p2 < t2) {
            s32 t4 = ((s32 (*)(...))ScriptVariant_Assign)((*(u32 *)((u8 *)t0 + 0x8) + ((s32)p2 << 3)), p3);
            v3 = t4;
        }
        v1 = v3;
    }
    return v1;
}

void ScriptArrayType_Append(s32 p0, u8 *p1, s32 p2) {
    s32 t0 = *(u32 *)p1;
    ScriptArray_Grow((ScriptArray *)(*(u32 *)p1), (*(u32 *)*(u32 *)p1 + 0x1));
    ScriptVariant_Assign((u8 *)(*(u32 *)((u8 *)t0 + 0x8) + ((*(u32 *)t0 - 0x1) << 3)), (u8 *)p2);
}

void ScriptArrayType_RemoveAt(void *self, UnkTab_0206cf6c **pv, s32 i) {
    UnkTab_0206cf6c *t = *pv;
    void *p;
    if (i >= 0 && i < t->n) {
        for (; i < t->n - 1; i++) {
            ScriptVariant_dtor((s32)&t->e[i]);
            p = _ZnwmPv(8, &t->e[i]);
            if (p != NULL) {
                ScriptVariant_ctorCopy((ScriptVariant *)p, &t->e[i + 1]);
            }
        }
        t->n--;
    }
}

void ScriptArray_Grow(ScriptArray *t, s32 n) {
    s32 i;
    ScriptVariant *ne;
    void *p;
    ScriptVariant *q;
    if (n > t->capacity) {
        ne = (ScriptVariant *)((void * (*)(u32, u32))ScriptHeap_Alloc)(n * 8, 0);
        for (i = 0; i < t->count; i++) {
            p = _ZnwmPv(8, &ne[i]);
            if (p != NULL) {
                ScriptVariant_ctorCopy((ScriptVariant *)p, &t->items[i]);
            }
            ScriptVariant_dtor((s32)&t->items[i]);
        }
        ScriptHeap_Free((s32)t->items);
        t->capacity = n;
        t->items = ne;
    }
    if (n > t->count) {
        for (i = t->count; i < n; i++) {
            q = (ScriptVariant *)_ZnwmPv(8, &t->items[i]);
            if (q != NULL) {
                q->value = 0;
                q->type = 0;
            }
        }
        t->count = n;
    }
}

s32 ScriptMapType_dtor(s32 p0) {
    ScriptTypeHandler_dtorBase();
    return (s32)p0;
}

s32 ScriptMapType_ctor(u8 *p0) {
    ScriptTypeHandler_ctor(p0, (s32)data_0210c018, 9);
    *(u32 *)p0 = (u32)ScriptMapType_vtable;
    return (s32)p0;
}

s32 ScriptMapType_unk_0206d05c(void) {
    return 1;
}

void ScriptMapType_AddRef(void *a, UnkHandle_0206d060 h) {
    if (h.p->ref != 0xffff) {
        h.p->ref = *(volatile u16 *)&h.p->ref + 1;
    }
}

void ScriptMapType_Release(void *self, UnkVal_0206d07c v) {
    UnkMap_0206d07c *t = (UnkMap_0206d07c *)v.a;
    ScriptMapNode *n;
    ScriptMapNode *dead;
    if (t->ref != 0xffff) {
        (*(volatile u16 *)&t->ref)--;
        if (*(volatile u16 *)&t->ref == 0) {
            n = (ScriptMapNode *)ScriptMapTree_GetFirst((UnkNode_0206d7b4 **)&t->root);
            while (n != NULL) {
                if (n->left != NULL) {
                    n = n->left;
                } else if (n->right != NULL) {
                    n = n->right;
                } else {
                    dead = n;
                    n = n->parent;
                    ScriptHeap_Free((s32)dead);
                    if (n != NULL) {
                        if (dead == n->left) {
                            n->left = (ScriptMapNode *)NULL;
                        } else {
                            n->right = (ScriptMapNode *)NULL;
                        }
                    }
                }
            }
            ScriptHeap_Free((s32)t);
        }
    }
}
#pragma thumb reset

struct UnkHandler_0206d0e8 {
    void ToString(ScriptVm *out, UnkHandle_0206d0e8 h);
};
#pragma thumb on
extern "C" void ScriptMapType_Print(UnkHandler_0206d0e8 *self, ScriptVm *out, UnkHandle_0206d0e8 h) {
    UnkTable_0206d0e8 *volatile t = h.t;
    ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, data_0210c01c);
    if (t->fc != 0xffff) {
        ScriptMapNode *n = (ScriptMapNode *)ScriptMapTree_GetFirst((UnkNode_0206d7b4 **)t->f4);
        if (n != 0) {
            do {
                ScriptVm_PrintVariant(out, &n->key);
                ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, data_0210c024);
                ScriptVm_PrintVariant(out, &n->value);
                n = ScriptMapTree_GetNext(n);
                if (n != 0) {
                    ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, data_0210c010);
                }
            } while (n != 0);
        }
    } else {
        UnkTable_0206d0e8 *tt = t;
        ScriptMapPair *arr = tt->arr;
        s32 i = 0;
        if (tt->count > 0) {
            do {
                if (i != 0) {
                    ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, data_0210c010);
                }
                ScriptVm_PrintVariant(out, &arr[i].key);
                ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, data_0210c024);
                ScriptVm_PrintVariant(out, &arr[i].value);
                i++;
            } while (i < t->count);
        }
    }
    ((void (*)(ScriptVm *, const char *))ScriptVm_Print)(out, data_0210c014);
}

BOOL ScriptMapType_Convert(void *self, UnkVal_0206d1ac v, s32 type, void *out) {
    s32 *p = (s32 *)v.a;
    switch (type) {
    case 2:
        ScriptVariant_SetInt((u8 *)out, *p);
        return TRUE;
    case 1:
        ((void (*)(void *, float))ScriptVariant_SetFloat)(out, (float)*p);
        return TRUE;
    }
    return FALSE;
}

BOOL ScriptMapType_BinaryOp(void *self, void *a, s32 op, ScriptVariant *b, ScriptVariant *c, ScriptVariant *out) {
    if (b->type == 0) {
        if (op == 0x14) {
            ScriptVariant_SetInt((u8 *)out, 0);
        } else if (op == 0x15) {
            ScriptVariant_SetInt((u8 *)out, 1);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL ScriptMapType_BinaryOpRight(void *self, void *a, s32 op, ScriptVariant *b, ScriptVariant *c, ScriptVariant *out) {
    if (c->type == 0) {
        if (op == 0x14) {
            ScriptVariant_SetInt((u8 *)out, 0);
        } else if (op == 0x15) {
            ScriptVariant_SetInt((u8 *)out, 1);
        }
        return TRUE;
    }
    return FALSE;
}

s32 ScriptMapType_UnaryOp(void) {
    return 0;
}

s32 ScriptMapType_ToBool(void) {
    return 1;
}

BOOL ScriptMapType_GetCount(void *a, UnkHandle_0206d248 h, u32 *out) {
    *out = *h.p;
    return TRUE;
}
#pragma thumb reset

// asm: thumb varargs walker; loop counter seeded from a link-time constant pool word (0, no reloc)

#pragma thumb on

asm int ScriptMapType_GetKeys(void *a, void *b, void *c, ...) {
    push {r0, r1, r2, r3}
    push {r3, r4, r5, r6, r7, lr}
    ldr r5, [sp, #0x1c]
    add r6, r2, #0
    ldr r0, =gScriptArrayType
    ldr r2, [r5]
    add r1, r6, #0
    bl ScriptArrayType_CreateArray
    ldrh r1, [r5, #0xc]
    ldr r0, =0xffff
    cmp r1, r0
    beq @arr
    add r0, r5, #4
    bl ScriptMapTree_GetFirst
    add r4, r0, #0
    ldr r5, =0x0
    beq @done
@list:
    add r3, r4, #0
    ldr r0, =gScriptArrayType
    add r1, r6, #0
    add r2, r5, #0
    add r3, #0x10
    bl ScriptArrayType_SetAt
    add r0, r4, #0
    add r5, r5, #1
    bl ScriptMapTree_GetNext
    add r4, r0, #0
    bne @list
    b @done
@arr:
    ldr r0, [r5]
    mov r4, #0
    ldr r7, [r5, #8]
    cmp r0, #0
    ble @done
@loop:
    lsl r3, r4, #4
    ldr r0, =gScriptArrayType
    add r1, r6, #0
    add r2, r4, #0
    add r3, r7, r3
    bl ScriptArrayType_SetAt
    ldr r0, [r5]
    add r4, r4, #1
    cmp r4, r0
    blt @loop
@done:
    mov r0, #1
    pop {r3, r4, r5, r6, r7}
    pop {r3}
    add sp, #0x10
    bx r3
}

void *ScriptMapType_IterBegin(void *self, UnkVal_0206d2d0 v) {
    UnkMap_0206d2d0 *t = (UnkMap_0206d2d0 *)v.a;
    if (t->ref == 0xffff) {
        return NULL;
    }
    return ScriptMapTree_GetFirst((UnkNode_0206d7b4 **)&t->root);
}

void ScriptMapType_IterNext(void *self, UnkVal_0206d2fc v, u32 *it) {
    UnkMap_0206d2fc *t = (UnkMap_0206d2fc *)v.a;
    if (t->ref == 0xffff) {
        (*it)++;
    } else {
        *it = (u32)ScriptMapTree_GetNext((ScriptMapNode *)*it);
    }
}

BOOL ScriptMapType_IterGet(void *self, UnkVal_0206d32c v, s32 it, ScriptVariant *key, ScriptVariant *val) {
    UnkMap_0206d32c *t = (UnkMap_0206d32c *)v.a;
    if (t->ref == 0xffff) {
        if (it >= 0 && it < t->n) {
            ScriptVariant_Assign((u8 *)key, (u8 *)&t->e[it].key);
            ScriptVariant_Assign((u8 *)val, (u8 *)&t->e[it].value);
            return TRUE;
        }
    } else if (it != 0) {
        ScriptVariant_Assign((u8 *)key, (u8 *)&((ScriptMapNode *)it)->key);
        ScriptVariant_Assign((u8 *)val, (u8 *)&((ScriptMapNode *)it)->value);
        return TRUE;
    }
    return FALSE;
}

BOOL ScriptMapType_GetElement(void *self, UnkVal_0206d398 v, ScriptVariant *key, ScriptVariant *out) {
    UnkMap_0206d398 *t = (UnkMap_0206d398 *)v.a;
    ScriptMapNode *n;
    s32 hi;
    s32 lo;
    s32 mid;
    if (t->ref != 0xffff) {
        n = (ScriptMapNode *)ScriptMapTree_Find((UnkNode_0206d804 **)&t->root, key);
        if (n == NULL) {
            return FALSE;
        }
        ScriptVariant_Assign((u8 *)out, (u8 *)&n->value);
        return TRUE;
    }
    if (t->n > 0) {
        lo = 0;
        hi = t->n - 1;
        while (lo <= hi) {
            mid = lo + (hi - lo) / 2;
            if (ScriptVariant_Less((UnkVar_0206c6fc *)&t->e[mid].key, (UnkVar_0206c6fc *)key)) {
                lo = mid + 1;
            } else if (ScriptVariant_Less((UnkVar_0206c6fc *)key, (UnkVar_0206c6fc *)&t->e[mid].key)) {
                hi = mid - 1;
            } else {
                ScriptVariant_Assign((u8 *)out, (u8 *)&t->e[mid].value);
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL ScriptMapType_SetElement(void *self, UnkVal_0206d448 v, ScriptVariant *key, ScriptVariant *val) {
    UnkMap_0206d448 *t = (UnkMap_0206d448 *)v.a;
    ScriptMapNode *n;
    ScriptMapNode *p;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    n = (ScriptMapNode *)ScriptMapTree_Find((UnkNode_0206d804 **)&t->root, key);
    if (n == NULL) {
        n = (ScriptMapNode *)((void * (*)(u32, u32))ScriptHeap_Alloc)(0x20, 0);
        p = (ScriptMapNode *)_ZnwmPv(0x20, n);
        if (p != NULL) {
            p->height = 0;
            p->left = 0;
            p->right = 0;
            p->parent = 0;
            p->key.value = 0;
            p->key.type = 0;
            p->value.value = 0;
            p->value.type = 0;
        }
        ScriptVariant_Assign((u8 *)&n->key, (u8 *)key);
        ScriptVariant_Assign((u8 *)&n->value, (u8 *)val);
        ScriptMapTree_Insert((s32)&t->root, (u8 *)n);
        t->n++;
    } else {
        ScriptVariant_Assign((u8 *)&n->value, (u8 *)val);
    }
    return TRUE;
}

BOOL ScriptMapType_RemoveElement(void *self, UnkVal_0206d4d4 v, ScriptVariant *key) {
    UnkMap_0206d4d4 *t = (UnkMap_0206d4d4 *)v.a;
    void *n;
    if (t->ref == 0xffff) {
        return FALSE;
    }
    n = ScriptMapTree_Find((UnkNode_0206d804 **)&t->root, key);
    if (n != NULL) {
        ScriptMapTree_Remove((ScriptMapTree *)&t->root, (UnkNode_0206d6ec *)n);
        ScriptHeap_Free((s32)n);
        t->n--;
        return TRUE;
    }
    return FALSE;
}

void ScriptMapType_Relocate(void *self, u32 *pv) {
    UnkMap_0206d524 *t = (UnkMap_0206d524 *)((u32)pv + *pv);
    u32 e;
    s32 i;
    *pv = (u32)t;
    e = t->e;
    if (e & 1) {
        t->e = (u32)&t->e + (e & ~1);
        for (i = 0; i < t->n; i++) {
            ScriptVariant_Relocate(&((ScriptMapPair *)t->e)[i].key);
            ScriptVariant_Relocate(&((ScriptMapPair *)t->e)[i].value);
        }
    }
}

static inline void ValInitC_0206d568(UnkVal_0206d568 *v, u32 h, u32 t) {
    v->h.v = h;
    v->type = t;
    ((void (*)(UnkHandle_0206d568, u32))ScriptValue_AddRef)(*(UnkHandle_0206d568 *)&h, t);
}

static inline void ValInit_0206d568(UnkVal_0206d568 *v, u32 h, u32 t) {
    v->type = t;
    v->h.v = h;
    ((void (*)(UnkHandle_0206d568, u32))ScriptValue_AddRef)(v->h, t);
}

extern "C" BOOL ScriptMapType_Create(ScriptMapType *self, UnkArray_0206d568 *src) {
    UnkVal_0206d568 k;
    UnkVal_0206d568 v;
    UnkVal_0206d568 tv;
    UnkTable_0206d568 *t;
    s32 i;
    if (src->count & 1) {
        return FALSE;
    }
    i = 0;
    t = (UnkTable_0206d568 *)((void * (*)(u32, u32))ScriptHeap_Alloc)(0x10, 0);
    {
        u32 *q = (u32 *)_ZnwmPv(0x10, t);
        if (q != 0) {
            q[1] = 0;
        }
    }
    t->count = 0;
    t->fc = 0;
    for (i = 0; i < src->count; i += 2) {
        UnkNode_0206d568 *n;
        ValInitC_0206d568(&k, src->vals[i], src->types[i]);
        ValInitC_0206d568(&v, src->vals[i + 1], src->types[i + 1]);
        n = (UnkNode_0206d568 *)ScriptMapTree_Find((UnkNode_0206d804 **)t->f4, (ScriptVariant *)&k);
        if (n == 0) {
            UnkNode_0206d568 *nn = (UnkNode_0206d568 *)((void * (*)(u32, u32))ScriptHeap_Alloc)(0x20, 0);
            u32 *q = (u32 *)_ZnwmPv(0x20, nn);
            if (q != 0) {
                q[0] = 0;
                q[1] = 0;
                q[2] = 0;
                q[3] = 0;
                q[4] = 0;
                q[5] = 0;
                q[6] = 0;
                q[7] = 0;
            }
            ScriptVariant_Assign((u8 *)&nn->key, (u8 *)&k);
            ScriptVariant_Assign((u8 *)&nn->val, (u8 *)&v);
            ScriptMapTree_Insert((s32)t->f4, (u8 *)nn);
            t->count++;
        } else {
            ScriptVariant_Assign((u8 *)&n->val, (u8 *)&v);
        }
        ScriptVariant_dtor((s32)&v);
        ScriptVariant_dtor((s32)&k);
    }
    ValInit_0206d568(&tv, (u32)t, self->base.typeId);
    ScriptVariant_Assign((u8 *)&src->f14, (u8 *)&tv);
    ScriptVariant_dtor((s32)&tv);
    return TRUE;
}

void ScriptMapTree_Insert(s32 p0, u8 *p1) {
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)p1 + 0x8) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = 0;
    *(u32 *)p1 = 0;
    ((s32 (*)(...))ScriptMapTree_InsertNode)(p0, p1, 0);
}

BOOL ScriptMapTree_InsertNode(UnkNode_0206d678 **root, UnkNode_0206d678 *node) {
    ScriptVariant *key;
    UnkNode_0206d678 *cur = *root;
    if (cur == NULL) {
        *root = node;
        return TRUE;
    }
    while (cur != NULL) {
        key = &node->key;
        if (!ScriptVariant_Less((UnkVar_0206c6fc *)&cur->key, (UnkVar_0206c6fc *)key) && !ScriptVariant_Less((UnkVar_0206c6fc *)key, (UnkVar_0206c6fc *)&cur->key)) {
            return FALSE;
        }
        if (ScriptVariant_Less((UnkVar_0206c6fc *)&cur->key, (UnkVar_0206c6fc *)key)) {
            if (cur->right != NULL) {
                cur = cur->right;
            } else {
                cur->right = node;
                node->parent = cur;
                break;
            }
        } else {
            if (cur->left != NULL) {
                cur = cur->left;
            } else {
                cur->left = node;
                node->parent = cur;
                break;
            }
        }
    }
    ScriptMapTree_Rebalance((ScriptMapNode **)root, (ScriptMapNode *)cur);
    return TRUE;
}

static inline BOOL HasBoth_0206d6ec(UnkNode_0206d6ec *n) {
    BOOL r = FALSE;
    if (n->left != 0 && n->right != 0) {
        r = TRUE;
    }
    return r;
}

extern "C" BOOL ScriptMapTree_Remove(ScriptMapTree *t, UnkNode_0206d6ec *n) {
    UnkNode_0206d6ec **link;
    UnkNode_0206d6ec *m;
    UnkNode_0206d6ec *l;
    BOOL both;
    if (n == 0) {
        return FALSE;
    }
    if (n->parent != 0) {
        if (n->parent->left == n) {
            link = &n->parent->left;
        } else {
            link = &n->parent->right;
        }
    } else {
        if (t->root != (ScriptMapNode *)n) {
            return FALSE;
        }
        link = (UnkNode_0206d6ec **)&t->root;
    }
    both = FALSE;
    if (n->left != 0 && n->right != 0) {
        both = TRUE;
    }
    if (both) {
        l = n->left;
        m = l;
        if (m != 0) {
            do {
                UnkNode_0206d6ec *r = m->right;
                if (r == 0) {
                    break;
                }
                m = r;
            } while (m != 0);
        }
        if (m == l) {
            *link = m;
            m->parent = n->parent;
            m->right = n->right;
            if (m->right != 0) {
                m->right->parent = m;
            }
            ScriptMapTree_Rebalance((ScriptMapNode **)t, (ScriptMapNode *)m);
        } else {
            UnkNode_0206d6ec *p = m->parent;
            m->parent->right = m->left;
            if (m->left != 0) {
                m->left->parent = m->parent;
            }
            *link = m;
            m->parent = n->parent;
            m->left = n->left;
            if (m->left != 0) {
                m->left->parent = m;
            }
            m->right = n->right;
            if (m->right != 0) {
                m->right->parent = m;
            }
            ScriptMapTree_Rebalance((ScriptMapNode **)t, (ScriptMapNode *)p);
        }
    } else {
        if (n->left != 0) {
            *link = n->left;
            n->left->parent = n->parent;
            ScriptMapTree_Rebalance((ScriptMapNode **)t, (ScriptMapNode *)n->parent);
        } else if (n->right != 0) {
            *link = n->right;
            n->right->parent = n->parent;
            ScriptMapTree_Rebalance((ScriptMapNode **)t, (ScriptMapNode *)n->parent);
        } else {
            *link = 0;
            ScriptMapTree_Rebalance((ScriptMapNode **)t, (ScriptMapNode *)n->parent);
        }
    }
    n->left = 0;
    n->right = 0;
    n->parent = 0;
    n->f0 = 0;
    return TRUE;
}

UnkNode_0206d7b4 *ScriptMapTree_GetFirst(UnkNode_0206d7b4 **head) {
    UnkNode_0206d7b4 *p = *head;
    for (; p != NULL; p = p->next) {
        if (p->next == NULL) {
            break;
        }
    }
    return p;
}

ScriptMapNode *ScriptMapTree_GetNext(ScriptMapNode *n) {
    ScriptMapNode *p;
    if (n->right != NULL) {
        n = n->right;
        while (n != NULL) {
            if (n->left == NULL) {
                break;
            }
            n = n->left;
        }
        return n;
    }
    if (n->parent != NULL) {
        while (n->parent != NULL) {
            p = n->parent;
            if (p->left == n) {
                return p;
            }
            n = p;
        }
    }
    return (ScriptMapNode *)NULL;
}

UnkNode_0206d804 *ScriptMapTree_Find(UnkNode_0206d804 **root, ScriptVariant *key) {
    UnkNode_0206d804 *n = *root;
    while (n != NULL) {
        if (!ScriptVariant_Less((UnkVar_0206c6fc *)&n->key, (UnkVar_0206c6fc *)key) && !ScriptVariant_Less((UnkVar_0206c6fc *)key, (UnkVar_0206c6fc *)&n->key)) {
            return n;
        }
        if (ScriptVariant_Less((UnkVar_0206c6fc *)&n->key, (UnkVar_0206c6fc *)key)) {
            n = n->right;
        } else {
            n = n->left;
        }
    }
    return n;
}

void ScriptGlobalTree_Insert(s32 p0, u8 *p1) {
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)p1 + 0x8) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = 0;
    *(u32 *)p1 = 0;
    ((s32 (*)(...))ScriptGlobalTree_InsertNode)(p0, p1, 0);
}

#pragma thumb reset

