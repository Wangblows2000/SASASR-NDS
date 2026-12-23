/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 G3X_Init();
s32 G3X_InitTable();
s32 G3X_InitMtxStack();
s32 NNS_G3dInit();
s32 G3dState_Init();
s32 NNS_G3dGeUseFastDma();
s32 Display_Reset();

void Display_Init(s32 p0) {
    G3X_Init();
    G3X_InitTable();
    G3X_InitMtxStack();
    NNS_G3dInit();
    G3dState_Init();
    NNS_G3dGeUseFastDma(1);
    Display_Reset(p0);
}

#pragma thumb reset
