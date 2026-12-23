#include <nitro/types.h>
#include "engine/Audio/iSAL2_SounderGroup.h"
#include "engine/Audio/AudioHash.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_iSAL2_SounderGroup_cpp(void)
{
    sSounderGroupStatics[0] = 0x3244; /* pi */
    sSounderGroupStatics[12] = ((fx32 (*)(fx32, fx32))FX_Div)(FX_Mul(sSounderGroupStatics[0], sSounderGroupStatics[14]), sSounderGroupStatics[13]);
    sSounderGroupStatics[6] = ((s32 (*)(const char *))Audio_HashString)((const char *)sSounderGroupStatics[7]);
}
#pragma thumb reset
#pragma section init end
