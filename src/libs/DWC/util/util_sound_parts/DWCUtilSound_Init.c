#include <nitro/types.h>
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSystem/snd/main.h"
#include "libs/NitroSystem/snd/player.h"
#include "libs/NitroSystem/snd/sndarc.h"
#include "libs/NitroSystem/snd/sndarc_player.h"

#pragma thumb on

void DWCUtilSound_Init(void) {
    u32 tmp;
    s32 i;
    sWork_util_sound = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(0xac, 4);
    sWork_util_sound->sdat = (void *)DWCUtilFile_Load(data_0210e290, &tmp, 0x20);
    NNS_SndInit();
    NNS_SndArcInitOnMemory((W44StrmFile_NNS_SndArcInitOnMemory *)sWork_util_sound, (const void *)(u32)sWork_util_sound->sdat);
    NNS_SndArcPlayerSetup(0);
    NNS_SndHandleInit(((u8 *)&sWork_util_sound->handle));
    for (i = 0; i < 32; i++) {
        NNS_SndPlayerSetPlayerVolume(i, 0x7f);
        NNS_SndPlayerSetPlayableSeqCount(i, 1);
        NNS_SndPlayerSetAllocatableChannel(i, 0);
    }
    sWork_util_sound->task = (void *)((u32 (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, DWCUtilSound_Main, 0, 200);
}

#pragma thumb reset
