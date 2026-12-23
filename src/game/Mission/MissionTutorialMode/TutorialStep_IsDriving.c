#include <nitro/types.h>

extern s32 kTutorialDriveSpeed;

#pragma thumb on
BOOL TutorialStep_IsDriving(u8 *p)
{
    if (*(s32 *)(p + 0x8c4) > kTutorialDriveSpeed)
        return TRUE;
    return FALSE;
}
#pragma thumb reset
