// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w9/kroot.h"
#include "w9/ktab.h"

struct UnkHandle_0204c3b8 {
    u32 v;
};
struct UnkVal_0204c3b8 {
    UnkHandle_0204c3b8 h;
    u32 type;
};
struct UnkMsg_0204c3b8 {
    u8 pad0[0xc];
    u32 *args;
    u8 pad10[4];
    UnkVal_0204c3b8 out;
};

extern "C" {
extern void *gFrontEndParams;
extern char data_02108454[];
W9KRoot *FrontEndParams_GetMissionFile(void *p);
void *ParamFile_FindTableByKey(W9KRoot *r, u32 key);
void *ParamTable_FindRowByKey(void *s, u32 key);
void ScriptValue_AddRef(UnkHandle_0204c3b8 h, u32 type);
void ScriptVariant_Assign(UnkVal_0204c3b8 *dst, UnkVal_0204c3b8 *src);
void ScriptVariant_dtor(UnkVal_0204c3b8 *v);
u32 VMRefString_Create(const char *s);
void ScriptParams_GetMissionParam(void *self, UnkMsg_0204c3b8 *m);
}

#pragma thumb on

static inline W9KEnt *Lookup_0204c3b8(W9KRoot *root, u32 k0, u32 k1) {
    void *n = ParamFile_FindTableByKey(root, 0xf09346b6);
    if (n != 0) {
        W9KTab *t = (W9KTab *)ParamTable_FindRowByKey(n, k0);
        if (t != 0) {
            return W9KTab_Find(t, k1);
        }
    }
    return 0;
}

static inline void ValInitC_0204c3b8(UnkVal_0204c3b8 *v, u32 h, u32 t) {
    v->h.v = h;
    v->type = t;
    ScriptValue_AddRef(v->h, t);
}

void ScriptParams_GetMissionParam(void *self, UnkMsg_0204c3b8 *m) {
    u32 k0;
    u32 k1;
    u32 key;
    W9KRoot root;

    if (gFrontEndParams == 0) {
        return;
    }
    k0 = m->args[0];
    k1 = m->args[1];
    key = m->args[2];
    root = *FrontEndParams_GetMissionFile(gFrontEndParams);
    switch (key) {
    case 0xfbe46712: {
        UnkVal_0204c3b8 v;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 2;
        ScriptVariant_Assign(&m->out, &v);
        ScriptVariant_dtor(&v);
        break;
    }
    case 0x1e2a64fb: {
        UnkVal_0204c3b8 v;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign(&m->out, &v);
        ScriptVariant_dtor(&v);
        break;
    }
    case 0xb7459825: {
        UnkVal_0204c3b8 v;
        const char *s = data_02108454;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        if (e != 0) {
            s = (const char *)e->value;
        }
        ValInitC_0204c3b8(&v, VMRefString_Create(s) + 2, 5);
        ScriptVariant_Assign(&m->out, &v);
        ScriptVariant_dtor(&v);
        break;
    }
    case 0xd1c08cc0: {
        UnkVal_0204c3b8 v;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign(&m->out, &v);
        ScriptVariant_dtor(&v);
        break;
    }
    }
}

#pragma thumb reset
