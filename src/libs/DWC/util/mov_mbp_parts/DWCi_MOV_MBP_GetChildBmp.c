// data: 0x0210e390-0x0210e3a8
#include <nitro/types.h>
#include "libs/DWC/util/mov_mbp.h"

typedef struct UnkStruct_0212037c_DWCi_MOV_MBP_GetChildBmp UnkStruct_0212037c_DWCi_MOV_MBP_GetChildBmp;

struct UnkStruct_0212037c_DWCi_MOV_MBP_GetChildBmp {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
};

#pragma thumb on

#pragma explicit_zero_data on
u16 *sBitmapTable_mov_mbp[6] = {0};
#pragma explicit_zero_data reset

u16 DWCi_MOV_MBP_GetChildBmp(s32 idx) {
    UnkStruct_0212037c_DWCi_MOV_MBP_GetChildBmp *w = (UnkStruct_0212037c_DWCi_MOV_MBP_GetChildBmp *)sWork_mov_mbp;
    sBitmapTable_mov_mbp[0] = &w->f2;
    sBitmapTable_mov_mbp[1] = &w->f4;
    sBitmapTable_mov_mbp[2] = &w->f6;
    sBitmapTable_mov_mbp[3] = &w->f8;
    sBitmapTable_mov_mbp[4] = &w->fa;
    sBitmapTable_mov_mbp[5] = &w->fc;
    return *sBitmapTable_mov_mbp[idx];
}

#pragma thumb reset
