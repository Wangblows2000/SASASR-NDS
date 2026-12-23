#include <nitro/types.h>

typedef struct {
    u8 pad[0xb08];
    s32 fb08;
} UnkG_0200741c;

extern UnkG_0200741c *gGameData;
extern char data_02103310[];
extern u8 gUiSceneManager[];

void OS_SPrintf(char *, const char *, ...);
void UiSceneManager_PlayAnim(void *, u32, u32, u32, s32, s32);

#pragma thumb on

void Hud_ShowLapTime(u8 *o, u32 t, u32 best)
{
    if (gGameData->fb08 == 0x10) {
        return;
    }
    OS_SPrintf((char *)(o + 0x2c), data_02103310, t / 3600, (t % 3600) / 60, (t % 60) * 100 / 6);
    if (t == best || best == (u32)-1 || best == 0) {
        UiSceneManager_PlayAnim(gUiSceneManager, 0x635b0e5b, 0xc294600c, 0x63e919ba, 0, 1);
    } else if (t > best) {
        UiSceneManager_PlayAnim(gUiSceneManager, 0x635b0e5b, 0x54de029f, 0x6ba3b817, 0, 1);
    } else {
        UiSceneManager_PlayAnim(gUiSceneManager, 0x635b0e5b, 0xed7d937d, 0x8cd55edd, 0, 1);
    }
}

#pragma thumb reset
