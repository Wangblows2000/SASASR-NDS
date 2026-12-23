#include <nitro/types.h>

typedef struct {
    u8 pad0[0xf0];
    u8 fader[0x28];
    s32 active : 1;
    s32 playing : 1;
    s32 startReq : 1;
    s32 autoStop : 1;
    void *player;
    s32 startArg;
    u8 pad124[0x38];
    s32 vol;
    s32 vol2;
    s32 curVol;
    u8 pad168[0x14];
} UnkStrm_020c83f0;

extern const s16 SNDi_DecibelTable[];
extern UnkStrm_020c83f0 sStrmPlayer[4];

void NNS_SndStrmStart(UnkStrm_020c83f0 *s);
void NNS_SndStrmSetVolume(UnkStrm_020c83f0 *s, s32 vol);
void ForceStopStrm_sndarc_stream(UnkStrm_020c83f0 *s);
void NNSi_SndFaderUpdate(void *fader);
s32 NNSi_SndFaderGet(void *fader);
BOOL NNSi_SndFaderIsFinished(void *fader);

#pragma thumb on
void NNSi_SndArcStrmMain(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        UnkStrm_020c83f0 *s = &sStrmPlayer[i];
        if (!s->active) {
            continue;
        }
        if (s->player == NULL) {
            ForceStopStrm_sndarc_stream(s);
            continue;
        }
        if (s->startReq && s->startArg != 0) {
            NNS_SndStrmStart(s);
            s->playing = 1;
            s->startReq = 0;
        }
        if (s->playing) {
            s32 vol;
            NNSi_SndFaderUpdate(s->fader);
            vol = SNDi_DecibelTable[s->vol];
            {
                s32 f = NNSi_SndFaderGet(s->fader) >> 8;
                s32 b = SNDi_DecibelTable[f];
                vol = SNDi_DecibelTable[s->vol2] + (b + vol);
            }
            if (vol != s->curVol) {
                NNS_SndStrmSetVolume(s, vol);
                s->curVol = vol;
            }
            if (s->autoStop && NNSi_SndFaderIsFinished(s->fader)) {
                ForceStopStrm_sndarc_stream(s);
            }
        }
    }
}
#pragma thumb reset
