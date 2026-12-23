#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[0x14]; s32 f14; } UnkStruct_02114d84;
extern UnkStruct_02114d84 sRacerShared;
void Racer_SetDriveState(u8 *, s32);
void STAudio_Play(u32, s32, s32);
void Racer_StartBoost(u8 *p, s32 *a) {
    s32 t;
    if (*(s32 *)(p + 0x854) < *a) *(s32 *)(p + 0x854) = *a;
    t = (*a * (*(s32 *)(p + 0x72c) / 4)) >> 12;
    if (*(s32 *)(p + 0x91c) < t) *(s32 *)(p + 0x91c) = t;
    Racer_SetDriveState(p, 1);
    if (sRacerShared.f14 != 0 && *(s32 *)(p + 0x814) != 2) {
        *(s32 *)(p + 0x91c) += 0x9c4;
        if (*(s32 *)(p + 0x91c) > *(s32 *)(p + 0x72c)) *(s32 *)(p + 0x91c) = *(s32 *)(p + 0x72c);
    }
    if (*(s32 *)(p + 0x834) == 0) {
        STAudio_Play(0xcb11cc6a, 0, 0);
    }
}
#pragma thumb reset
