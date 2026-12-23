// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w87/sndgrp.h>

#pragma thumb on

struct UnkCfg_0205d940 {
    u8 pad0[8];
    s32 f8;
    u8 padc[4];
    s32 f10;
    s32 f14;
    u8 pad18[8];
    s32 f20;
};

struct UnkStruct_0205d940 {
    u8 pad0[0x30];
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
    u8 pad70[0x18];
    s32 f88[8];
    u8 pada8[4];
    s32 fac;
    W87Node *head;
    W87Node *cur;
    W87Node *prev;
    s32 fbc;
    u32 fc0;
};

#define W18_ITER_T UnkStruct_0205d940
#define W18_NODE_T W87Node
#define W18_DATA_T W87Data
#include <w18/iterlist.h>

extern "C" {

extern UnkCfg_0205d940 sSounderGroupStatics;
extern char data_0210a3a0[];
s32 FX_Div(s32 a, s32 b);
s32 FX_Mul(s32 a, s32 b);
void Debug_Printf(const char *fmt, ...);

s32 iSAL2_SounderGroup_PlayIndex(UnkStruct_0205d940 *p) {
    s32 sel;
    s32 v;
    s32 i;
    u32 idx = p->fc0;
    if (idx >= 8) {
        return 0;
    }
    v = p->f88[idx];
    sel = -1;
    switch (p->fbc) {
    case 0:
        sel = v;
        break;
    case 1:
        if (v > sSounderGroupStatics.f14) {
            v = 0x64000;
        } else if (v < sSounderGroupStatics.f10) {
            v = 0;
        }
        sel = FX_Mul(p->fac - sSounderGroupStatics.f20, FX_Div(v, sSounderGroupStatics.f8));
        Debug_Printf(data_0210a3a0, sel);
        break;
    }
    if (sel >= p->fac) {
        return 0;
    }
    if (sel != -1) {
        i = 0;
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            W87Data *d = W18Iter_Get(p);
            if (d != NULL && i == sel && d->f28 != NULL) {
                W87Apply(p, d->f28);
                d->f28->v0d();
            }
            i++;
        }
    }
    return 0;
}

}

#pragma thumb reset
