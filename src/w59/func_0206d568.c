// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkHandle_0206d568 {
    u32 v;
};
struct UnkVal_0206d568 {
    UnkHandle_0206d568 h;
    u32 type;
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
struct UnkArray_0206d568 {
    u8 pad0[8];
    u8 *types;
    u32 *vals;
    s32 count;
    UnkVal_0206d568 f14;
};
struct UnkHandler_0206d568 {
    u32 f0;
    u32 type;
};
extern "C" void *func_02053b88(u32 size, u32 x);
extern "C" void *func_02038334(u32 size, void *p);
extern "C" void func_0206c1e8(UnkHandle_0206d568 h, u32 type);
extern "C" void func_0206c784(UnkVal_0206d568 *v);
extern "C" void func_0206c61c(UnkVal_0206d568 *dst, UnkVal_0206d568 *src);
extern "C" UnkNode_0206d568 *func_0206d804(void *set, UnkVal_0206d568 *key);
extern "C" void func_0206d664(void *set, UnkNode_0206d568 *n);
#pragma thumb on
static inline void ValInitC_0206d568(UnkVal_0206d568 *v, u32 h, u32 t) {
    v->h.v = h;
    v->type = t;
    func_0206c1e8(*(UnkHandle_0206d568 *)&h, t);
}

static inline void ValInit_0206d568(UnkVal_0206d568 *v, u32 h, u32 t) {
    v->type = t;
    v->h.v = h;
    func_0206c1e8(v->h, t);
}

extern "C" BOOL func_0206d568(UnkHandler_0206d568 *self, UnkArray_0206d568 *src) {
    UnkVal_0206d568 k;
    UnkVal_0206d568 v;
    UnkVal_0206d568 tv;
    UnkTable_0206d568 *t;
    s32 i;
    if (src->count & 1) {
        return FALSE;
    }
    i = 0;
    t = (UnkTable_0206d568 *)func_02053b88(0x10, 0);
    {
        u32 *q = (u32 *)func_02038334(0x10, t);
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
        n = func_0206d804(t->f4, &k);
        if (n == 0) {
            UnkNode_0206d568 *nn = (UnkNode_0206d568 *)func_02053b88(0x20, 0);
            u32 *q = (u32 *)func_02038334(0x20, nn);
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
            func_0206c61c(&nn->key, &k);
            func_0206c61c(&nn->val, &v);
            func_0206d664(t->f4, nn);
            t->count++;
        } else {
            func_0206c61c(&n->val, &v);
        }
        func_0206c784(&v);
        func_0206c784(&k);
    }
    ValInit_0206d568(&tv, (u32)t, self->type);
    func_0206c61c(&src->f14, &tv);
    func_0206c784(&tv);
    return TRUE;
}
#pragma thumb reset
