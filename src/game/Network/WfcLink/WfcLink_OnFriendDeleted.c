// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02044ba4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(u32 idx, u32 arg);
};

struct UnkSub_02044ba4 {
    u8 pad[0x28];
    UnkObj_02044ba4 *f28;
};

struct UnkStruct_02044ba4 {
    u8 pad0[0x31b2];
    u8 f31b2;
    u8 pad31b3[0x327c - 0x31b3];
    u8 *buf;
    u32 stride;
    u8 pad3284[0x3370 - 0x3284];
    UnkSub_02044ba4 *f3370;
};

struct UnkG_02044ba4 {
    u32 f0;
    UnkStruct_02044ba4 *f4;
};

extern "C" {

extern UnkG_02044ba4 sWfcLinkState;
void MI_CpuFill8(void *dst, s32 c, u32 n);

void WfcLink_OnFriendDeleted(u32 idx, u32 arg)
{
    UnkStruct_02044ba4 *o = sWfcLinkState.f4;
    if (o->f3370 != 0) {
        o->f3370->f28->v6(idx, arg);
    }
    MI_CpuFill8(o->buf + idx * o->stride, 0, o->stride);
    o->f31b2 = 1;
}

}

#pragma thumb reset
