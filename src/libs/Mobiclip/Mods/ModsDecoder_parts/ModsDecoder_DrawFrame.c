// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsDecoder.h"
#include "engine/Movie/Movie.h"
#include "libs/Mobiclip/Mods/mods_fastmem.h"
#include "libs/Mobiclip/Mods/mods_ycocg2rgb.h"

BOOL ModsDecoder_DrawFrame(ModsDecoder *s, u32 a1, u32 a2, u32 mode)
{
    ModsFilterParams prm;

    if (s->framesDrawn >= s->framesDecoded) {
        return FALSE;
    }
    if (mode != 0) {
        if (s->filteredLuma == NULL) {
            s->filteredLuma = ((void * (*)(u32))Movie_Alloc)(s->header.height << 8);
            if (s->filteredLuma == NULL) {
                return FALSE;
            }
        }
        if (s->filteredChroma == NULL) {
            s->filteredChroma = ((void * (*)(u32))Movie_Alloc)((s->header.height >> 1) << 8);
            if (s->filteredChroma == NULL) {
                return FALSE;
            }
        }
        prm.luma = s->lumaBuffers[s->drawIndex];
        prm.chroma = s->chromaBuffers[s->drawIndex];
        prm.dstLuma = s->filteredLuma;
        prm.dstChroma = s->filteredChroma;
        prm.width = s->header.width;
        prm.height = s->header.height;
        prm.quantizer = s->quantizers[s->drawIndex];
        prm.clampTable = (const u8 *)Mods_GetPixelClampTable();
        if (mode == 2) {
            prm.singlePass = 0;
        } else {
            prm.singlePass = 1;
        }
        arm_020f9f94(&prm);
        s->draw.luma = s->filteredLuma;
        s->draw.chroma = s->filteredChroma;
    } else {
        s->draw.luma = (void *)s->lumaBuffers[s->drawIndex];
        s->draw.chroma = (void *)s->chromaBuffers[s->drawIndex];
    }
    s->draw.dst = (u16 *)a1;
    s->draw.dstStride = a2 << 1;
    Mods_ConvertYCoCgToRgb555(&s->draw.luma);
    s->framesDrawn++;
    s->drawIndex++;
    if (s->drawIndex == s->bufferCount) {
        s->drawIndex = 0;
    }
    return TRUE;
}
