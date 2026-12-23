/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 MIi_CpuClear16();
void RndCoreCBFuncBeforeCell_();
void RndCoreCBFuncAfterCell_();
void RndCoreCBFuncBeforeOBJ_();
void RndCoreCBFuncAfterOBJ_();

void NNS_G2dInitRenderSurface(u8 *p0) {
    MIi_CpuClear16(0, p0, 0x48);
    *(u32 *)((u8 *)p0 + 0x10) = 1;
    *(u32 *)((u8 *)p0 + 0x14) = 3;
    *(u32 *)((u8 *)p0 + 0x18) = (u32)RndCoreCBFuncBeforeCell_;
    *(u32 *)((u8 *)p0 + 0x1c) = (u32)RndCoreCBFuncAfterCell_;
    *(u32 *)((u8 *)p0 + 0x20) = (u32)RndCoreCBFuncBeforeOBJ_;
    *(u32 *)((u8 *)p0 + 0x24) = (u32)RndCoreCBFuncAfterOBJ_;
}

#pragma thumb reset
