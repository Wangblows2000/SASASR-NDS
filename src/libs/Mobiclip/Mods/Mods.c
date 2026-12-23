#include <nitro/types.h>
#include "libs/Mobiclip/Mods/Mods.h"
#include "engine/Movie/Movie.h"
#include "libs/Mobiclip/Mods/ModsDecoder.h"
#include "libs/Mobiclip/Mods/ModsFileStream.h"

typedef struct UnkStruct_0205fe58_ModsDecoder_NextFrame UnkStruct_0205fe58_ModsDecoder_NextFrame;

s32 ModsFileStream_deletingDtor(s32 p0) {
    ModsFileStream_Free();
    return (s32)p0;
}

static inline void Delete_0205f550(void *p) {
    if (p != NULL) {
        ModsDecoder_dtor((s32)p);
        ((void (*)(void *))ModsDecoder_Free)(p);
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

s32 Mods_DrawFrame(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ((s32 (*)())ModsDecoder_DrawFrame)(p0);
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

s32 Mods_DecodeAudioBlock(s32 p0) {
    if ((s32)p0 == 0) {
        return 0;
    }
    s32 t0 = ((s32 (*)())ModsDecoder_DecodeAudioBlock)(p0);
    return (t0 == 1);
}

void ModsStream_dtor(void) {
}

s32 _ZdlPv();

s32 ModsStream_deletingDtor(s32 p0) {
    _ZdlPv();
    return (s32)p0;
}

void ModsDecoder_Alloc(void) {
    ((s32 (*)())Movie_Alloc)();
}

void ModsDecoder_Free(void) {
    ((s32 (*)())Movie_Free)();
}

void ModsDecoder_ctor(u8 *p0) {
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
}

s32 ModsDecoder_dtor(s32 p0) {
    ((s32 (*)())ModsDecoder_Shutdown)();
    return (s32)p0;
}

