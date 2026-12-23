#include <nitro/types.h>
#include "libs/NitroSystem/snd/main.h"
#include "libs/NitroSDK/snd/snd_command.h"
#include "libs/NitroSDK/snd/snd_interface.h"
#include "libs/NitroSDK/snd/snd_main.h"
#include "libs/NitroSDK/spi/pm.h"
#include "libs/NitroSystem/snd/capture.h"
#include "libs/NitroSystem/snd/player.h"
#include "libs/NitroSystem/snd/resource_mgr.h"
#include "libs/NitroSystem/snd/sndarc_stream.h"

/* sState_main (sub-objects at 0x02126384 / 0x02126394 are separate symbols) */

/* sLocks_resource_mgr: channel / alarm allocation masks */

#pragma thumb on

void NNS_SndInit(void) {
    if (sState_main.initialized == 0) {
        sState_main.initialized = 1;
        SND_Init();
        sState_main.preSleepCallback.callback = ((void (*)(void *))BeginSleep_main);
        sState_main.preSleepCallback.arg = NULL;
        sState_main.postSleepCallback.callback = ((void (*)(void *))EndSleep_main);
        sState_main.postSleepCallback.arg = NULL;
        PM_PrependPreSleepCallback((s32)&sState_main.preSleepCallback);
        PM_AppendPostSleepCallback((s32)&sState_main.postSleepCallback);
        NNSi_SndInitResourceMgr();
        NNSi_SndCaptureInit();
        NNSi_SndPlayerInit();
        sState_main.curDriverInfo = -1;
        sState_main.driverInfoFirstFlag = 1;
    }
}

void NNS_SndMain(void) {
    while (SND_RecvCommandReply(0) != 0) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}

void BeginSleep_main(void) {
    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    s32 t0 = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(t0);
}

void EndSleep_main(void) {
    NNSi_SndCaptureEndSleep();
}

#pragma thumb reset

