// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w18/vobj.h"

#pragma thumb on

struct UnkObj_0205d814 {
    W18_VTABLE
};

struct UnkData_0205d814 {
    u8 pad0[0x28];
    UnkObj_0205d814 *f28;
};

struct UnkNode_0205d814 {
    UnkData_0205d814 *data;
    UnkNode_0205d814 *next;
};

struct UnkStruct_0205d814 {
    u8 pad0[0xac];
    u32 fac;
    UnkNode_0205d814 *head;
    UnkNode_0205d814 *cur;
    UnkNode_0205d814 *prev;
    UnkObj_0205d814 *fbc;
    s32 fc0;
};

#define W18_ITER_T UnkStruct_0205d814
#define W18_NODE_T UnkNode_0205d814
#define W18_DATA_T UnkData_0205d814
#include <w18/iterlist.h>

extern "C" {

s32 iSAL2_SounderGroup_PlayChain(UnkStruct_0205d814 *p) {
    p->fc0 = 0;
    W18Iter_Reset(p);
    while (W18Iter_Next(p)) {
        UnkData_0205d814 *d = W18Iter_Get(p);
        if (d != NULL && d->f28 != NULL) {
            d->f28->v16();
        }
    }
    W18Iter_Reset(p);
    while (W18Iter_Next(p)) {
        UnkData_0205d814 *d = W18Iter_Get(p);
        if (d != NULL) {
            UnkObj_0205d814 *o = d->f28;
            p->fbc = o;
            if (o != NULL) {
                p->fc0++;
                return o->v15();
            }
        }
    }
    return 1;
}

}

#pragma thumb reset
