#include <nitro/types.h>
#include <w44/sndsys.h>

#pragma thumb on

void SND_Init(void);
void PM_PrependPreSleepCallback(W44Callback *cb);
void PM_AppendPostSleepCallback(W44Callback *cb);
void NNSi_SndInitResourceMgr(void);
void NNSi_SndCaptureInit(void);
void NNSi_SndPlayerInit(void);
void BeginSleep_main(void *arg);
void EndSleep_main(void *arg);

void NNS_SndInit(void) {
    if (sState_main.initialized == 0) {
        sState_main.initialized = 1;
        SND_Init();
        sState_main.cb0.func = BeginSleep_main;
        sState_main.cb0.arg = NULL;
        sState_main.cb1.func = EndSleep_main;
        sState_main.cb1.arg = NULL;
        PM_PrependPreSleepCallback(&sState_main.cb0);
        PM_AppendPostSleepCallback(&sState_main.cb1);
        NNSi_SndInitResourceMgr();
        NNSi_SndCaptureInit();
        NNSi_SndPlayerInit();
        sState_main.f0 = -1;
        sState_main.f4 = 1;
    }
}

#pragma thumb reset
