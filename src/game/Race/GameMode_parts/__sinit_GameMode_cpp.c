#include <nitro/types.h>
#include "game/Race/GameMode.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_GameMode_cpp(void)
{
    ((s32 *)&data_02104fa8)[3] = 0x3244; /* pi */
    ((s32 *)&data_02104fa8)[4] = ((fx32 (*)(fx32, fx32))FX_Div)(FX_Mul(((s32 *)&data_02104fa8)[3], ((s32 *)&data_02104fa8)[0]), ((s32 *)&data_02104fa8)[5]);
    sCrashPenalty = 0xa000;
}
#pragma thumb reset
#pragma section init end
