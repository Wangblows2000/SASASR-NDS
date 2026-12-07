#include <nitro/types.h>

#pragma thumb on

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} UnkStruct_vec;

typedef struct {
    s32 cntB;
    s32 cntA;
    UnkStruct_vec targetA;
    UnkStruct_vec targetB;
    UnkStruct_vec deltaA;
    UnkStruct_vec deltaB;
    u8 pad38[4];
    UnkStruct_vec curA;
    UnkStruct_vec curB;
} UnkStruct_02048e84;

extern UnkStruct_vec data_02107b84;

void func_02048e84(UnkStruct_02048e84 *o) {
    s32 n = o->cntA;
    if (n > 0) {
        if (n <= 1) {
            o->curA.x = o->targetA.x;
            o->curA.y = o->targetA.y;
            o->curA.z = o->targetA.z;
            o->deltaA.x = data_02107b84.x;
            o->deltaA.y = data_02107b84.y;
            o->deltaA.z = data_02107b84.z;
            n = 0;
        } else {
            n--;
            o->curA.x += o->deltaA.x;
            o->curA.y += o->deltaA.y;
            o->curA.z += o->deltaA.z;
        }
        o->cntA = n;
    }
    if (o->cntB > 0) {
        if (o->cntB <= 1) {
            o->curB.x = o->targetB.x;
            o->curB.y = o->targetB.y;
            o->curB.z = o->targetB.z;
            o->deltaB.x = data_02107b84.x;
            o->deltaB.y = data_02107b84.y;
            o->deltaB.z = data_02107b84.z;
            o->cntB = 0;
        } else {
            o->curB.x += o->deltaB.x;
            o->curB.y += o->deltaB.y;
            o->curB.z += o->deltaB.z;
            o->cntB--;
        }
    }
}

#pragma thumb reset
