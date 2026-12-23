#include <nitro/types.h>
#include "game/Audio/AudioManager.h"
#include "engine/Audio/AudioHash.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_AudioManager_cpp(void)
{
    sAudioManagerStatics[1] = 0x3244; /* pi */
    sAudioManagerStatics[7] = ((fx32 (*)(fx32, fx32))FX_Div)(FX_Mul(sAudioManagerStatics[1], sAudioManagerStatics[0]), sAudioManagerStatics[8]);
    sAudioManagerStatics[6] = ((s32 (*)(const char *))Audio_HashString)(data_0210a6a4);
    sAudioManagerStatics[5] = ((s32 (*)(const char *))Audio_HashString)(data_0210a6b0);
    sAudioManagerStatics[4] = ((s32 (*)(const char *))Audio_HashString)(data_0210a6bc);
    sAudioManagerStatics[3] = ((s32 (*)(const char *))Audio_HashString)(data_0210a6c4);
    sAudioManagerStatics[2] = ((s32 (*)(const char *))Audio_HashString)(data_0210a6d4);
}
#pragma thumb reset
#pragma section init end
