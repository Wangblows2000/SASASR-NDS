#include <nitro/types.h>
#include "libs/NitroSDK/snd/snd_main.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/snd/snd_alarm.h"
#include "libs/NitroSDK/snd/snd_command.h"

#pragma thumb on

void SND_Init(void) {
    if (*(u32 *)sInitialized_snd_main == 0) {
        *(u32 *)sInitialized_snd_main = 1;
        ((s32 (*)())OS_InitMutex)(sSndMutex, 1);
        SND_CommandInit();
        SND_AlarmInit();
    }
}

void SNDi_LockMutex(void) {
    OS_LockMutex((OSMutex *)sSndMutex);
}

void SNDi_UnlockMutex(void) {
    OS_UnlockMutex((s32)sSndMutex);
}

#pragma thumb reset

