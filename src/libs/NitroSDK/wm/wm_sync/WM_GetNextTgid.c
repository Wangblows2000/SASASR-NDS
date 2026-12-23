#include <nitro/types.h>

typedef struct UnkDate_020dea4c {
    u32 year;   /* 0x0 */
    u32 month;  /* 0x4 */
    u32 day;    /* 0x8 */
} UnkDate_020dea4c;

extern u32 sTgid_wm_sync;
void RTC_Init(void);
s32 RTC_GetTime(UnkDate_020dea4c *d);

#pragma thumb on

u16 WM_GetNextTgid(void) {
    UnkDate_020dea4c d;
    if (sTgid_wm_sync == 0x10000) {
        RTC_Init();
        if (RTC_GetTime(&d) == 0) {
            sTgid_wm_sync = (u16)(d.day + (d.month << 8));
        }
    }
    sTgid_wm_sync = (u16)(sTgid_wm_sync + 1);
    return (u16)sTgid_wm_sync;
}

#pragma thumb reset
