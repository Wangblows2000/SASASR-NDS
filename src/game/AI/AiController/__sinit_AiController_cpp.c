#include <nitro/types.h>

extern s32 sAiDifficultyParams[];

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_AiController_cpp(void)
{
    sAiDifficultyParams[0] = 0x1400;
    sAiDifficultyParams[1] = 0x666;
    sAiDifficultyParams[2] = 0xccd;
    sAiDifficultyParams[3] = 0x4cd;
    sAiDifficultyParams[4] = 0x2000;
    sAiDifficultyParams[8] = 0x1400;
    sAiDifficultyParams[9] = 0x666;
    sAiDifficultyParams[10] = 0xccd;
    sAiDifficultyParams[11] = 0x400;
    sAiDifficultyParams[12] = 0x2000;
    sAiDifficultyParams[16] = 0x1400;
    sAiDifficultyParams[17] = 0x666;
    sAiDifficultyParams[18] = 0xccd;
    sAiDifficultyParams[19] = 0x333;
    sAiDifficultyParams[20] = 0x2000;
}
#pragma thumb reset
#pragma section init end
