// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_0200ef1c {
    s32 x, y, z;
};

struct Obj_0200ef1c {
    u8 pad0[4];
    Vec_0200ef1c pos;
    s32 mtx[9];
    Vec_0200ef1c scale;
    u8 pad40[8];
    u8 f48;
    u8 f49;
};

extern "C" {
void func_020cc6a8(s32 *m);
BOOL func_0200ef1c(Obj_0200ef1c *o);
}

#pragma thumb on

static inline void SetV_0200ef1c(s32 *d, s32 x, s32 y, s32 z) {
    d[0] = x;
    d[1] = y;
    d[2] = z;
}

extern "C" BOOL func_0200ef1c(Obj_0200ef1c *o) {
    Vec_0200ef1c z;
    Vec_0200ef1c s;

    o->f48 = 1;
    o->f49 = 1;
    SetV_0200ef1c((s32 *)&z, 0, 0, 0);
    o->pos = z;
    SetV_0200ef1c((s32 *)&s, 0x1000, 0x1000, 0x1000);
    o->scale = s;
    func_020cc6a8(o->mtx);
    return TRUE;
}

#pragma thumb reset
