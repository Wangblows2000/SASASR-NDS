#include <nitro/types.h>

extern s32 gAudioSramAlign[];
extern s32 sOwnsSramMemory[];
extern u8 sSounderCache[];
extern u8 sSounderCacheDtorNode[];
fx32 FX_Mul(fx32 a, fx32 b); /* multiply */
fx32 FX_Div(fx32 a, fx32 b); /* divide */
void SounderCacheEntry_ctor(void *self); /* element constructor */
void SounderCache_dtor(void *self); /* destructor of sSounderCache */
void *__cxa_vec_new(u32 count, u32 size, s32 pad, void (*ctor)(void *), void (*dtor)(void *)); /* new T[count] */
void __register_global_object(void *obj, void (*dtor)(void *), void *node);

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_STAudio_cpp(void)
{
    gAudioSramAlign[3] = 0x3244; /* pi */
    gAudioSramAlign[1] = FX_Div(FX_Mul(gAudioSramAlign[3], gAudioSramAlign[5]), gAudioSramAlign[4]);
    sOwnsSramMemory[10] = 0;
    sOwnsSramMemory[11] = 200;
    sOwnsSramMemory[12] = (s32)__cxa_vec_new(sOwnsSramMemory[11], 8, 0, SounderCacheEntry_ctor, 0);
    __register_global_object(sSounderCache, SounderCache_dtor, sSounderCacheDtorNode);
}
#pragma thumb reset
#pragma section init end
