#include <nitro/types.h>
#include "engine/Audio/iSAL2_Sounder.h"
#include "engine/Audio/AudioHash.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_iSAL2_Sounder_cpp(void)
{
    ((s32 *)sSounderStatics)[0] = 0x3244; /* pi */
    ((s32 *)sSounderStatics)[3] = ((fx32 (*)(fx32, fx32))FX_Div)(FX_Mul(((s32 *)sSounderStatics)[0], ((s32 *)sSounderStatics)[5]), ((s32 *)sSounderStatics)[4]);
    ((s32 *)sSounderStatics)[2] = ((s32 (*)(const char *))Audio_HashString)((const char *)((s32 *)sSounderStatics)[1]);
}
#pragma thumb reset
#pragma section init end
