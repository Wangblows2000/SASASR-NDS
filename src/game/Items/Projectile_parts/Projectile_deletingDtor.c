// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

extern "C" {
struct UnkClass_0201cc14 {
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
    virtual void v14(int);
};
struct UnkObj_0201cc14 {
    virtual void v0();
    virtual void v1();
};
struct UnkStruct_0201cc14_Projectile_deletingDtor {
    void *vt;
    u8 pad4[0x3c];
    UnkObj_0201cc14 *f40;
    u8 pad44[0x28];
    UnkObj_0201cc14 *f6c;
    u8 f70[4];
};
extern "C" u8 Projectile_vtable[];
extern "C" void *gMinimap;
extern "C" void Minimap_RemoveItem(void *, void *);
extern "C" void MinimapItem_dtor(void *);
extern "C" void Entity_dtorBase(void *);
extern "C" void _ZdlPv(void *);

static inline void Dtor_0201cc14(UnkStruct_0201cc14_Projectile_deletingDtor *p) {
    p->vt = Projectile_vtable;
    if (gMinimap != 0) {
        Minimap_RemoveItem(gMinimap, p->f70);
    }
    ((UnkClass_0201cc14 *)p)->v14(0);
    if (p->f6c != 0) {
        p->f6c->v1();
    }
    if (p->f40 != 0) {
        p->f40->v1();
    }
    p->f40 = 0;
    MinimapItem_dtor(p->f70);
    Entity_dtorBase(p);
}
}

#pragma thumb on
extern "C" UnkStruct_0201cc14_Projectile_deletingDtor *Projectile_deletingDtor(UnkStruct_0201cc14_Projectile_deletingDtor *p) {
    Dtor_0201cc14(p);
    _ZdlPv(p);
    return p;
}
#pragma thumb reset
