#include <nitro/types.h>

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[2];
    s16 *f4;
    u32 f8;
    vu32 fc;
    u32 f10;
    void *f14;
    vu32 f18;
    u32 f1c;
    u32 f20;
    volatile u64 f24;
    u64 f2c;
} Player_0203cb18;

typedef struct {
    u8 pad0[0x11];
    u8 b11;
} Fade_0203cb18;

typedef struct {
    u8 pad0[0x4c];
    u8 b4c;
} G18_0203cb18;

typedef struct {
    u8 data[0x48];
} File_0203cb18;

extern Player_0203cb18 sMovie;
extern u8 sMovieAlarm[];
extern G18_0203cb18 *gPad;
extern void *gDebugMenu;
extern Fade_0203cb18 *gScreenFade;

void FS_InitFile(File_0203cb18 *f);
BOOL FS_OpenFile(File_0203cb18 *f, const char *path);
void FS_CloseFile(File_0203cb18 *f);
void *Mods_Open(File_0203cb18 *f, s32 n);
u32 Mods_GetFrameCount(void *mv);
u32 Mods_GetSamplesPerBlock(void *mv);
u32 Mods_GetSampleRate(void *mv);
u32 Mods_GetFrameRate(void *mv);
BOOL Mods_NextFrame(void *mv);
void Mods_DecodeFrame(void *mv);
u32 Mods_GetAudioBlockCount(void *mv);
void Mods_DecodeAudioBlock(void *mv, s16 *buf);
void Mods_SkipFrame(void *mv);
void Mods_DrawFrame(void *mv, u32 vram, u32 a, u32 b);
void Mods_Close(void *mv);
void *_Znam(u32 size);
void _ZdaPv(void *p);
void memset(void *p, s32 v, u32 n);
void OS_CreateAlarm(void *alarm);
u64 OS_GetTick(void);
void OS_SetPeriodicAlarm(void *alarm, u64 start, u64 period, void (*cb)(void *), void *arg);
void OS_CancelAlarm(void *alarm);
void Movie_OnFrameTimer(void *arg);
void Movie_OnAudioBlockPlayed(void *arg);
void SND_StopTimer(s32 a, s32 b, s32 c, s32 d);
void SND_StartTimer(s32 a, s32 b, s32 c, s32 d);
void SND_UnlockChannel(s32 a, s32 b);
void SND_FlushCommand(s32 a);
void PM_GoSleepMode(s32 a, s32 b, s32 c);
void DC_StoreAll(void);
void DC_StoreRange(void *p, u32 n);
void SND_LockChannel(s32 a, s32 b);
void SND_SetupChannelPcm(s32 ch, s32 fmt, void *data, s32 loop, s32 loopStart, u32 loopLen, s32 vol, s32 shift, u32 timer, s32 pan);
void SND_SetupAlarm(s32 no, u32 tick, u32 period, void (*cb)(void *), void *arg);
u32 OS_GetConsoleType(void);
void Pad_UpdateTouch(G18_0203cb18 *g);
BOOL DebugMenu_IsOpen(void *p);
void DebugMenu_IsPadEnabled(void *p, s32 v);
void ScreenFade_FadeTo(Fade_0203cb18 *f, u32 col, s32 a, s32 b);
void BgScreen_UnloadVram(void);
void BgScreen_Unload(void *p);

#pragma thumb on

static inline u16 ReadKeys_0203cb18(void)
{
    u16 k = (u16)(((*(vu16 *)0x04000130 | *(vu16 *)0x02ffffa8) ^ 0x2fff) & 0x2fff);
    return (u16)(k & ~((k & 0x40) << 1) & ~((k & 0x20) >> 1));
}

static inline BOOL Check_0203cb18(void)
{
    G18_0203cb18 *g = gPad;
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    return g->b4c;
}

static inline BOOL SndOn_0203cb18(void)
{
    return (OS_GetConsoleType() & 0x40000000) || (OS_GetConsoleType() & 0x80000000);
}

static inline void Stop_0203cb18(void)
{
    SND_StopTimer(1, 0, 1, 0);
    SND_UnlockChannel(1, 0);
    SND_FlushCommand(1);
}

