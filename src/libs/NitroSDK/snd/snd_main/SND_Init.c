/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sInitialized_snd_main[];
extern u8 sSndMutex[];
s32 OS_InitMutex();
s32 SND_CommandInit();
s32 SND_AlarmInit();

void SND_Init(void) {
    if (*(u32 *)sInitialized_snd_main == 0) {
        *(u32 *)sInitialized_snd_main = 1;
        OS_InitMutex(sSndMutex, 1);
        SND_CommandInit();
        SND_AlarmInit();
    }
}

#pragma thumb reset
