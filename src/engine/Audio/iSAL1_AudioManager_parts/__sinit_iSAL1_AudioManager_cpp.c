#include <nitro/types.h>
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/AudioHash.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_iSAL1_AudioManager_cpp(void)
{
    ((s32 *)&sAudioHeapNames)[7] = 0x3244; /* pi */
    ((s32 *)&sAudioHeapNames)[10] = ((fx32 (*)(fx32, fx32))FX_Div)(FX_Mul(((s32 *)&sAudioHeapNames)[7], ((s32 *)&sAudioHeapNames)[4]), ((s32 *)&sAudioHeapNames)[8]);
    ((s32 *)&sAudioHeapNames)[5] = ((s32 (*)(const char *))Audio_HashString)((const char *)((s32 *)&sAudioHeapNames)[2]);
    ((s32 *)&sAudioHeapNames)[3] = ((s32 (*)(const char *))Audio_HashString)((const char *)((s32 *)&sAudioHeapNames)[1]);
    ((s32 *)&sAudioHeapNames)[13] = ((s32 (*)(const char *))Audio_HashString)((const char *)((s32 *)&sAudioHeapNames)[12]);
    ((s32 *)&sAudioHeapNames)[11] = ((s32 (*)(const char *))Audio_HashString)((const char *)((s32 *)&sAudioHeapNames)[6]);
}
#pragma thumb reset
#pragma section init end
