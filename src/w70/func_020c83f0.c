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

extern const s16 data_021028a8[];
extern UnkStrm_020c83f0 data_02127200[4];

void func_020c6e6c(UnkStrm_020c83f0 *s);
void func_020c6eb4(UnkStrm_020c83f0 *s, s32 vol);
void func_020c8808(UnkStrm_020c83f0 *s);
void func_020c9428(void *fader);
s32 func_020c9408(void *fader);
BOOL func_020c9438(void *fader);

#pragma thumb on
void func_020c83f0(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        UnkStrm_020c83f0 *s = &data_02127200[i];
        if (!s->active) {
            continue;
        }
        if (s->player == NULL) {
            func_020c8808(s);
            continue;
        }
        if (s->startReq && s->startArg != 0) {
            func_020c6e6c(s);
            s->playing = 1;
            s->startReq = 0;
        }
        if (s->playing) {
            s32 vol;
            func_020c9428(s->fader);
            vol = data_021028a8[s->vol];
            {
                s32 f = func_020c9408(s->fader) >> 8;
                s32 b = data_021028a8[f];
                vol = data_021028a8[s->vol2] + (b + vol);
            }
            if (vol != s->curVol) {
                func_020c6eb4(s, vol);
                s->curVol = vol;
            }
            if (s->autoStop && func_020c9438(s->fader)) {
                func_020c8808(s);
            }
        }
    }
}
#pragma thumb reset
