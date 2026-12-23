// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Fx_0205b7a0 {
    s32 v;
    Fx_0205b7a0() {}
    Fx_0205b7a0(s32 a) : v(a) {}
    Fx_0205b7a0 &operator=(const Fx_0205b7a0 &o) { v = o.v; return *this; }
};

struct Vec_0205b7a0 {
    Fx_0205b7a0 x, y, z;
    Vec_0205b7a0() {}
    Vec_0205b7a0(s32 a, s32 b, s32 c) : x(a), y(b), z(c) {}
};

typedef struct {
    void *vt;
    u8 pad4[0x24];
    s32 f28;
    u8 pad2c[0x10];
    s32 f3c;
    Vec_0205b7a0 f40;
    Vec_0205b7a0 f4c;
    u8 pad58[8];
    s32 f60;
    u8 pad64[0xa];
    u16 f6e;
    u8 pad70[0xc];
    s32 f7c;
    s32 f80;
    s32 f84;
    s32 f88[8];
    u8 fa8;
    u8 fa9;
} UnkStruct_0205b7a0;

extern "C" {
extern u8 iSAL2_Noise_vtable[];
extern u8 data_0210a128[];
void iSAL1_PlaybackItem_ctorName(UnkStruct_0205b7a0 *o, s32 p1, s32 p2);
s32 Audio_HashString(void *name);
}

#pragma thumb on

extern "C" UnkStruct_0205b7a0 *iSAL2_Noise_ctor(UnkStruct_0205b7a0 *o, s32 p1, s32 p2)
{
    u32 i;
    iSAL1_PlaybackItem_ctorName(o, p1, p2);
    o->vt = iSAL2_Noise_vtable;
    o->f28 = Audio_HashString(data_0210a128);
    o->fa9 = 0;
    o->f84 = 0;
    o->f80 = 1000;
    o->f7c = 0;
    for (i = 0; i < 8; i++) {
        *(s32 *)((u8 *)o + i * 4 + 0x88) = 0;
    }
    o->f6e = 0;
    o->f3c = 0x1000;
    o->f60 = 0;
    o->f40 = Vec_0205b7a0(0, 0, 0);
    o->f4c = Vec_0205b7a0(0, 0, 0);
    o->fa8 = 0;
    return o;
}
#pragma thumb reset
