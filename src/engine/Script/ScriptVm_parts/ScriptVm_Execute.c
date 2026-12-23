// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"
#include "libs/MSL/common/string.h"

struct UnkVm_0206b4d4;
struct UnkW_0206b4d4 { u32 w; };
struct UnkVal_0206b4d4;
struct UnkConsts_0206b4d4;
struct UnkVal_0206b4d4 {
    u32 v;
    u32 type;
    UnkVal_0206b4d4() {}
    inline UnkVal_0206b4d4(u32 x, u32 t);
    inline UnkVal_0206b4d4(UnkVm_0206b4d4 *vm, s32 i);
    inline UnkVal_0206b4d4(UnkVm_0206b4d4 *vm);
};

struct UnkCall_0206b4d4 {
    u32 x;
    u8 flag;
    u8 *types;
    u32 *vals;
    u32 nargs;
    UnkVal_0206b4d4 ret;
};

struct UnkConsts_0206b4d4 {
    u32 n;
    UnkVal_0206b4d4 items[1];
};

typedef struct {
    u8 pad0[0xc];
    s32 code;
    u8 pad10[0x18 - 0x10];
    s32 consts;
} UnkChunk_0206b4d4;

struct UnkVm_0206b4d4 {
    virtual void v0();
    virtual void v1();
    virtual void *Alloc(u32 size, const void *tag);
    virtual void Free(void *p);
    virtual void Call(UnkCall_0206b4d4 *ci);
    u8 *ip;
    UnkChunk_0206b4d4 *chunk;
    u32 *vals;
    u8 *types;
    u16 cap;
    u16 sp;
    u16 base;
    u8 pad1a[0x24 - 0x1a];
    s32 state;
};

struct UnkHandler_0206b4d4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BOOL Binary(UnkVm_0206b4d4 *vm, s32 op, UnkVal_0206b4d4 *a, UnkVal_0206b4d4 *b, UnkVal_0206b4d4 *res);
    virtual void v9();
    virtual BOOL Unary(UnkVm_0206b4d4 *vm, s32 op, UnkVal_0206b4d4 *a, UnkVal_0206b4d4 *res);
    virtual void v11();
    virtual void v12(u32 v, s32 *res);
    virtual void v13(u32 v, UnkVal_0206b4d4 *res);
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21(u32 v, UnkVal_0206b4d4 *k, UnkVal_0206b4d4 *res);
    virtual void v22();
    virtual void v23(u32 v, UnkVal_0206b4d4 *k);
    virtual void v24();
    virtual void v25(UnkCall_0206b4d4 *ci);
};

struct UnkNode_0206b4d4 {
    UnkNode_0206b4d4 *l;
    UnkNode_0206b4d4 *r;
    UnkNode_0206b4d4 *p;
    u32 fc;
    u32 color;
    u32 key;
    UnkVal_0206b4d4 val;
    UnkNode_0206b4d4(u32 k) {
        l = 0;
        r = 0;
        p = 0;
        fc = 0;
        color = 1;
        key = k;
        val.v = 0;
        val.type = 0;
    }
};

typedef void (*UnkFn_0206b4d4)(UnkVm_0206b4d4 *vm);

extern "C" {
void ScriptVm_SetNestedElement(UnkVm_0206b4d4 *vm, const UnkVal_0206b4d4 &k, s32 n);
}

struct UnkRow_0206b4d4 { UnkFn_0206b4d4 f[6]; };
extern UnkFn_0206b4d4 kScriptBinaryOps[][6][6];

#pragma always_inline on
static inline void GetType_0206b4d4(UnkVm_0206b4d4 *vm, s32 i, u32 *t) { *t = vm->types[i]; }
inline UnkVal_0206b4d4::UnkVal_0206b4d4(UnkVm_0206b4d4 *vm, s32 i)
{
    s32 t;
    GetType_0206b4d4(vm, i, (u32 *)&t);
    v = vm->vals[i];
    type = t;
    ((void (*)(UnkW_0206b4d4, u32))ScriptValue_AddRef)(*(UnkW_0206b4d4 *)this, t);
}

