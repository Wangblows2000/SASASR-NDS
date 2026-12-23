// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205ccd8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void v14();
};

struct UnkData_0205ccd8 {
    u8 pad0[0x28];
    UnkObj_0205ccd8 *f28;
};

struct UnkNode_0205ccd8 {
    UnkData_0205ccd8 *data;
    UnkNode_0205ccd8 *next;
};

struct UnkStruct_0205ccd8 {
    u8 pad0[0xac];
    u32 fac;
    UnkNode_0205ccd8 *head;
    UnkNode_0205ccd8 *cur;
    UnkNode_0205ccd8 *prev;
    s32 fbc;
    u8 fc0;
    u8 pad_c1[0xc8 - 0xc1];
    s32 fc8;
};

#define W18_ITER_T UnkStruct_0205ccd8
#define W18_NODE_T UnkNode_0205ccd8
#define W18_DATA_T UnkData_0205ccd8
#include <w18/iterlist.h>

extern "C" {

void iSAL2_Noise_Stop(UnkStruct_0205ccd8 *p);

void iSAL2_SounderGroup_Stop(UnkStruct_0205ccd8 *p) {
    W18Iter_Reset(p);
    while (W18Iter_Next(p)) {
        UnkData_0205ccd8 *d = W18Iter_Get(p);
        if (d != NULL && d->f28 != NULL) {
            d->f28->v14();
        }
    }
    if (p->fc8 == 3) {
        p->fc0 = 0;
    } else if (p->fc8 == 2 && p->fc0 == 1) {
        p->fbc = 0;
    }
    iSAL2_Noise_Stop(p);
}

}

#pragma thumb reset
