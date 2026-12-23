#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x4d];
    u8 sleeping;   /* 0x4d */
    u8 f4e;        /* 0x4e */
    u8 f4f;        /* 0x4f */
    u8 f50;        /* 0x50 */
} UnkStruct_02036e98;

typedef struct {
    u8 pad0[0x78c];
    u8 f78c;
} UnkG_02036e98;

extern void *gSaveCard;
extern void *gAudioManager;
extern void *data_027e018c;
extern UnkG_02036e98 *gRace;
extern u8 sRumblePaused;

BOOL SaveCard_IsBusy(void *p);
void AudioManager_Pause(void *p);
BOOL NetManager_GetLinkState(void *p);
void PM_GoSleepMode(s32 a, s32 b, s32 c);
BOOL PM_SetLCDPower(s32 a);
u8 AudioManager_IsMuted(void *p);
void Rumble_SetPaused(s32 a);
void AudioManager_Mute(void *p);
BOOL PM_GetLCDPower(void);
void OS_WaitVBlankIntr(void);
void GX_DispOn(void);
void AudioManager_Unmute(void *p);
void AudioManager_Resume(void *p);

void Pad_UpdateLid(UnkStruct_02036e98 *p) {
    BOOL r = FALSE;
    if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
        if (p->sleeping == 0) {
            p->f4e = 0;
            p->f4f = 0;
            if (SaveCard_IsBusy(gSaveCard) != 0 || p->f50 != 0) return;
            if (gAudioManager != 0) AudioManager_Pause(gAudioManager);
            if (NetManager_GetLinkState(data_027e018c) == 0) {
                PM_GoSleepMode(0xc, 0, 0);
                r = TRUE;
            } else {
                PM_SetLCDPower(0);
                p->sleeping = 1;
                p->f4e = AudioManager_IsMuted(gAudioManager);
                p->f4f = sRumblePaused;
                Rumble_SetPaused(1);
                if (p->f4e == 0) AudioManager_Mute(gAudioManager);
            }
        }
    } else if (p->sleeping != 0) {
        r = TRUE;
        if (PM_GetLCDPower() == 0) {
            if (PM_SetLCDPower(r) == 0) {
                do {
                    OS_WaitVBlankIntr();
                } while (PM_SetLCDPower(1) == 0);
            }
            GX_DispOn();
            if (gAudioManager != 0 && p->f4e == 0) AudioManager_Unmute(gAudioManager);
            if (p->f4f == 0) Rumble_SetPaused(0);
        }
        p->sleeping = 0;
    }
    if (r && gAudioManager != 0) {
        if (gRace != 0) {
            if (gRace->f78c == 0) AudioManager_Resume(gAudioManager);
        } else {
            AudioManager_Resume(gAudioManager);
        }
    }
}

#pragma thumb reset
