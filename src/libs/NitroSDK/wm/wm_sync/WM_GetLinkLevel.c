#include <nitro/types.h>

typedef struct UnkSub_020de890 {
    u16 state;      /* 0x000 */
    u8 pad002[0xbc - 2];
    u16 fbc;        /* 0x0bc */
    u8 pad0be[0x182 - 0xbe];
    u16 f182;       /* 0x182 */
} UnkSub_020de890;

typedef struct UnkWork_020de890 {
    u32 f0;
    UnkSub_020de890 *sub;   /* 0x4 */
} UnkWork_020de890;

UnkWork_020de890 *WMi_GetSystemWork(void);
s32 WMi_CheckInitialized(void);
void DC_InvalidateRange(void *p, u32 size);

#pragma thumb on

u16 WM_GetLinkLevel(void) {
    UnkWork_020de890 *w = WMi_GetSystemWork();
    if (WMi_CheckInitialized() != 0) {
        return 0;
    }
    DC_InvalidateRange(&w->sub->state, 2);
    switch (w->sub->state) {
    case 9:
        DC_InvalidateRange(&w->sub->f182, 2);
        if (w->sub->f182 == 0) {
            return 0;
        }
    case 10:
    case 11:
        DC_InvalidateRange(&w->sub->fbc, 2);
        return w->sub->fbc;
    default:
        return 0;
    }
}

#pragma thumb reset
