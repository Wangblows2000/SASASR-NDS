// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkHandle_0206b2f8 {
    u32 v;
};
struct UnkVal_0206b2f8 {
    UnkHandle_0206b2f8 h;
    u32 type;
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
typedef struct {
    u8 pad0[0xc];
    u32 *vals;
    u8 *types;
    u8 pad14[2];
    u16 top;
} UnkVm_0206b2f8;
extern "C" UnkHandler_0206b2f8 *func_02069ba4(u32 type);
extern "C" void func_0206c1e8(UnkHandle_0206b2f8 h, u32 type);
extern "C" void func_0206c770(UnkVal_0206b2f8 *dst, const UnkVal_0206b2f8 *src);
extern "C" void func_0206c784(UnkVal_0206b2f8 *v);
extern "C" void func_0206a708(UnkVm_0206b2f8 *vm, s32 n);
#pragma thumb on
static inline void ValInit_0206b2f8(UnkVal_0206b2f8 *v, u32 h, u32 t) {
    v->h.v = h;
    v->type = t;
    func_0206c1e8(v->h, t);
}

extern "C" void func_0206b2f8(UnkVm_0206b2f8 *vm, const UnkVal_0206b2f8 *k, s32 n) {
    UnkVal_0206b2f8 key;
    UnkVal_0206b2f8 b;
    UnkVal_0206b2f8 c;
    UnkVal_0206b2f8 a;
    s32 idx;
    s32 m;
    UnkHandler_0206b2f8 *h;
    BOOL stop;
    s32 i;
    func_0206c770(&key, k);
    idx = vm->top - 1;
    m = n - 1;
    for (i = 0; i < m; i++, idx--) {
        h = func_02069ba4(key.type);
        ValInit_0206b2f8(&a, vm->vals[idx], vm->types[idx]);
        stop = h->Step(key.h, &a, &key) == 0;
        func_0206c784(&a);
        if (stop) {
            goto done;
        }
    }
    {
        h = func_02069ba4(key.type);
        ValInit_0206b2f8(&b, vm->vals[idx], vm->types[idx]);
        {
            s32 j = idx - 1;
            ValInit_0206b2f8(&c, vm->vals[j], vm->types[j]);
        }
        h->Finish(key.h, &b, &c);
        func_0206c784(&c);
        func_0206c784(&b);
    }
done:
    func_0206a708(vm, n + 1);
    func_0206c784(&key);
}
#pragma thumb reset
