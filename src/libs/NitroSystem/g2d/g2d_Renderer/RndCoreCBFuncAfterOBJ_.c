/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 currentMtxCachePos_[];
extern u8 data_021252dc[];
extern u8 firstSRTransformedMtxIdx_[];
extern u8 data_021252e0[];
extern u8 mtxI_[];
extern u8 mtxStack_[];

void RndCoreCBFuncAfterOBJ_(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)currentMtxCachePos_ + 0x8) + 0x74);
    s32 t1 = *(u32 *)((u8 *)currentMtxCachePos_ + 0x8);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)currentMtxCachePos_ + 0x8) + 0x74) + 0x44) != 0) {
        s32 v2 = *(u32 *)((u8 *)currentMtxCachePos_ + 0x4);
        if (*(u32 *)((u8 *)currentMtxCachePos_ + 0x4) != 0) {
            s32 t3 = (*(u32 *)((u8 *)currentMtxCachePos_ + 0xc) * 0x18);
            *(u32 *)((u8 *)firstSRTransformedMtxIdx_ + 0x18) = *(u32 *)((u8 *)data_021252dc + (*(u32 *)((u8 *)currentMtxCachePos_ + 0xc) * 0x18));
            *(u32 *)((u8 *)firstSRTransformedMtxIdx_ + 0x1c) = *(u32 *)((u8 *)data_021252e0 + t3);
            v2 = (s32)mtxI_;
        } else {
            v2 = ((s32)mtxStack_ + (*(u32 *)((u8 *)currentMtxCachePos_ + 0xc) * 0x18));
        }
        ((s32 (*)())*(u32 *)((u8 *)t0 + 0x44))(t1, t0, p1, p2, v2);
    }
}

#pragma thumb reset
