// data: 0x0210e390-0x0210e3a8
#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

#pragma explicit_zero_data on
u16 *sBitmapTable_mov_mbp[6] = {0};
#pragma explicit_zero_data reset

u16 DWCi_MOV_MBP_GetChildBmp(s32 idx) {
    UnkStruct_0212037c *w = sWork_mov_mbp;
    sBitmapTable_mov_mbp[0] = &w->f2;
    sBitmapTable_mov_mbp[1] = &w->f4;
    sBitmapTable_mov_mbp[2] = &w->f6;
    sBitmapTable_mov_mbp[3] = &w->f8;
    sBitmapTable_mov_mbp[4] = &w->fa;
    sBitmapTable_mov_mbp[5] = &w->fc;
    return *sBitmapTable_mov_mbp[idx];
}

#pragma thumb reset
