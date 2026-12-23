/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_MOV_WH_SetError();
s32 DWCi_MOV_WH_Reset();
s32 DWCi_MOV_WH_StateInEndParent();
extern u8 sState_mov_wh[];
extern u8 data_0210e824[];

void DWCi_MOV_WH_StateOutEndParentMP(u8 *p0) {
    s32 t0 = *(u16 *)((u8 *)p0 + 0x2);
    if (t0 != 0) {
        DWCi_MOV_WH_SetError(t0);
        DWCi_MOV_WH_Reset();
        return;
    }
    s32 t1 = DWCi_MOV_WH_StateInEndParent();
    if (t1 == 0) {
        s32 t2 = *(u32 *)sState_mov_wh;
        if (t2 != 0) {
            ((s32 (*)())t2)(0x8000000, data_0210e824, t2);
        }
        DWCi_MOV_WH_Reset();
    }
}

#pragma thumb reset
