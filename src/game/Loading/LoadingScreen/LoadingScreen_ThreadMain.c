#include <nitro/types.h>
typedef struct { u32 f0; u32 f4; u32 f8; } UnkStruct_021149f8;
extern UnkStruct_021149f8 sLoadingScreen;
void NNS_SndMain(void);
void OS_YieldThread(void);

#pragma thumb on
void LoadingScreen_ThreadMain(void) {
    u32 v;
    for (;;) {
        v = *(vu32 *)0x02fffc3c;
        if (v != sLoadingScreen.f8) {
            NNS_SndMain();
            sLoadingScreen.f8 = v;
        }
        OS_YieldThread();
    }
}
#pragma thumb reset