void Movie_RunPlayback(const char *path)
{
    File_0203cb18 file;
    u32 w;
    u8 started;
    u16 prevKeys;
    u8 skipping;
    void *mv;
    u32 decoded;
    u32 total;
    u32 spf;
    u8 waitFlag;
    u64 n;
    s32 j;
    u32 spf64;
    u32 spf2;
    s32 th;
    s32 frame;
    u32 q;
    u32 timer;
    u32 x;
    u16 keys;
    u32 i;

    started = 0;
    prevKeys = ReadKeys_0203cb18();
    skipping = 0;
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, path)) {
        return;
    }
    mv = Mods_Open(&file, 6);
    if (mv == 0) {
        return;
    }
    decoded = 0;
    frame = 0;
    total = Mods_GetFrameCount(mv);
    spf = Mods_GetSamplesPerBlock(mv);
    {
        u64 rate = 0xffb0ffULL / (0xffb0ffULL / Mods_GetSampleRate(mv));
        q = (u32)((rate << 24) / ((u64)spf * Mods_GetFrameRate(mv)));
    }
    sMovie.f1c = 7 * (q + 1);
    sMovie.f4 = _Znam(sMovie.f1c * spf * 2);
    memset(sMovie.f4, 0, sMovie.f1c * spf * 2);
    sMovie.f20 = 0;
    sMovie.f2c = 0;
    sMovie.f10 = 0;
    sMovie.fc = 1;
    waitFlag = 0;
    sMovie.f8 = 0;
    OS_CreateAlarm(sMovieAlarm);
    {
        u64 tick = OS_GetTick();
        u32 period = (u32)((((1000000ULL << 24) / Mods_GetFrameRate(mv)) * 0x82eaULL >> 6) / 1000);
        OS_SetPeriodicAlarm(sMovieAlarm, tick + 5, period, Movie_OnFrameTimer, 0);
    }
    if (Mods_NextFrame(mv)) {
        spf64 = spf >> 6;
        spf2 = spf << 1;
        th = (q + 1) * 3;
        do {
            if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
                if (started) {
                    Stop_0203cb18();
                }
                PM_GoSleepMode(0xc, 0, 0);
                if (started) {
                    memset(sMovie.f4, 0, sMovie.f1c * spf * 2);
                    DC_StoreAll();
                    if (sMovie.f2c > sMovie.f24) {
                        sMovie.f2c -= sMovie.f24;
                    } else {
                        sMovie.f2c = 0;
                    }
                    sMovie.f24 = 0;
                    sMovie.f20 = (u32)sMovie.f2c * spf;
                    if (sMovie.f20 == sMovie.f1c * spf) {
                        sMovie.f20 = 0;
                    }
                    timer = 0xffb0ff / Mods_GetSampleRate(mv);
                    x = spf64 * (timer << 1);
                    DC_StoreRange(sMovie.f4, sMovie.f1c * spf * 2);
                    SND_LockChannel(1, 0);
                    SND_SetupChannelPcm(0, 1, sMovie.f4, 1, 0, (sMovie.f1c * spf) >> 1, 0x7f, 0, timer, 0x40);
                    SND_SetupAlarm(0, x, x, Movie_OnAudioBlockPlayed, 0);
                    SND_StartTimer(1, 0, 1, 0);
                    SND_FlushCommand(1);
                }
            }
            Mods_DecodeFrame(mv);
            decoded++;
            if (SndOn_0203cb18() && Mods_GetSampleRate(mv)) {
                n = Mods_GetAudioBlockCount(mv);
                j = 0;
                if (j < n) {
                    w = sMovie.f20;
                    do {
                        if (started) {
                            while ((u64)sMovie.f1c - (sMovie.f2c - sMovie.f24) == 0) {
                            }
                        }
                        Mods_DecodeAudioBlock(mv, sMovie.f4 + w);
                        DC_StoreRange(sMovie.f4 + sMovie.f20, spf2);
                        w = sMovie.f20 = sMovie.f20 + spf;
                        if (w == sMovie.f1c * spf) {
                            w = sMovie.f20 = 0;
                        }
                        (sMovie.f2c)++;
                        j++;
                    } while (j < n);
                }
                if (!started && decoded >= 6) {
                    timer = 0xffb0ff / Mods_GetSampleRate(mv);
                    x = spf64 * (timer << 1);
                    DC_StoreRange(sMovie.f4, sMovie.f1c * spf * 2);
                    started = 1;
                    SND_LockChannel(1, 0);
                    SND_SetupChannelPcm(0, 1, sMovie.f4, 1, 0, (sMovie.f1c * spf) >> 1, 0x7f, 0, timer, 0x40);
                    SND_SetupAlarm(0, x, x, Movie_OnAudioBlockPlayed, 0);
                    SND_StartTimer(1, 0, 1, 0);
                    SND_FlushCommand(1);
                }
            }
            if (decoded >= 6 || !Mods_GetSampleRate(mv)) {
                s32 diff = (s32)(sMovie.f2c - sMovie.f24);
                if (sMovie.b1 || (diff <= th && !waitFlag && Mods_GetSampleRate(mv))) {
                    Mods_SkipFrame(mv);
                    waitFlag = 1;
                } else {
                    while (sMovie.fc == 0) {
                    }
                    while (sMovie.f18 != 1) {
                    }
                    sMovie.f18 = 0;
                    Mods_DrawFrame(mv, sMovie.f10 == 0 ? 0x06820000 : 0x06800000, 0x100, 0);
                    waitFlag = 0;
                    sMovie.fc = 0;
                }
            }
            keys = ReadKeys_0203cb18();
            Pad_UpdateTouch(gPad);
            if (keys != prevKeys || Check_0203cb18()) {
                prevKeys = keys;
                if (sMovie.b1 == 0 && ((keys & 1) || (keys & 8) || Check_0203cb18())) {
                    if (gScreenFade->b11 == 0 && !skipping) {
                        sMovie.f8 = 0x1e;
                        skipping = 1;
                        ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, skipping << 12);
                    }
                }
            }
            if (++frame == total) {
                break;
            }
            if (frame == 3) {
                ScreenFade_FadeTo(gScreenFade, 0x7fff, 0, 0x2000);
            }
            if (frame == total - 0x1e) {
                ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, 0x1000);
            }
            if (skipping) {
                if (sMovie.f8 == 0) {
                    break;
                }
                sMovie.f8--;
            }
        } while (Mods_NextFrame(mv));
    }
    if (!skipping) {
        for (i = 0; i < 5; i++) {
            while (sMovie.fc == 0) {
            }
            while (sMovie.f18 != 1) {
            }
            sMovie.f18 = 0;
            Mods_DrawFrame(mv, sMovie.f10 == 0 ? 0x06820000 : 0x06800000, 0x100, 0);
            sMovie.fc = 0;
        }
    }
    if (SndOn_0203cb18() && started == 1) {
        Stop_0203cb18();
    }
    OS_CancelAlarm(sMovieAlarm);
    _ZdaPv(sMovie.f4);
    Mods_Close(mv);
    FS_CloseFile(&file);
    *(vu32 *)0x04001000 &= 0xffffe0ff;
    if (sMovie.f14) {
        BgScreen_UnloadVram();
        BgScreen_Unload(sMovie.f14);
        sMovie.f14 = 0;
    }
}

#pragma thumb reset
