#include <nitro/types.h>
#include "base.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#endif

typedef struct UnkStruct_02016788 UnkStruct_02016788;

struct UnkStruct_02016788 {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad3;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
};

extern UnkStruct_02016788 gMainLoop;
extern u32 sLastUpdateTime;
extern u32 sLastFrameTime;
extern u32 gFrameTimeUs;
extern void *gPad;
extern void *gDebugMenu;
extern u8 *gScreenManager;
extern void *gAudioManager;
extern void *data_027e0060;
extern void *gRace;
extern void *data_027e018c;
extern void *gDisplay;
extern void *gRenderList;

void FrameTime_Update(void);
u64 OS_GetTick(void);
void UiVramQueue_FreeBuffers(void);
void Pad_Update(void *p);
BOOL DebugMenu_ShouldUpdateGame(void *p);
void func_0203c918(void);
void ScreenManager_Update(void *p);
void EntityManager_Update(void *p);
void Race_Update(void *p);
void AudioManager_Update(void *p, u32 v);
void NetManager_DispatchEvents(void *p, s32 a, void (*cb)(void));
void NetStatus_OnEvent(void);
void NetManager_unk_02043120(void *p);
void Display_BeginFrame(void *p);
void DebugMenu_unk_0203c90c(void *p);
void ScreenManager_Draw(void *p, s32 a);
void RenderList_Draw(void *p, s32 n);
void func_0203c91c(void);
void Display_EndFrame(void *p);
#ifdef PLATFORM_DC
extern volatile u32 dc_frame_end_us;
#endif

static inline void GetTick(u32 *out) {
    *out = (u32)OS_GetTick();
}

#pragma thumb on
void MainLoop_RunFrame(void) {
    s32 n = 1;
    u32 d;
    u32 start;
    u32 t0;
    s32 i;
    u8 b;

    FrameTime_Update();
    t0 = gFrameTimeUs;
    b = gMainLoop.b0;
    if (b) {
        d = sLastFrameTime - sLastUpdateTime;
    } else {
        d = sLastFrameTime;
    }
#ifdef PLATFORM_DC
    /* Display_EndFrame has work here (2D, end of the scene), which the DS hardware did by itself. */
    if (d + dc_frame_end_us > 16000) {
#else
    if (d > 15000) {
#endif
        if (!b) {
            if (++gMainLoop.f8 >= 2) {
                gMainLoop.b0 = 1;
                gMainLoop.f8 = 0;
            }
        } else {
            gMainLoop.f8 = 0;
        }
    } else {
        gMainLoop.b0 = 0;
        gMainLoop.f8 = 0;
    }
    if (gMainLoop.b0) {
        n = 2;
    }
    GetTick((u32 *)&start);
    for (i = 0; i < n; i++) {
        gMainLoop.f14++;
        UiVramQueue_FreeBuffers();
        Pad_Update(gPad);
#ifdef PLATFORM_DC
        LocalSession_UpdatePads();
#endif
        if (DebugMenu_ShouldUpdateGame(gDebugMenu)) {
            func_0203c918();
            ScreenManager_Update(gScreenManager);
            if (gMainLoop.fc == 3) {
                EntityManager_Update(data_027e0060);
                Race_Update(gRace);
            }
        }
        if (gMainLoop.b2) break;
    }
    sLastUpdateTime = ((u32)OS_GetTick() - start) * 64000 / 33514 / n;
    AudioManager_Update(gAudioManager, t0 / 1000);
    if (gScreenManager[0x1c] == 0) {
        NetManager_DispatchEvents(data_027e018c, 0, NetStatus_OnEvent);
    }
    NetManager_unk_02043120(data_027e018c);
    Display_BeginFrame(gDisplay);
    DebugMenu_unk_0203c90c(gDebugMenu);
#ifdef PLATFORM_DC
    /* Opaque pixels of a translucent polygon hide on the DS what is drawn behind them later; the PVR
     * can only do that for whole polygons. So the messages of a race are drawn after the race. */
    if (gMainLoop.fc == 3) {
        LocalSplit_Draw(gRenderList, n);
        ScreenManager_Draw(gScreenManager, 1);
    } else {
        ScreenManager_Draw(gScreenManager, 1);
        LocalSplit_Draw(gRenderList, n);
    }
#else
    ScreenManager_Draw(gScreenManager, 1);
    RenderList_Draw(gRenderList, n);
#endif
    func_0203c91c();
    sLastFrameTime = ((u32)OS_GetTick() - start) * 64000 / 33514;
    Display_EndFrame(gDisplay);
}
#pragma thumb reset