static inline void SetT_0206b4d4(u32 *d, u32 t) { *d = t; }
static inline void GetTopType_0206b4d4(UnkVm_0206b4d4 *vm, u32 *t) { *t = *(vm->types + vm->sp - 1); }
inline UnkVal_0206b4d4::UnkVal_0206b4d4(UnkVm_0206b4d4 *vm)
{
    s32 t;
    GetTopType_0206b4d4(vm, (u32 *)&t);
    v = *(vm->vals + vm->sp - 1);
    type = t;
    ((void (*)(UnkW_0206b4d4, u32))ScriptValue_AddRef)(*(UnkW_0206b4d4 *)this, t);
}

static inline void PopTo_0206b4d4(UnkVm_0206b4d4 *vm, UnkVal_0206b4d4 *dst)
{
    UnkVal_0206b4d4 v;
    s32 d;
    ((void (*)(UnkVal_0206b4d4 *, UnkVm_0206b4d4 *))ScriptVm_PopVariant)(&v, vm);
    SetT_0206b4d4((u32 *)&d, (u32)dst);
    ((void (*)(UnkVal_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVariant_Assign)((UnkVal_0206b4d4 *)d, &v);
    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&v);
}

static inline void Print_0206b4d4(UnkVm_0206b4d4 *vm, s32 i)
{
    UnkVal_0206b4d4 v(vm, i);
    ((void (*)(UnkVm_0206b4d4 *, UnkVal_0206b4d4 *))ScriptVm_PrintVariant)(vm, &v);
    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&v);
}

static inline void Get_0206b4d4(UnkVm_0206b4d4 *vm, UnkHandler_0206b4d4 *h, UnkVal_0206b4d4 *res)
{
    UnkVal_0206b4d4 k(vm);
    h->v21(*(vm->vals + vm->sp - 2), &k, res);
    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&k);
}

static inline void CallN_0206b4d4(UnkVm_0206b4d4 *vm, s32 i, s32 n)
{
    UnkVal_0206b4d4 v(vm, i);
    ScriptVm_SetNestedElement(vm, v, n);
    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&v);
}

static inline void Set_0206b4d4(UnkVm_0206b4d4 *vm, UnkHandler_0206b4d4 *h)
{
    UnkVal_0206b4d4 k(vm);
    h->v23(*(vm->vals + vm->sp - 2), &k);
    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&k);
}

static inline void PushInt_0206b4d4(UnkVm_0206b4d4 *vm, u32 x)
{
    UnkVal_0206b4d4 v(x, 4);
    ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &v);
    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&v);
}

inline UnkVal_0206b4d4::UnkVal_0206b4d4(u32 x, u32 t)
{
    s32 tt;
    SetT_0206b4d4((u32 *)&tt, t);
    v = x;
    type = tt;
    ((void (*)(UnkW_0206b4d4, u32))ScriptValue_AddRef)(*(UnkW_0206b4d4 *)this, tt);
}

inline void *operator new(unsigned long size, UnkVm_0206b4d4 *vm)
{
    return vm->Alloc(size, ((char *)data_0210bf64));
}

