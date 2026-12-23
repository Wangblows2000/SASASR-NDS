// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkVec_0205d214 {
    s32 x, y, z;
    UnkVec_0205d214(const UnkVec_0205d214 &o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkObj_0205d214 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual s32 v8(UnkVec_0205d214 a, UnkVec_0205d214 b);
};

struct UnkData_0205d214 {
    u8 pad0[0x28];
    UnkObj_0205d214 *f28;
};

struct UnkNode_0205d214 {
    UnkData_0205d214 *data;
    UnkNode_0205d214 *next;
};

struct UnkStruct_0205d214 {
    u8 pad0[0xac];
    u32 fac;
    UnkNode_0205d214 *head;
    UnkNode_0205d214 *cur;
    UnkNode_0205d214 *prev;
};

#define W18_ITER_T UnkStruct_0205d214
#define W18_NODE_T UnkNode_0205d214
#define W18_DATA_T UnkData_0205d214
#include <w18/iterlist.h>

extern "C" {

void iSAL1_PlaybackItem_SetPosition(UnkStruct_0205d214 *p, UnkVec_0205d214 a, UnkVec_0205d214 b);

s32 iSAL2_SounderGroup_SetPosition(UnkStruct_0205d214 *p, UnkVec_0205d214 a, UnkVec_0205d214 b) {
    iSAL1_PlaybackItem_SetPosition(p, a, b);
    W18Iter_Reset(p);
    while (W18Iter_Next(p)) {
        UnkData_0205d214 *d = W18Iter_Get(p);
        if (d != NULL && d->f28 != NULL) {
            d->f28->v8(a, b);
        }
    }
    return 0;
}

}

#pragma thumb reset
