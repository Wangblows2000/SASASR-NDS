#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsDecoder.h"

s32 ModsDecoder_GetSampleRate(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x20);
}

s32 ModsDecoder_GetFrameRate(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x18);
}

s32 ModsDecoder_GetFrameCount(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0xc);
}

s32 ModsDecoder_GetSamplesPerBlock(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x20) == 0) {
        return 0;
    }
    return ((*(u32 *)((u8 *)p0 + 0x28) != 0) ? 0x80 : 0x100);
}

