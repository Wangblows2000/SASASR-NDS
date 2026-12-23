#include <nitro/types.h>

typedef struct UnkStruct_020297c0 {
    u8 pad0[0x120];
    u8 f120;
    u8 pad121[0x764 - 0x121];
    void *f764;
    u8 pad768[0xb58 - 0x768];
    s32 fb58;
} UnkStruct_020297c0;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
    u8 pad778[4];
    s32 f77c;
} G_020297c0;

extern G_020297c0 *gRace;
extern UnkStruct_020297c0 *gRacers[];
BOOL Racer_IsAheadOf(UnkStruct_020297c0 *a, UnkStruct_020297c0 *b);
void RacerAnimator_PlayNegativeReaction(void *p);
void RacerAnimator_PlayPositiveReaction(void *p);

#pragma thumb on

void Racer_UpdateRacePosition(UnkStruct_020297c0 *p)
{
    s32 old = p->fb58;
    s32 i;
    p->fb58 = gRace->f774;
    for (i = 0; i < gRace->f774; i++) {
        if (gRacers[i] != p && Racer_IsAheadOf(p, gRacers[i]))
            p->fb58--;
    }
    if (p->f120 != 0 && gRace->f77c == 2) {
        if (p->fb58 > old)
            RacerAnimator_PlayNegativeReaction(p->f764);
        else if (p->fb58 < old)
            RacerAnimator_PlayPositiveReaction(p->f764);
    }
}

#pragma thumb reset
