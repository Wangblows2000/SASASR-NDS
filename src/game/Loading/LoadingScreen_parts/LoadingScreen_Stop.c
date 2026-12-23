// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

struct UnkClass_02018090 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    u8 pad4[0x24];
    u8 b28;
};
struct UnkStruct_021149f8_LoadingScreen_Stop {
    u8 b0;
    u8 b1;
    u8 pad2[2];
    void *f4;
    u32 f8;
    u32 fc;
    UnkClass_02018090 *f10;
};
extern "C" UnkStruct_021149f8_LoadingScreen_Stop sLoadingScreen;
extern "C" UnkClass_02018090 *sLoadingSprites[6];
extern "C" u8 sLoadingThread[];
extern "C" u8 *gRenderList;
extern "C" void *gAudioManager;
extern "C" void OS_DestroyThread(void *);
extern "C" void SpriteRenderer_ClearOam(void);
extern "C" void AnimatedSprite_Unload(UnkClass_02018090 *);
extern "C" void Sprite_Unload(UnkClass_02018090 *);
extern "C" void BgScreen_UnloadVram(void *);
extern "C" void BgScreen_Unload(void *);
extern "C" void AudioManager_Unmute(void *);

#pragma thumb on
extern "C" void LoadingScreen_Stop(void) {
    int i;
    if (sLoadingScreen.b1) {
        OS_DestroyThread(sLoadingThread);
        sLoadingScreen.b1 = 0;
        SpriteRenderer_ClearOam();
        for (i = 0; i < 6; i++) {
            if (sLoadingSprites[i] != NULL) {
                sLoadingSprites[i]->b28 = 0;
                sLoadingSprites[i]->v3();
                AnimatedSprite_Unload(sLoadingSprites[i]);
                sLoadingSprites[i] = 0;
            }
        }
        if (sLoadingScreen.f10 != NULL) {
            sLoadingScreen.f10->b28 = 0;
            sLoadingScreen.f10->v3();
            Sprite_Unload(sLoadingScreen.f10);
            sLoadingScreen.f10 = 0;
        }
        if (sLoadingScreen.f4 != NULL) {
            BgScreen_UnloadVram(sLoadingScreen.f4);
            BgScreen_Unload(sLoadingScreen.f4);
            sLoadingScreen.f4 = 0;
        }
        if (gRenderList != NULL) {
            gRenderList[0x2017] = 1;
        }
    }
    AudioManager_Unmute(gAudioManager);
}
#pragma thumb reset
