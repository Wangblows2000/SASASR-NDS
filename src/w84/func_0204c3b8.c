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
extern void *data_0211847c;
extern char data_02108454[];
W9KRoot *func_0204aedc(void *p);
void *func_0203afa0(W9KRoot *r, u32 key);
void *func_0203ae30(void *s, u32 key);
void func_0206c1e8(UnkHandle_0204c3b8 h, u32 type);
void func_0206c61c(UnkVal_0204c3b8 *dst, UnkVal_0204c3b8 *src);
void func_0206c784(UnkVal_0204c3b8 *v);
u32 func_0206c9c0(const char *s);
void func_0204c3b8(void *self, UnkMsg_0204c3b8 *m);
}

#pragma thumb on

static inline W9KEnt *Lookup_0204c3b8(W9KRoot *root, u32 k0, u32 k1) {
    void *n = func_0203afa0(root, 0xf09346b6);
    if (n != 0) {
        W9KTab *t = (W9KTab *)func_0203ae30(n, k0);
        if (t != 0) {
            return W9KTab_Find(t, k1);
        }
    }
    return 0;
}

static inline void ValInitC_0204c3b8(UnkVal_0204c3b8 *v, u32 h, u32 t) {
    v->h.v = h;
    v->type = t;
    func_0206c1e8(v->h, t);
}

void func_0204c3b8(void *self, UnkMsg_0204c3b8 *m) {
    u32 k0;
    u32 k1;
    u32 key;
    W9KRoot root;

    if (data_0211847c == 0) {
        return;
    }
    k0 = m->args[0];
    k1 = m->args[1];
    key = m->args[2];
    root = *func_0204aedc(data_0211847c);
    switch (key) {
    case 0xfbe46712: {
        UnkVal_0204c3b8 v;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 2;
        func_0206c61c(&m->out, &v);
        func_0206c784(&v);
        break;
    }
    case 0x1e2a64fb: {
        UnkVal_0204c3b8 v;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        func_0206c61c(&m->out, &v);
        func_0206c784(&v);
        break;
    }
    case 0xb7459825: {
        UnkVal_0204c3b8 v;
        const char *s = data_02108454;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        if (e != 0) {
            s = (const char *)e->value;
        }
        ValInitC_0204c3b8(&v, func_0206c9c0(s) + 2, 5);
        func_0206c61c(&m->out, &v);
        func_0206c784(&v);
        break;
    }
    case 0xd1c08cc0: {
        UnkVal_0204c3b8 v;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        func_0206c61c(&m->out, &v);
        func_0206c784(&v);
        break;
    }
    }
}

#pragma thumb reset
