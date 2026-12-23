#include <nitro/types.h>
#include "game/Racer/RacerAnimator.h"
#include "engine/Core/NameHash.h"

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_RacerAnimator_cpp(void)
{
    const char *s;

    s = data_021069f4;
    sRacerAnimKeys[0] = NameHash_FromString(sRacerAnimKeys, s);
    s = data_02106a08;
    sRacerAnimKeys[2] = NameHash_FromString(data_021067f0, s);
    s = data_02106a1c;
    sRacerAnimKeys[4] = NameHash_FromString(data_021067f8, s);
    s = data_02106a30;
    sRacerAnimKeys[6] = NameHash_FromString(data_02106800, s);
    s = data_02106a44;
    sRacerAnimKeys[8] = NameHash_FromString(data_02106808, s);
    s = data_02106a54;
    sRacerAnimKeys[10] = NameHash_FromString(data_02106810, s);
    s = data_02106a64;
    sRacerAnimKeys[12] = NameHash_FromString(data_02106818, s);
    s = data_02106a74;
    sRacerAnimKeys[14] = NameHash_FromString(data_02106820, s);
    s = data_02106a84;
    sRacerAnimKeys[16] = NameHash_FromString(data_02106828, s);
    s = data_02106a94;
    sRacerAnimKeys[18] = NameHash_FromString(data_02106830, s);
    s = data_02106aa4;
    sRacerAnimKeys[20] = NameHash_FromString(data_02106838, s);
    s = data_02106ab4;
    sRacerAnimKeys[22] = NameHash_FromString(data_02106840, s);
    s = data_02106ac4;
    sRacerAnimKeys[24] = NameHash_FromString(data_02106848, s);
    s = data_02106ad4;
    sRacerAnimKeys[26] = NameHash_FromString(data_02106850, s);
    s = data_02106ae4;
    sRacerAnimKeys[28] = NameHash_FromString(data_02106858, s);
    s = data_02106af8;
    sRacerAnimKeys[30] = NameHash_FromString(data_02106860, s);
    s = data_02106b10;
    data_02106868[0] = NameHash_FromString(data_02106868, s);
    s = data_021068e8;
    data_02106868[2] = NameHash_FromString(data_02106870, s);
    s = data_02106920;
    data_02106868[4] = NameHash_FromString(data_02106878, s);
    s = data_02106b24;
    data_02106868[6] = NameHash_FromString(data_02106880, s);
    s = data_02106b34;
    data_02106868[8] = NameHash_FromString(data_02106888, s);
    s = data_02106b44;
    data_02106868[10] = NameHash_FromString(data_02106890, s);
    s = data_02106b5c;
    data_02106868[12] = NameHash_FromString(data_02106898, s);
    s = data_02106b74;
    data_02106868[14] = NameHash_FromString(data_021068a0, s);
    s = data_02106b90;
    data_02106868[16] = NameHash_FromString(data_021068a8, s);
    s = data_02106bac;
    data_02106868[18] = NameHash_FromString(data_021068b0, s);
    s = data_02106bbc;
    data_02106868[20] = NameHash_FromString(data_021068b8, s);
    s = data_02106bd0;
    data_02106868[22] = NameHash_FromString(data_021068c0, s);
    s = data_02106be4;
    data_02106868[24] = NameHash_FromString(data_021068c8, s);
    s = data_02106bf8;
    data_02106868[26] = NameHash_FromString(data_021068d0, s);
    s = data_02106c08;
    data_02106868[28] = NameHash_FromString(data_021068d8, s);
    s = data_02106c18;
    data_02106868[30] = NameHash_FromString(data_021068e0, s);
}
#pragma thumb reset
#pragma section init end
