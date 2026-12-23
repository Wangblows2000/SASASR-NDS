#include <nitro/types.h>
#include "libs/DWC/util/util_sound.h"
#include "libs/NitroSystem/snd/main.h"
#include "libs/NitroSystem/snd/player.h"
#include "libs/NitroSystem/snd/sndarc_player.h"

#pragma thumb on

void DWCUtilSound_PlaySe(s32 p0) {
    NNS_SndArcPlayerStartSeqArc((*(u32 *)((u8 *)&sWork_util_sound) + 0xa0), 0, p0);
}

void DWCUtilSound_SetVolume(s32 p0) {
    ((s32 (*)())NNS_SndPlayerSetVolume)((*(u32 *)((u8 *)&sWork_util_sound) + 0xa0), p0);
}

void DWCUtilSound_SetPitch(s32 p0, s32 p1) {
    NNS_SndPlayerSetTrackPitch((*(u32 *)((u8 *)&sWork_util_sound) + 0xa0), p0, p1);
}

void DWCUtilSound_StopSe(void) {
    ((s32 (*)())NNS_SndPlayerStopSeq)((*(u32 *)((u8 *)&sWork_util_sound) + 0xa0), 0);
}

void DWCUtilSound_Main(void) {
    NNS_SndMain();
}

#pragma thumb reset

