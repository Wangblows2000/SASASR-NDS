#include <nitro/types.h>
#include "game/AI/AiController.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_AiController_cpp(void)
{
    ((s32 *)sAiDifficultyParams)[0] = 0x1400;
    ((s32 *)sAiDifficultyParams)[1] = 0x666;
    ((s32 *)sAiDifficultyParams)[2] = 0xccd;
    ((s32 *)sAiDifficultyParams)[3] = 0x4cd;
    ((s32 *)sAiDifficultyParams)[4] = 0x2000;
    ((s32 *)sAiDifficultyParams)[8] = 0x1400;
    ((s32 *)sAiDifficultyParams)[9] = 0x666;
    ((s32 *)sAiDifficultyParams)[10] = 0xccd;
    ((s32 *)sAiDifficultyParams)[11] = 0x400;
    ((s32 *)sAiDifficultyParams)[12] = 0x2000;
    ((s32 *)sAiDifficultyParams)[16] = 0x1400;
    ((s32 *)sAiDifficultyParams)[17] = 0x666;
    ((s32 *)sAiDifficultyParams)[18] = 0xccd;
    ((s32 *)sAiDifficultyParams)[19] = 0x333;
    ((s32 *)sAiDifficultyParams)[20] = 0x2000;
}
#pragma thumb reset
#pragma section init end
