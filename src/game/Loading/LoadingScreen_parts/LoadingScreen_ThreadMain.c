#include <nitro/types.h>
#include "game/Loading/LoadingScreen.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSystem/snd/main.h"

typedef struct UnkStruct_021149f8_LoadingScreen_ThreadMain UnkStruct_021149f8_LoadingScreen_ThreadMain;

struct UnkStruct_021149f8_LoadingScreen_ThreadMain { u32 f0; u32 f4; u32 f8; };

#pragma thumb on
void LoadingScreen_ThreadMain(void) {
    u32 v;
    for (;;) {
        v = *(vu32 *)DSSHARED(0x02fffc3c);
        if (v != (*(UnkStruct_021149f8_LoadingScreen_ThreadMain *)&sLoadingScreen).f8) {
            NNS_SndMain();
            (*(UnkStruct_021149f8_LoadingScreen_ThreadMain *)&sLoadingScreen).f8 = v;
        }
        OS_YieldThread();
    }
}
#pragma thumb reset