#pragma thumb on
#pragma opt_dead_assignments off
extern "C" s32 ScriptVm_Execute(UnkVm_0206b4d4 *vm, UnkVal_0206b4d4 *out, s32 a)
{
    UnkCall_0206b4d4 ci18;
    UnkCall_0206b4d4 ci34;
    s32 op;

    for (;;) {
        op = ScriptIp_ReadU8((u8 *)&vm->ip);
        if (op == 0) {
            break;
        }
        switch (op) {
        case 37:
            ScriptVm_Printf(vm, data_0210bf50);
            break;
        case 38:
            ScriptVm_Printf(vm, data_0210bf58, ScriptIp_ReadU32((s8 **)&vm->ip));
            break;
        case 1:
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, ScriptIp_ReadU32((s8 **)&vm->ip));
            break;
        case 2:
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushUint)(vm, ScriptIp_ReadU32((s8 **)&vm->ip));
            break;
        case 49:
            ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &(*(UnkVal_0206b4d4 *)&kScriptNil));
            break;
        case 9:
        case 88: {
            s32 idx;
            UnkVal_0206b4d4 *c;
            ((void (*)(UnkVm_0206b4d4 *))ScriptVm_GrowStack)(vm);
            if (op == 9) {
                idx = (u16)ScriptIp_ReadS16((s8 **)&vm->ip);
            } else {
                idx = ScriptIp_ReadU8((u8 *)&vm->ip);
            }
            c = &((UnkConsts_0206b4d4 *)((u8 *)vm->chunk + vm->chunk->consts))->items[idx];
            ((UnkW_0206b4d4 *)vm->vals)[vm->sp] = *(UnkW_0206b4d4 *)c;
            vm->types[vm->sp] = c->type;
            vm->sp++;
            break;
        }
        case 6:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PushStackValue)(vm, vm->sp - ScriptIp_ReadU32((s8 **)&vm->ip));
            break;
        case 7:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PushStackValue)(vm, vm->sp - ScriptIp_ReadU8((u8 *)&vm->ip));
            break;
        case 8:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PushStackValue)(vm, vm->sp - ScriptIp_ReadS16((s8 **)&vm->ip));
            break;
        case 41:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PushStackValue)(vm, ScriptIp_ReadS16((s8 **)&vm->ip));
            break;
        case 87:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PushStackValue)(vm, ScriptIp_ReadU8((u8 *)&vm->ip));
            break;
        case 47: {
            u32 key = ScriptIp_ReadU32((s8 **)&vm->ip);
            UnkNode_0206b4d4 *n = ((UnkNode_0206b4d4 * (*)(void *, u32 *))ScriptGlobalTree_Find)(sScriptGlobals, &key);
            if (n == 0) {
                n = new (vm) UnkNode_0206b4d4(key);
                ((void (*)(UnkVal_0206b4d4 *, s32))ScriptVariant_SetInt)(&n->val, 0);
                ((void (*)(void *, UnkNode_0206b4d4 *))ScriptGlobalTree_Insert)(sScriptGlobals, n);
            }
            ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &n->val);
            break;
        }
        case 10: {
            s32 n = ScriptIp_ReadU32((s8 **)&vm->ip);
            if (n > (s32)vm->vals[vm->base]) {
                ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, 0);
                break;
            }
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PushStackValue)(vm, vm->base + n);
            break;
        }
        case 11: {
            s32 n = ScriptIp_ReadU8((u8 *)&vm->ip);
            if (n > (s32)vm->vals[vm->base]) {
                ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, 0);
                break;
            }
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PushStackValue)(vm, vm->base + n);
            break;
        }
        case 12: {
            s32 n = ScriptIp_ReadS16((s8 **)&vm->ip);
            if (n > (s32)vm->vals[vm->base]) {
                ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, 0);
                break;
            }
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PushStackValue)(vm, vm->base + n);
            break;
        }
        case 3:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PushFloat)(vm, ScriptIp_ReadFloat((s8 **)&vm->ip));
            break;
        case 4: {
            u8 *s = vm->ip;
            u32 len = strlen((char *)s);
            ((void (*)(UnkVm_0206b4d4 *, u8 *))ScriptVm_PushConstString)(vm, s);
            ScriptIp_Skip((u8 *)&vm->ip, len + 1);
            break;
        }
        case 5:
            ((void (*)(UnkVm_0206b4d4 *, u8 *))ScriptVm_PushConstString)(vm, vm->ip + ScriptIp_ReadS16((s8 **)&vm->ip));
            break;
        case 43: {
            u8 *s = vm->ip;
            u32 len = strlen((char *)s);
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushRefString)(vm, ((s32 (*)(u8 *))VMRefString_Create)(s));
            ScriptIp_Skip((u8 *)&vm->ip, len + 1);
            break;
        }
        case 44:
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushRefString)(vm, ((s32 (*)(u8 *))VMRefString_Create)(vm->ip + ScriptIp_ReadS16((s8 **)&vm->ip)));
            break;
        case 54: case 55: case 56: case 57: case 58: case 59: case 60:
        case 61: case 62: case 63: case 64: case 65: case 66: case 67:
        case 68: case 69: case 70: case 71: case 72: case 73: case 74:
        case 75: case 76: case 77: case 78: case 79: case 80:
            op -= 54;
            goto arith;
        case 13:
            op = ScriptIp_ReadU8((u8 *)&vm->ip);
        arith:
            if (op < 9) {
                s32 t = vm->types[vm->sp - 1];
                UnkHandler_0206b4d4 *h = ((UnkHandler_0206b4d4 * (*)(u32))ScriptTypeHandler_Find)(t);
                if (h != 0) {
                    switch (op) {
                    case 2:
                        ScriptOp_ToFloat((s32)vm);
                        break;
                    case 3:
                        ScriptOp_ToInt((s32)vm);
                        break;
                    case 4:
                        ScriptOp_ToUint((s32)vm);
                        break;
                    case 5:
                        ScriptOp_ToString(vm);
                        break;
                    case 6:
                        ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 1);
                        ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &(*(UnkVal_0206b4d4 *)&kScriptNil));
                        break;
                    default: {
                        UnkVal_0206b4d4 x;
                        UnkVal_0206b4d4 res;
                        ((void (*)(UnkVal_0206b4d4 *, UnkVm_0206b4d4 *))ScriptVm_PopVariant)(&x, vm);
                        res.v = 0;
                        res.type = 0;
                        if (h->Unary(vm, op, &x, &res) == 0) {
                            ((void (*)(UnkVm_0206b4d4 *, s32, UnkVal_0206b4d4 *))ScriptVm_ReportUnaryError)(vm, op, &x);
                            ((void (*)(UnkVal_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVariant_Assign)(&res, &(*(UnkVal_0206b4d4 *)&kScriptNil));
                        }
                        ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &res);
                        ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&res);
                        ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&x);
                        break;
                    }
                    }
                } else {
                    UnkFn_0206b4d4 fn;
                    if (t > 5) {
                        t--;
                    }
                    {
                        UnkFn_0206b4d4 *row = ((UnkRow_0206b4d4 *)kScriptUnaryOps)[op].f;
                        fn = row[t];
                    }
                    if (fn != 0) {
                        fn(vm);
                    } else {
                        ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 1);
                        ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &(*(UnkVal_0206b4d4 *)&kScriptNil));
                    }
                }
            } else {
                u8 *tp = vm->types + vm->sp;
                s32 t1 = tp[-1];
                s32 t2 = tp[-2];
                UnkHandler_0206b4d4 *h1 = ((UnkHandler_0206b4d4 * (*)(u32))ScriptTypeHandler_Find)(t1);
                UnkHandler_0206b4d4 *h2;
                if (h1 != 0) {
                    UnkVal_0206b4d4 x;
                    UnkVal_0206b4d4 y;
                    UnkVal_0206b4d4 res;
                    ((void (*)(UnkVal_0206b4d4 *, UnkVm_0206b4d4 *))ScriptVm_PopVariant)(&x, vm);
                    ((void (*)(UnkVal_0206b4d4 *, UnkVm_0206b4d4 *))ScriptVm_PopVariant)(&y, vm);
                    res.v = 0;
                    res.type = 0;
                    if (h1->Binary(vm, op, &x, &y, &res) == 0) {
                        ((void (*)(UnkVm_0206b4d4 *, s32, UnkVal_0206b4d4 *, UnkVal_0206b4d4 *))ScriptVm_ReportBinaryError)(vm, op, &x, &y);
                        ((void (*)(UnkVal_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVariant_Assign)(&res, &(*(UnkVal_0206b4d4 *)&kScriptNil));
                    }
                    ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &res);
                    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&res);
                    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&y);
                    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&x);
                    break;
                }
                h2 = ((UnkHandler_0206b4d4 * (*)(u32))ScriptTypeHandler_Find)(t2);
                if (h2 != 0) {
                    UnkVal_0206b4d4 x;
                    UnkVal_0206b4d4 y;
                    UnkVal_0206b4d4 res;
                    ((void (*)(UnkVal_0206b4d4 *, UnkVm_0206b4d4 *))ScriptVm_PopVariant)(&x, vm);
                    ((void (*)(UnkVal_0206b4d4 *, UnkVm_0206b4d4 *))ScriptVm_PopVariant)(&y, vm);
                    res.v = 0;
                    res.type = 0;
                    if (h2->Binary(vm, op, &x, &y, &res) == 0) {
                        ((void (*)(UnkVm_0206b4d4 *, s32, UnkVal_0206b4d4 *, UnkVal_0206b4d4 *))ScriptVm_ReportBinaryError)(vm, op, &x, &y);
                        ((void (*)(UnkVal_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVariant_Assign)(&res, &(*(UnkVal_0206b4d4 *)&kScriptNil));
                    }
                    ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &res);
                    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&res);
                    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&y);
                    ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&x);
                    break;
                }
                {
                    UnkFn_0206b4d4 fn;
                    if (t1 > 5) {
                        t1--;
                    }
                    if (t2 > 5) {
                        t2--;
                    }
                    {
                        UnkFn_0206b4d4 (*tab)[6] = kScriptBinaryOps[op];
                        UnkFn_0206b4d4 *row = tab[t1];
                        fn = (row - 9 * 36)[t2];
                    }
                    if (fn != 0) {
                        fn(vm);
                    } else {
                        ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 2);
                        ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &(*(UnkVal_0206b4d4 *)&kScriptNil));
                    }
                }
            }
            break;
        case 14:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopToStackSlot)(vm, vm->sp - ScriptIp_ReadU32((s8 **)&vm->ip));
            break;
        case 15:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopToStackSlot)(vm, vm->sp - ScriptIp_ReadU8((u8 *)&vm->ip));
            break;
        case 16:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopToStackSlot)(vm, vm->sp - ScriptIp_ReadS16((s8 **)&vm->ip));
            break;
        case 39:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopToStackSlot)(vm, ScriptIp_ReadS16((s8 **)&vm->ip));
            break;
        case 45: {
            u32 key = ScriptIp_ReadU32((s8 **)&vm->ip);
            UnkNode_0206b4d4 *n = ((UnkNode_0206b4d4 * (*)(void *, u32 *))ScriptGlobalTree_Find)(sScriptGlobals, &key);
            if (n == 0) {
                n = new (vm) UnkNode_0206b4d4(key);
                ((void (*)(void *, UnkNode_0206b4d4 *))ScriptGlobalTree_Insert)(sScriptGlobals, n);
            }
            PopTo_0206b4d4(vm, &n->val);
            break;
        }
        case 18:
        case 50: {
            s32 nargs = ScriptIp_ReadU8((u8 *)&vm->ip);
            u32 x = (u16)ScriptIp_ReadS16((s8 **)&vm->ip);
            BOOL flag = TRUE;
            s32 base;
            if (vm->state == 2) {
                flag = FALSE;
            }
            if (op == 50) {
                s32 p = ScriptIp_ReadS16((s8 **)&vm->ip);
                ((void (*)(UnkVm_0206b4d4 *, s32, s32))ScriptVm_SetSourceLine)(vm, p, ScriptIp_ReadS16((s8 **)&vm->ip));
            }
            if (flag) {
                base = vm->sp - nargs;
            } else {
                base = ((s32 (*)(UnkVm_0206b4d4 *))ScriptVm_PopUint)(vm);
            }
            vm->state = 4;
            ci18.ret.v = 0;
            ci18.ret.type = 0;
            ci18.flag = flag;
            ci18.x = x;
            ci18.types = vm->types + base;
            ci18.vals = vm->vals + base;
            ci18.nargs = nargs;
            vm->Call(&ci18);
            if ((u32)(vm->state - 2) <= 1) {
                if (vm->state == 2) {
                    ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushUint)(vm, base);
                    if (op == 50) {
                        ScriptIp_Skip((u8 *)&vm->ip, -8);
                    } else {
                        ScriptIp_Skip((u8 *)&vm->ip, -4);
                    }
                }
                if (a != 7 && ci18.ret.type != a) {
                    s32 i;
                    ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &ci18.ret);
                    ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_ConvertTop)(vm, a);
                    i = vm->sp - 1;
                    ((void (*)(UnkVal_0206b4d4 *, u32 *, u32))ScriptVariant_SetValue)(out, &vm->vals[i], vm->types[i]);
                    ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 1);
                } else {
                    ((void (*)(UnkVal_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVariant_Assign)(out, &ci18.ret);
                }
                ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&ci18.ret);
                return 0;
            }
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, vm->sp - base);
            ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &ci18.ret);
            ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&ci18.ret);
            break;
        }
        case 20: {
            BOOL c = ScriptVm_PopBool(vm);
            s32 off = ScriptIp_ReadS16((s8 **)&vm->ip);
            if (c == 0) {
                ScriptIp_Skip((u8 *)&vm->ip, off);
            }
            break;
        }
        case 19: {
            BOOL c = ScriptVm_PopBool(vm);
            s32 off = ScriptIp_ReadS16((s8 **)&vm->ip);
            if (c != 0) {
                ScriptIp_Skip((u8 *)&vm->ip, off);
            }
            break;
        }
        case 21:
            ScriptIp_Skip((u8 *)&vm->ip, ScriptIp_ReadS16((s8 **)&vm->ip));
            break;
        case 22: {
            s32 n = ScriptIp_ReadU8((u8 *)&vm->ip);
            s32 b = vm->sp - n;
            s32 i;
            for (i = 0; i < n; i++) {
                Print_0206b4d4(vm, b + i);
            }
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, n);
            break;
        }
        case 23:
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, 0);
            break;
        case 24:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 1);
            break;
        case 25:
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, ScriptIp_ReadU8((u8 *)&vm->ip) + 1);
            break;
        case 26:
        case 52: {
            s32 nargs = ScriptIp_ReadU8((u8 *)&vm->ip);
            s32 target = ScriptIp_ReadU32((s8 **)&vm->ip);
            if (op == 52) {
                s32 p = ScriptIp_ReadS16((s8 **)&vm->ip);
                ((void (*)(UnkVm_0206b4d4 *, s32, s32))ScriptVm_SetSourceLine)(vm, p, ScriptIp_ReadS16((s8 **)&vm->ip));
            }
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, vm->ip - ((u8 *)vm->chunk + vm->chunk->code));
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, vm->base);
            vm->base = vm->sp - 3 - nargs;
            vm->vals[*(volatile u16 *)&vm->base] = nargs;
            vm->types[vm->base] = 2;
            ScriptIp_Skip((u8 *)&vm->ip, target);
            break;
        }
        case 27:
        case 89: {
            s32 n;
            u32 *vals = vm->vals;
            int f = vm->base + vals[vm->base] + 1;
            if (vals[f] == 0) {
                s32 i;
                vm->state = vals[f + 1];
                ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_ConvertTop)(vm, a);
                i = vm->sp - 1;
                ((void (*)(UnkVal_0206b4d4 *, u32 *, u32))ScriptVariant_SetValue)(out, &vm->vals[i], vm->types[i]);
                n = vm->sp - vm->base;
                if (vm->state != 0) {
                    s32 pc = vm->vals[f + 2];
                    vm->base = vm->vals[f + 3];
                    ((void (*)(u8 **, u8 *))ScriptIp_Set)(&vm->ip, (u8 *)vm->chunk + vm->chunk->code + pc);
                }
                ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, n);
                return 1;
            } else {
                UnkVal_0206b4d4 r;
                s32 pc;
                s32 b;
                r.v = 0;
                r.type = 0;
                ((void (*)(UnkVal_0206b4d4 *, u32 *, u32))ScriptVariant_SetValue)(&r, &vals[vm->sp - 1], vm->types[vm->sp - 1]);
                vals = (u32 *)((u8 *)vm->vals + f * 4);
                pc = vals[0];
                b = vals[1];
                ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, vm->sp - vm->base);
                ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &r);
                vm->base = b;
                ((void (*)(u8 **, u8 *))ScriptIp_Set)(&vm->ip, (u8 *)vm->chunk + vm->chunk->code + pc);
                ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&r);
            }
            break;
        }
        case 29:
        case 51: {
            s32 i;
            if (op == 51) {
                s32 p = ScriptIp_ReadS16((s8 **)&vm->ip);
                ((void (*)(UnkVm_0206b4d4 *, s32, s32))ScriptVm_SetSourceLine)(vm, p, ScriptIp_ReadS16((s8 **)&vm->ip));
            }
            i = vm->sp - 1;
            ((void (*)(UnkVal_0206b4d4 *, u32 *, u32))ScriptVariant_SetValue)(out, &vm->vals[i], vm->types[i]);
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 1);
            vm->state = 1;
            return 0;
        }
        case 28:
        case 53: {
            s32 n = ScriptIp_ReadU8((u8 *)&vm->ip);
            ScriptIp_ReadU32((s8 **)&vm->ip);
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, n);
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, 0);
            if (op == 53) {
                ScriptIp_Skip((u8 *)&vm->ip, 4);
            }
            break;
        }
        case 30: {
            s32 r = ((s32 (*)(UnkVm_0206b4d4 *))ScriptVm_PopInt)(vm);
            if (r < 0) {
                ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &(*(UnkVal_0206b4d4 *)&kScriptNil));
            } else if (r >= (s32)vm->vals[vm->base]) {
                ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &(*(UnkVal_0206b4d4 *)&kScriptNil));
            } else {
                ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PushStackValue)(vm, vm->base + r + 1);
            }
            break;
        }
        case 34: {
            s32 t;
            UnkVal_0206b4d4 tmp;
            UnkHandler_0206b4d4 *h;
            ci34.ret.v = 0;
            ci34.ret.type = 0;
            t = ScriptIp_ReadU8((u8 *)&vm->ip);
            ci34.x = ScriptIp_ReadU8((u8 *)&vm->ip);
            ci34.nargs = ScriptIp_ReadU32((s8 **)&vm->ip);
            tmp.v = 0;
            tmp.type = 0;
            h = ((UnkHandler_0206b4d4 * (*)(u32))ScriptTypeHandler_Find)(t);
            if (h != 0) {
                ci34.flag = 1;
                ci34.types = vm->types + (vm->sp - ci34.nargs);
                ci34.vals = vm->vals + (vm->sp - ci34.nargs);
                h->v25(&ci34);
            }
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, ci34.nargs);
            ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &ci34.ret);
            ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&tmp);
            ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&ci34.ret);
            break;
        }
        case 35: {
            UnkHandler_0206b4d4 *h = ((UnkHandler_0206b4d4 * (*)(u32))ScriptTypeHandler_Find)(*(vm->types + vm->sp - 2));
            if (h != 0) {
                UnkVal_0206b4d4 res;
                res.v = 0;
                res.type = 0;
                Get_0206b4d4(vm, h, &res);
                ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 2);
                ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &res);
                ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&res);
            } else {
                ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 1);
            }
            break;
        }
        case 36: {
            s32 n = ScriptIp_ReadU8((u8 *)&vm->ip);
            s32 i = vm->sp - ScriptIp_ReadS16((s8 **)&vm->ip);
            CallN_0206b4d4(vm, i, n);
            break;
        }
        case 40: {
            s32 n = ScriptIp_ReadU8((u8 *)&vm->ip);
            s32 i = ScriptIp_ReadS16((s8 **)&vm->ip);
            CallN_0206b4d4(vm, i, n);
            break;
        }
        case 46: {
            s32 n = ScriptIp_ReadU8((u8 *)&vm->ip);
            u32 key = ScriptIp_ReadU32((s8 **)&vm->ip);
            UnkNode_0206b4d4 *nd = ((UnkNode_0206b4d4 * (*)(void *, u32 *))ScriptGlobalTree_Find)(sScriptGlobals, &key);
            if (nd == 0) {
                nd = new (vm) UnkNode_0206b4d4(key);
                ((void (*)(UnkVal_0206b4d4 *, s32))ScriptVariant_SetInt)(&nd->val, 0);
                ((void (*)(void *, UnkNode_0206b4d4 *))ScriptGlobalTree_Insert)(sScriptGlobals, nd);
            }
            ScriptVm_SetNestedElement(vm, nd->val, n);
            break;
        }
        case 31: {
            s32 r = 1;
            UnkHandler_0206b4d4 *h = ((UnkHandler_0206b4d4 * (*)(u32))ScriptTypeHandler_Find)(*(vm->types + vm->sp - 1));
            if (h != 0) {
                h->v12(*(vm->vals + vm->sp - 1), &r);
            }
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 1);
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, r);
            break;
        }
        case 90: {
            UnkVal_0206b4d4 res;
            UnkHandler_0206b4d4 *h;
            res.v = 0;
            res.type = 0;
            h = ((UnkHandler_0206b4d4 * (*)(u32))ScriptTypeHandler_Find)(*(vm->types + vm->sp - 1));
            if (h != 0) {
                h->v13(*(vm->vals + vm->sp - 1), &res);
            }
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 1);
            ((void (*)(UnkVm_0206b4d4 *, const UnkVal_0206b4d4 *))ScriptVm_PushVariant)(vm, &res);
            ((void (*)(UnkVal_0206b4d4 *))ScriptVariant_dtor)(&res);
            break;
        }
        case 42: {
            UnkHandler_0206b4d4 *h = ((UnkHandler_0206b4d4 * (*)(u32))ScriptTypeHandler_Find)(*(vm->types + vm->sp - 2));
            if (h != 0) {
                Set_0206b4d4(vm, h);
            }
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 2);
            break;
        }
        case 32: {
            s32 t = *(vm->types + vm->sp - 1);
            if (t == 6) {
                t = 5;
            }
            ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, 1);
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, t);
            break;
        }
        case 81: {
            s32 x = (s8)ScriptIp_ReadU8((u8 *)&vm->ip);
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, x);
            break;
        }
        case 82:
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, ScriptIp_ReadS16((s8 **)&vm->ip));
            break;
        case 83: {
            s32 x = (u8)ScriptIp_ReadU8((u8 *)&vm->ip);
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, x);
            break;
        }
        case 84: {
            s32 x = (u16)ScriptIp_ReadS16((s8 **)&vm->ip);
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, x);
            break;
        }
        case 85: {
            s32 x = (u8)ScriptIp_ReadU8((u8 *)&vm->ip);
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushUint)(vm, x);
            break;
        }
        case 86: {
            s32 x = (u16)ScriptIp_ReadS16((s8 **)&vm->ip);
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushUint)(vm, x);
            break;
        }
        case 91:
        case 92: {
            s32 nargs = ScriptIp_ReadU8((u8 *)&vm->ip);
            s32 addr;
            if (op == 92) {
                s32 p = ScriptIp_ReadS16((s8 **)&vm->ip);
                ((void (*)(UnkVm_0206b4d4 *, s32, s32))ScriptVm_SetSourceLine)(vm, p, ScriptIp_ReadS16((s8 **)&vm->ip));
            }
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, vm->ip - ((u8 *)vm->chunk + vm->chunk->code));
            ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, vm->base);
            vm->base = vm->sp - 3 - nargs;
            vm->vals[*(volatile u16 *)&vm->base] = nargs;
            addr = -1;
            switch (*(vm->types + vm->base - 1)) {
            case 5:
            case 6:
                addr = ((s32 (*)(UnkVm_0206b4d4 *, u32))ScriptVm_FindFunction)(vm, *(vm->vals + vm->base - 1));
                break;
            case 2:
            case 3:
            case 4:
                addr = ((s32 (*)(UnkVm_0206b4d4 *, u32))ScriptVm_FindFunctionByKey)(vm, *(vm->vals + vm->base - 1));
                break;
            }
            if (addr != -1) {
                ((void (*)(u8 **, u8 *))ScriptIp_Set)(&vm->ip, (u8 *)vm->chunk + addr + vm->chunk->code);
            } else {
                ((void (*)(UnkVm_0206b4d4 *, s32))ScriptVm_PushInt)(vm, 0);
            }
            break;
        }
        case 93:
            PushInt_0206b4d4(vm, ScriptIp_ReadU32((s8 **)&vm->ip));
            break;
        }
    }
    switch (a) {
    case 0:
    case 2:
    case 4:
    case 7:
    default:
        ((void (*)(UnkVal_0206b4d4 *, s32))ScriptVariant_SetInt)(out, 0);
        break;
    case 1:
        ((void (*)(UnkVal_0206b4d4 *, s32))ScriptVariant_SetFloat)(out, 0);
        break;
    case 3:
        ((void (*)(UnkVal_0206b4d4 *, s32))ScriptVariant_SetUint)(out, 0);
        break;
    case 5:
    case 6:
        ((void (*)(UnkVal_0206b4d4 *, void *))ScriptVariant_SetConstString)(out, data_0210bf70);
        break;
    }
    {
        s32 base = vm->base;
        u32 *vals = vm->vals;
        vm->state = vals[(u32)(base + vals[base] + 2)];
        ((void (*)(UnkVm_0206b4d4 *, u32))ScriptVm_PopN)(vm, vm->sp - base);
    }
    return 1;
}
#pragma thumb reset
