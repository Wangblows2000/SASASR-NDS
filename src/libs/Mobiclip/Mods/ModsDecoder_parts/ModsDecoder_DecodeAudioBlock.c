// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "libs/Mobiclip/Mods/ModsDecoder.h"

extern "C" {

BOOL ModsDecoder_DecodeAudioBlock(ModsDecoder *p, u32 a) {
    if (p->audioBlocksDecoded == p->audioBlocksTotal) {
        return FALSE;
    }
    if (p->header.audioCodec == 0) {
        return FALSE;
    }
    if (p->header.audioCodec == 1) {
        p->audio[p->audioChannel].src = p->picture->src;
        p->audio[p->audioChannel].dst = (s16 *)a;
        p->picture->src += arm_020eda8c(&p->audio[p->audioChannel]);
    } else {
        p->audio[p->audioChannel].src = p->picture->src;
        p->audio[p->audioChannel].dst = (s16 *)a;
        arm_020ee44c(&p->audio[p->audioChannel]);
        p->picture->src += 0x28;
    }
    if (++p->audioChannel == p->header.audioChannels) {
        p->audioChannel = 0;
    }
    p->audioBlocksDecoded++;
    return TRUE;
}

}
