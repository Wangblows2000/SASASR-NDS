// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkHandle_0206b2f8 {
    u32 v;
};
struct UnkVal_0206b2f8;
extern "C" void ScriptValue_AddRef(UnkHandle_0206b2f8 h, u32 type);
extern "C" void ScriptVariant_ctorCopy(UnkVal_0206b2f8 *dst, const UnkVal_0206b2f8 *src);
extern "C" void ScriptVariant_dtor(UnkVal_0206b2f8 *v);
typedef struct {
    u8 pad0[0xc];
    u32 *vals;
    u8 *types;
    u8 pad14[2];
    u16 top;
} UnkVm_0206b2f8;
#pragma always_inline on
static inline void GetType_0206b2f8(UnkVm_0206b2f8 *vm, s32 i, u32 *t) { *t = vm->types[i]; }
struct UnkVal_0206b2f8 {
    UnkHandle_0206b2f8 h;
    u32 type;
    UnkVal_0206b2f8(UnkVm_0206b2f8 *vm, s32 i) {
        s32 t;
        GetType_0206b2f8(vm, i, (u32 *)&t);
        h.v = vm->vals[i];
        type = t;
        ScriptValue_AddRef(h, t);
    }
    UnkVal_0206b2f8(const UnkVal_0206b2f8 &o) {
        ScriptVariant_ctorCopy(this, &o);
    }
};
struct UnkHandler_0206b2f8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual BOOL Step(UnkHandle_0206b2f8 h, UnkVal_0206b2f8 *a, UnkVal_0206b2f8 *key);
    virtual void Finish(UnkHandle_0206b2f8 h, UnkVal_0206b2f8 *a, UnkVal_0206b2f8 *b);
};
extern "C" UnkHandler_0206b2f8 *ScriptTypeHandler_Find(u32 type);
extern "C" void ScriptVm_PopN(UnkVm_0206b2f8 *vm, s32 n);
#pragma thumb on
static inline BOOL StepOne_0206b2f8(UnkHandler_0206b2f8 *h, UnkVm_0206b2f8 *vm, s32 idx, UnkVal_0206b2f8 &key) {
    UnkVal_0206b2f8 a(vm, idx);
    BOOL r = h->Step(key.h, &a, &key) == 0;
    ScriptVariant_dtor(&a);
    return r;
}
extern "C" void ScriptVm_SetNestedElement(UnkVm_0206b2f8 *vm, const UnkVal_0206b2f8 &k, s32 n) {
    UnkVal_0206b2f8 key(k);
    s32 idx = vm->top - 1;
    s32 i;
    s32 m = n - 1;
    for (i = 0; i < m; i++) {
        UnkHandler_0206b2f8 *h = ScriptTypeHandler_Find(key.type);
        if (StepOne_0206b2f8(h, vm, idx, key)) {
            goto done;
        }
        idx--;
    }
    {
        UnkHandler_0206b2f8 *h = ScriptTypeHandler_Find(key.type);
        UnkVal_0206b2f8 b(vm, idx);
        s32 j = idx - 1;
        UnkVal_0206b2f8 c(vm, j);
        h->Finish(key.h, &b, &c);
        ScriptVariant_dtor(&c);
        ScriptVariant_dtor(&b);
    }
done:
    ScriptVm_PopN(vm, n + 1);
    ScriptVariant_dtor(&key);
}
#pragma thumb reset
