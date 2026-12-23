#include <nitro/types.h>
#include "engine/Audio/iSAL1_ChannelData.h"
#include "engine/Audio/AudioHash.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_iSAL1_ChannelData_cpp(void)
{
    sChannelDataStatics[0] = 0x3244; /* pi */
    sChannelDataStatics[3] = ((fx32 (*)(fx32, fx32))FX_Div)(FX_Mul(sChannelDataStatics[0], sChannelDataStatics[5]), sChannelDataStatics[4]);
    sChannelDataStatics[2] = ((s32 (*)(const char *))Audio_HashString)((const char *)sChannelDataStatics[1]);
}
#pragma thumb reset
#pragma section init end
