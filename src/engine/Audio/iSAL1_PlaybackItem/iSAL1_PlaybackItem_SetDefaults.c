// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Fx_02059538 {
    s32 v;
    Fx_02059538() {}
    Fx_02059538(s32 a) : v(a) {}
    Fx_02059538 &operator=(const Fx_02059538 &o) { v = o.v; return *this; }
};

struct Vec_02059538 {
    Fx_02059538 x, y, z;
    Vec_02059538() {}
    Vec_02059538(s32 a, s32 b, s32 c) : x(a), y(b), z(c) {}
};

typedef struct {
    u8 pad0[0x30];
    s32 f30;
    s32 f34;
    u8 f38;
    u8 pad39[3];
    s32 f3c;
    Vec_02059538 f40;
    Vec_02059538 f4c;
    s32 f58;
    s32 f5c;
    s32 f60;
    s32 f64;
    u8 pad68[4];
    u16 f6c;
    u16 f6e;
    u8 f70;
    u8 f71;
    u8 f72;
    u8 f73;
    u8 f74;
    u8 f75;
    u8 pad76[2];
    s32 f78;
} UnkStruct_02059538;

#pragma thumb on
#pragma opt_propagation off

extern "C" void iSAL1_PlaybackItem_SetDefaults(UnkStruct_02059538 *o)
{
    fx32 one;
    o->f38 = 1;
    o->f6e = 0;
    one = 0x1000;
    o->f70 = 0;
    o->f71 = 0;
    o->f72 = 0;
    o->f73 = 0;
    o->f74 = 0;
    o->f75 = 0;
    o->f58 = 0xa000;
    o->f5c = 0x64000;
    o->f3c = one;
    o->f40 = Vec_02059538(0, 0, 0);
    o->f4c = Vec_02059538(0, 0, 0);
    o->f60 = 0;
    o->f30 = 0;
    o->f6c = 0;
    o->f64 = one;
    o->f78 = 0;
    o->f34 = 0;
}
#pragma thumb reset
