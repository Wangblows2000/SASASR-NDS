#include <nitro/types.h>

typedef struct {
    u8 pad0[0x20];
    u8 vol;
} UnkData_020c6884;

typedef struct {
    u8 pad0[4];
    UnkData_020c6884 *data;
    u8 pad8[0x14];
    u8 fader[0x10];
    u8 state;
    u8 started;
    u8 pad2e;
    u8 pending;
    u32 handle;
    u8 pad34[8];
    u8 ch;
    u8 pad3d;
    s16 curVol;
    u8 vol0;
    u8 vol1;
} UnkPlayer_020c6884;

extern u8 sPrioList[];
extern const s16 SNDi_DecibelTable[];

u32 SND_GetPlayerStatus(void);
UnkPlayer_020c6884 *NNS_FndGetNextListObject(void *list, UnkPlayer_020c6884 *p);
BOOL SND_IsFinishedCommandTag(u32 handle);
void ShutdownPlayer_player(UnkPlayer_020c6884 *p);
void NNSi_SndFaderUpdate(void *fader);
s32 NNSi_SndFaderGet(void *fader);
void SND_SetPlayerVolume(u32 ch, s32 vol);
BOOL NNSi_SndFaderIsFinished(void *fader);
void ForceStopSeq(UnkPlayer_020c6884 *p);
void SND_StartPreparedSeq(u32 ch);

#pragma thumb on
void NNSi_SndPlayerMain(void)
{
    UnkPlayer_020c6884 *next;
    u32 status;
    s32 a;
    UnkPlayer_020c6884 *p;
    s32 b;
    s32 vol;

    status = SND_GetPlayerStatus();
    p = NNS_FndGetNextListObject(sPrioList, NULL);

    while (p != NULL) {
        next = NNS_FndGetNextListObject(sPrioList, p);
        if (!p->started) {
            if (SND_IsFinishedCommandTag(p->handle)) {
                p->started = 1;
            }
        }
        if (p->started && !(status & (1 << p->ch))) {
            ShutdownPlayer_player(p);
        } else {
            NNSi_SndFaderUpdate(p->fader);
            a = SNDi_DecibelTable[p->vol1];
            b = SNDi_DecibelTable[p->vol0];
            vol = SNDi_DecibelTable[p->data->vol];
            {
                s32 d = SNDi_DecibelTable[NNSi_SndFaderGet(p->fader) >> 8];
                vol = d + (vol + (b + a));
            }
            if (vol < -0x8000) {
                vol = -0x8000;
            } else if (vol > 0x7fff) {
                vol = 0x7fff;
            }
            if (vol != p->curVol) {
                SND_SetPlayerVolume(p->ch, vol);
                p->curVol = vol;
            }
            if (p->state == 2 && NNSi_SndFaderIsFinished(p->fader)) {
                ForceStopSeq(p);
            }
            if (p->pending) {
                SND_StartPreparedSeq(p->ch);
                p->pending = 0;
            }
        }
        p = next;
    }
}
#pragma thumb reset
