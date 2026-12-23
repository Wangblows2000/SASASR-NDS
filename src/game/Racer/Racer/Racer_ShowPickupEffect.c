// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Vec_02029784 {
    fx32 x, y, z;
};

struct Blk_02029784 {
    s32 w[9];
};

struct Cam_02029784 {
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
    virtual void v14(s32 a);
    Vec_02029784 pos;
    Blk_02029784 blk;
};

struct UnkStruct_02029784 {
    u8 pad0[0x10];
    Blk_02029784 blk;
    u8 pad34[0x79c - 0x34];
    Cam_02029784 *f79c;
};

#pragma thumb on

extern "C" void Racer_ShowPickupEffect(UnkStruct_02029784 *p, const Vec_02029784 *v)
{
    p->f79c->pos = *v;
    p->f79c->blk = p->blk;
    p->f79c->v14(1);
}

#pragma thumb reset
