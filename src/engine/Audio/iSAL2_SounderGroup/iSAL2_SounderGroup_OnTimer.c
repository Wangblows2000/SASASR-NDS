// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w87/sndgrp.h>
#include <w18/vobj.h>

#pragma thumb on

struct UnkEnt_0205cb24 {
    u32 f0;
    u8 f4;
    u8 pad5[0x23];
    W87Voice *f28;
};

struct UnkNode_0205cb24 {
    UnkEnt_0205cb24 *data;
    UnkNode_0205cb24 *next;
};

struct UnkStruct_0205cb24 {
    W18_VTABLE
    u8 pad4[0x2c];
    s32 f30;
    u8 pad34[4];
    s8 f38;
    u8 pad39[7];
    W87Vec f40;
    W87Vec f4c;
    s32 f58;
    s32 f5c;
    s32 f60;
    u8 pad64[0xa];
    u16 f6e;
    u8 pad70[0xc];
    s32 f7c;
    u8 pad80[0x2c];
    s32 fac;
    UnkNode_0205cb24 *head;
    UnkNode_0205cb24 *cur;
    UnkNode_0205cb24 *prev;
    W87Voice *fbc;
    u32 fc0;
    u8 padc4[4];
    s32 fc8;
};

#define W18_ITER_T UnkStruct_0205cb24
#define W18_NODE_T UnkNode_0205cb24
#define W18_DATA_T UnkEnt_0205cb24
#include <w18/iterlist.h>

extern "C" {

void iSAL2_Noise_OnTimer(UnkStruct_0205cb24 *p);

s32 iSAL2_SounderGroup_OnTimer(UnkStruct_0205cb24 *p) {
    iSAL2_Noise_OnTimer(p);
    if (p->fc8 == 4) {
        u32 i;
        if (p->f7c == 0 || p->fbc == NULL) {
            goto end;
        }
        if (p->fbc->v17()) {
            p->fbc->v0e();
        }
        i = 0;
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            UnkEnt_0205cb24 *e = W18Iter_Get(p);
            if (i == p->fc0 && e != NULL && e->f28 != NULL) {
                W87Apply(p, e->f28);
                e->f28->v0d();
                p->fbc = e->f28;
                p->fc0++;
                goto end;
            }
            i++;
        }
    } else {
        if (p->f7c != 0) {
            p->v15();
        }
    }
end:
    return 0;
}

}

#pragma thumb reset
