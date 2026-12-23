#include <nitro/types.h>
#include "libs/Mobiclip/Mods/Mods.h"
#include "engine/Movie/Movie.h"
#include "libs/Mobiclip/Mods/ModsDecoder.h"
#include "libs/Mobiclip/Mods/ModsFileStream.h"

typedef struct UnkStruct_0205fe58_ModsDecoder_NextFrame UnkStruct_0205fe58_ModsDecoder_NextFrame;

s32 ModsFileStream_deletingDtor(s32 p0) {
    ModsFileStream_Free((void *)p0);
    return (s32)p0;
}

static inline void Delete_0205f550(void *p) {
    if (p != NULL) {
        ModsDecoder_dtor((s32)p);
        ModsDecoder_Free(p);
    }
}

void Mods_Close(void *p) {
    if (p != NULL) {
        Delete_0205f550(p);
    }
}

s32 Mods_GetSampleRate(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_GetSampleRate((u8 *)p0);
    return t0;
}

s32 Mods_GetFrameRate(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_GetFrameRate((u8 *)p0);
    return t0;
}

s32 Mods_GetFrameCount(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_GetFrameCount((u8 *)p0);
    return t0;
}

s32 Mods_GetSamplesPerBlock(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_GetSamplesPerBlock((u8 *)p0);
    return t0;
}

s32 Mods_NextFrame(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_NextFrame((UnkStruct_0205fe58_ModsDecoder_NextFrame *)p0);
    return (t0 == 1);
}

s32 Mods_DecodeFrame(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_DecodeFrame((ModsDecoder *)p0);
    return (t0 == 1);
}

s32 Mods_DrawFrame(s32 p0, u32 dst, u32 stride, u32 mode) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_DrawFrame((ModsDecoder *)p0, dst, stride, mode);
    return (t0 == 1);
}

s32 Mods_SkipFrame(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_SkipFrame((u8 *)p0);
    return (t0 == 1);
}

s32 Mods_GetAudioBlockCount(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_GetAudioBlockCount((u8 *)p0);
    return t0;
}

s32 Mods_DecodeAudioBlock(s32 p0, u32 dst) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ModsDecoder_DecodeAudioBlock((ModsDecoder *)p0, dst);
    return (t0 == 1);
}

void ModsStream_dtor(void) {
}

void _ZdlPv(void *p);

s32 ModsStream_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

void *ModsDecoder_Alloc(u32 size) {
    return Movie_Alloc(size);
}

void ModsDecoder_Free(void *p) {
    Movie_Free(p);
}

ModsDecoder *ModsDecoder_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x5c) = 0;
    *(u32 *)((u8 *)p0 + 0x60) = 0;
    *(u32 *)((u8 *)p0 + 0x68) = 0;
    *(u32 *)((u8 *)p0 + 0x6c) = 0;
    *(u32 *)((u8 *)p0 + 0x70) = 0;
    *(u32 *)((u8 *)p0 + 0x74) = 0;
    *(u32 *)((u8 *)p0 + 0x64) = 0;
    *(u32 *)((u8 *)p0 + 0x58) = 0;
    *(u32 *)((u8 *)p0 + 0x94) = 0;
    return (ModsDecoder *)p0;
}

s32 ModsDecoder_dtor(s32 p0) {
    ModsDecoder_Shutdown((UnkStruct_0205fcb4_ModsDecoder_Shutdown *)p0);
    return (s32)p0;
}

