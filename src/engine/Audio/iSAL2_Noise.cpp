// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL2_Noise.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"

extern "C" void _ZdlPv(void *p);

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

struct UnkStruct_0205b7a0_iSAL2_Noise_ctor {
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
};

#pragma thumb on

extern "C" UnkStruct_0205b7a0_iSAL2_Noise_ctor *iSAL2_Noise_ctor(UnkStruct_0205b7a0_iSAL2_Noise_ctor *o, s32 p1, s32 p2)
{
    u32 i;
    iSAL1_PlaybackItem_ctorName((u8 *)o, p1, p2);
    o->vt = iSAL2_Noise_vtable;
    o->f28 = ((s32 (*)(void *))Audio_HashString)(data_0210a128);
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

s32 iSAL2_Noise_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)iSAL2_Noise_vtable;
    if ((u32)(*(u32 *)((u8 *)p0 + 0x7c) - 0x1) <= (u32)1) {
        ((s32 (*)(...))*(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb4))(*(u32 *)((u8 *)p0 + 0x68), p0);
    }
    iSAL1_PlaybackItem_dtorBase((s32)p0);
    return (s32)p0;
}

s32 iSAL2_Noise_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)iSAL2_Noise_vtable;
    if ((u32)(*(u32 *)((u8 *)p0 + 0x7c) - 0x1) <= (u32)1) {
        ((s32 (*)(...))*(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb4))(*(u32 *)((u8 *)p0 + 0x68), p0);
    }
    iSAL1_PlaybackItem_dtorBase((s32)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

s32 iSAL2_Noise_dtorBase(u8 *p0) {
    *(u32 *)p0 = (u32)iSAL2_Noise_vtable;
    if ((u32)(*(u32 *)((u8 *)p0 + 0x7c) - 0x1) <= (u32)1) {
        ((s32 (*)(...))*(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb4))(*(u32 *)((u8 *)p0 + 0x68), p0);
    }
    iSAL1_PlaybackItem_dtorBase((s32)p0);
    return (s32)p0;
}

s32 iSAL2_Noise_Play(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x7c) = 1;
    ((s32 (*)(...))*(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb0))(*(u32 *)((u8 *)p0 + 0x68), p0, *(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb0));
    return 0;
}

s32 iSAL2_Noise_OnTimer(void) {
    return 0;
}

s32 iSAL2_Noise_Pause(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x7c) == 1) {
        *(u32 *)((u8 *)p0 + 0x7c) = 2;
        return 0;
    }
    return 1;
}

s32 iSAL2_Noise_Resume(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x7c) == 2) {
        *(u32 *)((u8 *)p0 + 0x7c) = 1;
        return 0;
    }
    return 1;
}

s32 iSAL2_Noise_Stop(u8 *p0) {
    if ((u32)(*(u32 *)((u8 *)p0 + 0x7c) - 0x1) <= (u32)1) {
        ((s32 (*)(...))*(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb4))(*(u32 *)((u8 *)p0 + 0x68), p0);
        *(u32 *)((u8 *)p0 + 0x7c) = 0;
        return 0;
    }
    return 1;
}

#pragma thumb reset

/* Polymorphic object with 64 vtable slots; slot N = byte offset N*4. */
#define W18_V8(a) virtual s32 v##a##0(); virtual s32 v##a##1(); virtual s32 v##a##2(); virtual s32 v##a##3(); \
    virtual s32 v##a##4(); virtual s32 v##a##5(); virtual s32 v##a##6(); virtual s32 v##a##7();
#define W18_VTABLE \
    W18_V8(0) W18_V8(1) W18_V8(2) W18_V8(3) W18_V8(4) W18_V8(5) W18_V8(6) W18_V8(7)

#pragma thumb on

struct UnkStruct_0205b90c {
    W18_VTABLE
    u8 pad4[0x7c - 4];
    s32 f7c;
    u32 f80;
    u32 f84;
    u8 pad88[0xa9 - 0x88];
    u8 fa9;
};

extern "C" {

s32 iSAL2_Noise_Update(UnkStruct_0205b90c *p, u32 dt) {
    ((void (*)(UnkStruct_0205b90c *, u32))iSAL1_PlaybackItem_Update)(p, dt);
    if (p->f7c == 1 && p->fa9) {
        p->f84 += dt;
        if (p->f84 >= p->f80) {
            p->v26();
            p->f84 = 0;
        }
    }
    return 1;
}

}

s32 iSAL2_Noise_SetTimerInterval(s32 p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x80) = p1;
    return 0;
}

s32 iSAL2_Noise_SetTimerEnabled(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0xa9) = p1;
    return 0;
}

s32 iSAL2_Noise_SetLoop(s32 p0, s32 p1) {
    *(u8 *)((u8 *)p0 + 0xa8) = p1;
    return 0;
}

s32 iSAL2_Noise_SetParameter(s32 p0, s32 p1, u8 *p2) {
    if ((u32)(s32)p1 >= (u32)8) {
        return 1;
    }
    *(u32 *)(((s32)p0 + ((s32)p1 << 2)) + 0x88) = *(u32 *)p2;
    return 0;
}

s32 iSAL2_Noise_IsPlaying(void) {
    return 0;
}

struct Obj_0205b984 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual void v0e(); /* 0x38 */
};

extern "C" {

s32 iSAL2_Noise_unk_0205b984(Obj_0205b984 *o) {
    ((s32 (*)(Obj_0205b984 *))iSAL1_PlaybackItem_unk_0205989c)(o);
    o->v0e();
    return 0;
}
}

#pragma thumb reset

