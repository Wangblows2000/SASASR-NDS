#include <nitro/types.h>
#include "game/Entities/Gate.h"
#include "engine/Core/NameHash.h"

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_Gate_cpp(void)
{
    const char *s;

    s = data_021042cc;
    ((s32 *)&sGateTuning)[17] = NameHash_FromString(kGatePropClampToGround, s);
    s = data_021042dc;
    ((s32 *)&sGateTuning)[16] = NameHash_FromString(kGatePropColour, s);
    s = data_021042e4;
    ((s32 *)&sGateTuning)[15] = NameHash_FromString(kGatePropSize, s);
    s = data_021042ec;
    ((s32 *)&sGateTuning)[14] = NameHash_FromString(kGateSizeSmall, s);
    s = data_021042f4;
    ((s32 *)&sGateTuning)[13] = NameHash_FromString(kGateSizeNormal, s);
    s = data_021042fc;
    ((s32 *)&sGateTuning)[12] = NameHash_FromString(kGateSizeLarge, s);
    s = data_02104304;
    ((s32 *)&sGateTuning)[11] = NameHash_FromString(kGateColourGreen, s);
    s = data_0210430c;
    ((s32 *)&sGateTuning)[10] = NameHash_FromString(kGateColourYellow, s);
    s = data_02104314;
    ((s32 *)&sGateTuning)[9] = NameHash_FromString(kGateColourRed, s);
    s = data_02104318;
    ((s32 *)&sGateTuning)[8] = NameHash_FromString(kGatePropTimeBonus, s);
    s = data_02104324;
    ((s32 *)&sGateTuning)[7] = NameHash_FromString(kGateTimeBonusPlus2, s);
    s = data_02104328;
    ((s32 *)&sGateTuning)[6] = NameHash_FromString(kGateTimeBonusPlus5, s);
    s = data_0210432c;
    ((s32 *)&sGateTuning)[5] = NameHash_FromString(kGateTimeBonusPlus10, s);
    s = data_02104330;
    ((s32 *)&sGateTuning)[4] = NameHash_FromString(kGateTimeBonusPlus15, s);
    s = data_02104334;
    ((s32 *)&sGateTuning)[3] = NameHash_FromString(kGateTimeBonusMinus5, s);
    s = data_02104338;
    ((s32 *)&sGateTuning)[2] = NameHash_FromString(kGateTimeBonusMinus10, s);
}
#pragma thumb reset
#pragma section init end
