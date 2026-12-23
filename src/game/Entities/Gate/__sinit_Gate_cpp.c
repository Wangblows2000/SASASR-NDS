#include <nitro/types.h>

s32 NameHash_FromString(void *self, const char *s); /* hash of s */

extern s32 sGateTuning[];
extern s32 kGateTimeBonusMinus10[];
extern s32 kGateTimeBonusMinus5[];
extern s32 kGateTimeBonusPlus15[];
extern s32 kGateTimeBonusPlus10[];
extern s32 kGateTimeBonusPlus5[];
extern s32 kGateTimeBonusPlus2[];
extern s32 kGatePropTimeBonus[];
extern s32 kGateColourRed[];
extern s32 kGateColourYellow[];
extern s32 kGateColourGreen[];
extern s32 kGateSizeLarge[];
extern s32 kGateSizeNormal[];
extern s32 kGateSizeSmall[];
extern s32 kGatePropSize[];
extern s32 kGatePropColour[];
extern s32 kGatePropClampToGround[];

extern const char data_021042cc[];
extern const char data_021042dc[];
extern const char data_021042e4[];
extern const char data_021042ec[];
extern const char data_021042f4[];
extern const char data_021042fc[];
extern const char data_02104304[];
extern const char data_0210430c[];
extern const char data_02104314[];
extern const char data_02104318[];
extern const char data_02104324[];
extern const char data_02104328[];
extern const char data_0210432c[];
extern const char data_02104330[];
extern const char data_02104334[];
extern const char data_02104338[];

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_Gate_cpp(void)
{
    const char *s;

    s = data_021042cc;
    sGateTuning[17] = NameHash_FromString(kGatePropClampToGround, s);
    s = data_021042dc;
    sGateTuning[16] = NameHash_FromString(kGatePropColour, s);
    s = data_021042e4;
    sGateTuning[15] = NameHash_FromString(kGatePropSize, s);
    s = data_021042ec;
    sGateTuning[14] = NameHash_FromString(kGateSizeSmall, s);
    s = data_021042f4;
    sGateTuning[13] = NameHash_FromString(kGateSizeNormal, s);
    s = data_021042fc;
    sGateTuning[12] = NameHash_FromString(kGateSizeLarge, s);
    s = data_02104304;
    sGateTuning[11] = NameHash_FromString(kGateColourGreen, s);
    s = data_0210430c;
    sGateTuning[10] = NameHash_FromString(kGateColourYellow, s);
    s = data_02104314;
    sGateTuning[9] = NameHash_FromString(kGateColourRed, s);
    s = data_02104318;
    sGateTuning[8] = NameHash_FromString(kGatePropTimeBonus, s);
    s = data_02104324;
    sGateTuning[7] = NameHash_FromString(kGateTimeBonusPlus2, s);
    s = data_02104328;
    sGateTuning[6] = NameHash_FromString(kGateTimeBonusPlus5, s);
    s = data_0210432c;
    sGateTuning[5] = NameHash_FromString(kGateTimeBonusPlus10, s);
    s = data_02104330;
    sGateTuning[4] = NameHash_FromString(kGateTimeBonusPlus15, s);
    s = data_02104334;
    sGateTuning[3] = NameHash_FromString(kGateTimeBonusMinus5, s);
    s = data_02104338;
    sGateTuning[2] = NameHash_FromString(kGateTimeBonusMinus10, s);
}
#pragma thumb reset
#pragma section init end
