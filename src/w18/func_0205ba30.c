// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205ba30 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a();
    virtual BOOL v1b(void *a);
};

struct UnkStruct_0205ba30 {
    u8 pad0[0x34];
    void *f34;
    s8 f38;
    u8 pad39[0x68 - 0x39];
    void *f68;
    u8 pad6c[0xcc - 0x6c];
    UnkObj_0205ba30 *fcc;
    u8 pad_d0[0xd4 - 0xd0];
    s32 fd4;
};

extern "C" {

BOOL func_02057ce4(void *mgr, UnkObj_0205ba30 **out);
void func_0205966c(UnkObj_0205ba30 *o, s32 a);
void func_02057d74(void *mgr, UnkObj_0205ba30 *o);

s32 func_0205ba30(UnkStruct_0205ba30 *p) {
    if (p->f68 == NULL) {
        return 1;
    }
    if (p->fcc != NULL) {
        return 1;
    }
    if (func_02057ce4(p->f68, &p->fcc)) {
        return 1;
    }
    if (p->fcc == NULL) {
        return 1;
    }
    func_0205966c(p->fcc, p->f38);
    if (p->fcc->v1b(p->f34)) {
        func_02057d74(p->f68, p->fcc);
        return 1;
    }
    p->fd4 = 1;
    return 0;
}

}

#pragma thumb reset
