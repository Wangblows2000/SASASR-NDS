#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
} UnkStruct_020215d0;

extern void *gHudWinStars;
s32 MissionMode_GetStarsForScore(void *, s32);
void HudWinStars_StartBigBurst(void *, s32);
void RacerCounters_Set(void *, s32, s32, s32);
void STAudio_PlayNext(u32, s32);
void STAudio_SetFreqOffset(u32, s32 *);

void MissionMode_UpdateStars(UnkStruct_020215d0 *p, u8 flag) {
    s32 lvl;
    s32 cur;
    BOOL first;
    cur = *(s32 *)(p->f8 + 0x7e0);
    lvl = MissionMode_GetStarsForScore(p, *(s32 *)(p->f8 + 0x7d0));
    first = FALSE;
    if (lvl == 0) {
        first = TRUE;
        lvl++;
        flag = FALSE;
    }
    if (lvl > cur && flag) {
        HudWinStars_StartBigBurst(gHudWinStars, 8);
    }
    if (lvl != cur) {
        RacerCounters_Set(p->f8 + 0x7b4, 10, lvl, 1);
        if (!first) {
            if (lvl > cur) {
                STAudio_PlayNext(0x0dc660dd, 0);
            } else if (lvl < cur) {
                s32 tmp = 0x800;
                STAudio_SetFreqOffset(0x919ec5a3, &tmp);
                STAudio_PlayNext(0x919ec5a3, 0);
            }
        }
    }
}

#pragma thumb reset
