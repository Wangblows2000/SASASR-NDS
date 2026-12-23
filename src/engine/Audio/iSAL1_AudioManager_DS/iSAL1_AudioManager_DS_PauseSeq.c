// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/snd59.h"

#pragma thumb on

extern "C" {
void NNS_SndPlayerSetVolume(SndHandle_w17 *s, s32 vol);
void NNS_SndPlayerSetTempoRatio(SndHandle_w17 *s, s32 a);

void iSAL1_AudioManager_DS_PauseSeq(UnkObj59_w17 *o, BOOL on) {
    if (SndHandle_w17_IsActive(&o->snd)) {
        if (!o->v1d() && on) {
            NNS_SndPlayerSetVolume(&o->snd, 0);
            NNS_SndPlayerSetTempoRatio(&o->snd, 1);
            o->snd.f21a = 1;
            return;
        }
        if (o->v1d() && !on) {
            NNS_SndPlayerSetVolume(&o->snd, o->snd.vol);
            NNS_SndPlayerSetTempoRatio(&o->snd, 0x100);
            o->snd.f21a = 0;
        }
    }
}
}

#pragma thumb reset
