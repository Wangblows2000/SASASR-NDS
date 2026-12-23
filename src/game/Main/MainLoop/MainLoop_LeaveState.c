// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Scene_02016cec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual void Set(s32 a);
};

struct Screen_02016cec {
    virtual void v0();
    virtual void v1();
    virtual void Fade(s32 a, s32 b);
    u8 pad4[0x12 - 4];
    u8 f12;
};

struct Net_02016cec {
    u8 pad0[0x28];
    void *f28;
};

struct G_02016cec {
    u8 pad0[0x648];
    u32 f648;
    u8 f64c;
};

extern "C" {

extern void *gAudioManager;
extern void *gFrontEndParams;
extern void *gFrontEnd;
extern void *gScreenManager;
extern void *gDisplay;
extern Net_02016cec *data_027e018c;
extern void *gRace;
extern void *gRenderList;
extern Screen_02016cec *gScreenFade;
extern G_02016cec *data_027e0060;
extern void *gAssetCache;

Scene_02016cec *STAudio_GetManager(void);
void AudioManager_Update(void *p, s32 a);
void AudioManager_unk_0205ee54(void *p);
void AudioManager_UnloadGameAudio(void *p);
void FrontEndParams_Unload(void *p);
void _ZdlPv(void *p);
void FrontEnd_dtor(void *p);
void ScreenManager_ExitScreen(void *p);
void ScreenManager_ExitFrontEnd(void *p);
void Display_Reset(void *p);
void NetLink_SetFreeRunning(void *p, s32 a);
void Race_Shutdown(void *p);
void RenderList_Clear(void *p, s32 a);
void RenderList_Add(void *p, void *q, s32 a);
void MainLoop_DestroyRaceObjects(void);
void AssetCache_Clear(void *p);
void ScreenFade_SetLevel(void *p, u32 c, u32 n);
void MainLoop_LeaveState(u32 mode);

}

#pragma thumb on

void MainLoop_LeaveState(u32 mode)
{
    void *p;

    switch (mode) {
    case 0:
    case 1:
        break;
    case 2:
        STAudio_GetManager()->Set(0);
        AudioManager_Update(gAudioManager, 0);
        AudioManager_unk_0205ee54(gAudioManager);
        FrontEndParams_Unload(gFrontEndParams);
        _ZdlPv(gFrontEndParams);
        gFrontEndParams = 0;
        p = gFrontEnd;
        if (p != 0) {
            FrontEnd_dtor(p);
            _ZdlPv(p);
        }
        gFrontEnd = 0;
        ScreenManager_ExitScreen(gScreenManager);
        ScreenManager_ExitFrontEnd(gScreenManager);
        Display_Reset(gDisplay);
        AudioManager_UnloadGameAudio(gAudioManager);
        break;
    case 3:
        if (data_027e018c->f28 != 0) {
            NetLink_SetFreeRunning(data_027e018c->f28, 1);
        }
        AudioManager_Update(gAudioManager, 0);
        AudioManager_UnloadGameAudio(gAudioManager);
        Race_Shutdown(gRace);
        RenderList_Clear(gRenderList, 0);
        RenderList_Add(gRenderList, gScreenFade, 3);
        {
            G_02016cec *g = data_027e0060;
            g->f64c = 0;
            g->f648 = 0;
        }
        MainLoop_DestroyRaceObjects();
        AssetCache_Clear(gAssetCache);
        gScreenFade->f12 = 1;
        ScreenFade_SetLevel(gScreenFade, 0x7fff, 0x1f);
        gScreenFade->Fade(1, 0);
        AudioManager_unk_0205ee54(gAudioManager);
        AudioManager_Update(gAudioManager, 0);
        Display_Reset(gDisplay);
        break;
    }
}

#pragma thumb reset
