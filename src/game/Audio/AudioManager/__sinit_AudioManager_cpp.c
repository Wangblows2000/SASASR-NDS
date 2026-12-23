#include <nitro/types.h>

extern s32 sAudioManagerStatics[];
extern const char data_0210a6a4[];
extern const char data_0210a6b0[];
extern const char data_0210a6bc[];
extern const char data_0210a6c4[];
extern const char data_0210a6d4[];
fx32 FX_Mul(fx32 a, fx32 b); /* multiply */
fx32 FX_Div(fx32 a, fx32 b); /* divide */
s32 Audio_HashString(const char *s); /* hash of s */

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_AudioManager_cpp(void)
{
    sAudioManagerStatics[1] = 0x3244; /* pi */
    sAudioManagerStatics[7] = FX_Div(FX_Mul(sAudioManagerStatics[1], sAudioManagerStatics[0]), sAudioManagerStatics[8]);
    sAudioManagerStatics[6] = Audio_HashString(data_0210a6a4);
    sAudioManagerStatics[5] = Audio_HashString(data_0210a6b0);
    sAudioManagerStatics[4] = Audio_HashString(data_0210a6bc);
    sAudioManagerStatics[3] = Audio_HashString(data_0210a6c4);
    sAudioManagerStatics[2] = Audio_HashString(data_0210a6d4);
}
#pragma thumb reset
#pragma section init end
