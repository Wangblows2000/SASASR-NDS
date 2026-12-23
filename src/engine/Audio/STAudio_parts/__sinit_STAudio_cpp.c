#include <nitro/types.h>
#include "engine/Audio/STAudio.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/Runtime/cplus/exception_support.h"

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_STAudio_cpp(void)
{
    ((s32 *)&gAudioSramAlign)[3] = 0x3244; /* pi */
    ((s32 *)&gAudioSramAlign)[1] = ((fx32 (*)(fx32, fx32))FX_Div)(FX_Mul(((s32 *)&gAudioSramAlign)[3], ((s32 *)&gAudioSramAlign)[5]), ((s32 *)&gAudioSramAlign)[4]);
    ((s32 *)&sOwnsSramMemory)[10] = 0;
    ((s32 *)&sOwnsSramMemory)[11] = 200;
    ((s32 *)&sOwnsSramMemory)[12] = (s32)__cxa_vec_new(((s32 *)&sOwnsSramMemory)[11], 8, 0, ((void (*)(void *))SounderCacheEntry_ctor), 0);
    __register_global_object((s32)((u8 *)&sSounderCache), (s32)((void (*)(void *))SounderCache_dtor), sSounderCacheDtorNode);
}
#pragma thumb reset
#pragma section init end
