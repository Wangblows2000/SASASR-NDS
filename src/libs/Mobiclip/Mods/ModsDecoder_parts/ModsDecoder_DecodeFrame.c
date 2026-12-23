// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsDecoder.h"

extern "C" {

BOOL ModsDecoder_DecodeFrame(ModsDecoder *p) {
    s32 skip;
    s32 i;
    if (p->framesDrawn > p->framesDecoded) {
        return FALSE;
    }
    skip = (*(u16 *)p->picture->src & 0x8000) ? 4 : 0;
    p->picture->src += p->decodePicture(p->picture);
    if (p->header.variant[0] == 'N' && p->header.variant[1] == '3') {
        p->picture->src += skip;
    }
    p->quantizers[p->refIndices[0]] = p->picture->quantizer;
    p->audioBlocksDecoded = 0;
    p->audioChannel = 0;
    for (i = 0; i < 6; i++) {
        if (++p->refIndices[i] == p->bufferCount) {
            p->refIndices[i] = 0;
        }
    }
    p->framesDecoded++;
    return TRUE;
}

}
