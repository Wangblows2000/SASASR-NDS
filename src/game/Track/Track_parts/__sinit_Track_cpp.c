#include <nitro/types.h>
#include "game/Track/Track.h"
#include "engine/Core/NameHash.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_Track_cpp(void)
{
    const char *s;

    data_02106ea8[9] = 0x3244;
    data_02106ea8[6] = ((fx32 (*)(fx32, fx32))FX_Div)(FX_Mul(0x3244, data_02106ea8[8]), data_02106ea8[7]);
    s = data_02107048;
    data_02106ea8[5] = NameHash_FromString(((s32 *)&sTrackPackageKey), s);
    s = data_02106fbc;
    data_02106ea8[4] = NameHash_FromString(sTrackCommonPackageKey, s);
}
#pragma thumb reset
#pragma section init end
