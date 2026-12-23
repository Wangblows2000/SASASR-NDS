#include <nitro/types.h>

typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData_020371b4;

typedef struct {
    u8 pad00[0x38];
    u8 enabled;   /* 0x38 */
    u8 pad39[3];
    s32 x;        /* 0x3c */
    s32 y;        /* 0x40 */
    u8 started;   /* 0x44 */
    u8 pad45[7];
    u8 touching;  /* 0x4c */
    u8 locked;    /* 0x4d */
} UnkStruct_020371b4;

extern void *gDebugMenu;

BOOL DebugMenu_IsOpen(void *p);
void DebugMenu_IsPadEnabled(void *p, s32 v);
BOOL TP_CheckBusy(s32 v);
void TP_GetCalibratedResult(TPData_020371b4 *tp);
void TP_RequestSamplingAsync(void);

#pragma thumb on

static inline BOOL IsTouching(UnkStruct_020371b4 *p)
{
    if (DebugMenu_IsOpen(gDebugMenu) == 0) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (p->y >= 0 && p->x >= 0) {
        return TRUE;
    }
    return FALSE;
}

void Pad_UpdateTouch(UnkStruct_020371b4 *p)
{
    BOOL was;
    BOOL now;
    TPData_020371b4 tp;

    was = IsTouching(p);
    p->touching = 0;
    p->y = p->x = -1;
    if (p->enabled && TP_CheckBusy(1) == 0) {
        if (p->started) {
            TP_GetCalibratedResult(&tp);
            switch (tp.validity) {
            case 0:
                p->x = tp.x;
                p->y = tp.y;
                break;
            case 1:
                p->y = tp.y;
                break;
            case 2:
                p->x = tp.x;
                break;
            case 3:
                break;
            }
        }
        now = !was;
        if (now) {
            now = IsTouching(p);
        }
        p->touching = now;
        TP_RequestSamplingAsync();
        p->started = 1;
        if (p->locked) {
            p->touching = 0;
            p->y = p->x = -1;
        }
    }
}

#pragma thumb reset
