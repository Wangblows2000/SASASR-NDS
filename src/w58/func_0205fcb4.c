// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_0205fcb4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void v6();
};

struct UnkStruct_0205fcb4 {
    UnkObj_0205fcb4 *f0;
    u8 pad4[0x34 - 4];
    void *f34;
    u8 pad38[0x58 - 0x38];
    void *f58;
    void **f5c;
    void **f60;
    void *f64;
    void *f68;
    void *f6c;
    void *f70[2];
    u8 pad78[0x94 - 0x78];
    void *f94;
    u8 pad98[0xa4 - 0x98];
    u32 fa4;
};

extern "C" {

void func_0203c92c(void *p);

static inline void Free_0205fcb4(void **pp) {
    if (*pp != NULL) {
        func_0203c92c(*pp);
    }
    *pp = 0;
}

void func_0205fcb4(UnkStruct_0205fcb4 *p) {
    s32 i;
    if (p->f0 != NULL) {
        p->f0->v6();
        if (p->f0 != NULL) {
            p->f0->v1();
        }
    }
    func_0203c92c(p->f34);
    if (p->f5c != NULL) {
        for (i = 0; i < p->fa4; i++) {
            func_0203c92c(p->f5c[i]);
        }
        func_0203c92c(p->f5c);
    }
    if (p->f60 != NULL) {
        for (i = 0; i < p->fa4; i++) {
            func_0203c92c(p->f60[i]);
        }
        func_0203c92c(p->f60);
    }
    if (p->f64 != NULL) {
        func_0203c92c(p->f64);
    }
    if (p->f68 != NULL) {
        func_0203c92c(p->f68);
    }
    if (p->f6c != NULL) {
        func_0203c92c(p->f6c);
    }
    for (i = 0; i < 2; i++) {
        Free_0205fcb4(&p->f70[i]);
    }
    if (p->f94 != NULL) {
        func_0203c92c(p->f94);
    }
    if (p->f58 != NULL) {
        func_0203c92c(p->f58);
    }
    p->f0 = 0;
    p->f5c = 0;
    p->f60 = 0;
    p->f68 = 0;
    p->f6c = 0;
    p->f64 = 0;
    p->f58 = 0;
    p->f94 = 0;
}

}
