// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVec_0205c198 {
    s32 x, y, z;
    UnkVec_0205c198(const UnkVec_0205c198 &o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkObj_0205c198 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual s32 v8(UnkVec_0205c198 a, UnkVec_0205c198 b);
};

struct UnkStruct_0205c198 {
    u8 pad0[0xcc];
    UnkObj_0205c198 *fcc;
    UnkObj_0205c198 *fd0;
};

extern "C" {

void func_020595e0(UnkStruct_0205c198 *p, UnkVec_0205c198 a, UnkVec_0205c198 b);
s32 func_02058a58(UnkObj_0205c198 *o);
s32 func_02059674(UnkObj_0205c198 *o);

s32 func_0205c198(UnkStruct_0205c198 *p, UnkVec_0205c198 a, UnkVec_0205c198 b) {
    func_020595e0(p, a, b);
    if (p->fcc != NULL) {
        switch (func_02058a58(p->fcc)) {
        case 0:
        case 2:
        case 3:
            return 1;
        case 1:
            return p->fcc->v8(a, b);
        }
    } else if (p->fd0 != NULL) {
        switch (func_02059674(p->fd0)) {
        case 0:
        case 2:
        case 3:
            return 1;
        case 1:
            return p->fd0->v8(a, b);
        }
    }
    return 0;
}

}

#pragma thumb reset
