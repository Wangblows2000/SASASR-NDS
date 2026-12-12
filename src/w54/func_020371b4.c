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

extern void *data_021151ec;

BOOL func_0203c8f8(void *p);
void func_0203c8fc(void *p, s32 v);
BOOL func_020da1fc(s32 v);
void func_020d9e60(TPData_020371b4 *tp);
void func_020d9e00(void);

#pragma thumb on

static inline BOOL IsTouching(UnkStruct_020371b4 *p)
{
    if (func_0203c8f8(data_021151ec) == 0) {
        func_0203c8fc(data_021151ec, 0);
    } else {
        return FALSE;
    }
    if (p->y >= 0 && p->x >= 0) {
        return TRUE;
    }
    return FALSE;
}

void func_020371b4(UnkStruct_020371b4 *p)
{
    BOOL was;
    BOOL now;
    TPData_020371b4 tp;

    was = IsTouching(p);
    p->touching = 0;
    p->y = p->x = -1;
    if (p->enabled && func_020da1fc(1) == 0) {
        if (p->started) {
            func_020d9e60(&tp);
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
        func_020d9e00();
        p->started = 1;
        if (p->locked) {
            p->touching = 0;
            p->y = p->x = -1;
        }
    }
}

#pragma thumb reset
