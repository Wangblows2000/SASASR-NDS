#ifndef LIBS_MOBICLIP_MODS_MODS_H
#define LIBS_MOBICLIP_MODS_MODS_H

#include <nitro/types.h>
#include "base.h"

typedef struct ModsDecoder ModsDecoder;


#ifdef __cplusplus
extern "C" {
#endif

extern u8 ModsStream_vtable[];
extern u8 ModsFileStream_vtable[];

BOOL ModsDecoder_Open(s32 p0, s32 p1, s32 p2);
ModsDecoder *Mods_Open(void *a, void *b);
s32 ModsFileStream_deletingDtor(s32 p0);
void Mods_Close(void *p);
s32 Mods_GetSampleRate(s32 p0);
s32 Mods_GetFrameRate(s32 p0);
s32 Mods_GetFrameCount(s32 p0);
s32 Mods_GetSamplesPerBlock(s32 p0);
s32 Mods_NextFrame(s32 p0);
s32 Mods_DecodeFrame(s32 p0);
s32 Mods_DrawFrame(s32 p0, u32 dst, u32 stride, u32 mode);
s32 Mods_SkipFrame(s32 p0);
s32 Mods_GetAudioBlockCount(s32 p0);
s32 Mods_DecodeAudioBlock(s32 p0, u32 dst);
void ModsStream_dtor(void);
s32 ModsStream_deletingDtor(s32 p0);
void *ModsDecoder_Alloc(u32 size);
void ModsDecoder_Free(void *p);
ModsDecoder *ModsDecoder_ctor(u8 *p0);
s32 ModsDecoder_dtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MOBICLIP_MODS_MODS_H */
