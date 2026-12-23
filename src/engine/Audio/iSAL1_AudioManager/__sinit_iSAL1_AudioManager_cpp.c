#include <nitro/types.h>

extern s32 sAudioHeapNames[];
fx32 FX_Mul(fx32 a, fx32 b); /* multiply */
fx32 FX_Div(fx32 a, fx32 b); /* divide */
s32 Audio_HashString(const char *s); /* hash of s */

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_iSAL1_AudioManager_cpp(void)
{
    sAudioHeapNames[7] = 0x3244; /* pi */
    sAudioHeapNames[10] = FX_Div(FX_Mul(sAudioHeapNames[7], sAudioHeapNames[4]), sAudioHeapNames[8]);
    sAudioHeapNames[5] = Audio_HashString((const char *)sAudioHeapNames[2]);
    sAudioHeapNames[3] = Audio_HashString((const char *)sAudioHeapNames[1]);
    sAudioHeapNames[13] = Audio_HashString((const char *)sAudioHeapNames[12]);
    sAudioHeapNames[11] = Audio_HashString((const char *)sAudioHeapNames[6]);
}
#pragma thumb reset
#pragma section init end
