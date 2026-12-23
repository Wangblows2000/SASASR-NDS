#include <nitro/types.h>

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} UnkStruct_020d9ce4;

typedef struct {
    u8 _0[0x58];
    u16 x1;   /* 0x58 */
    u16 y1;   /* 0x5a */
    u8 dx1;   /* 0x5c */
    u8 dy1;   /* 0x5d */
    u16 x2;   /* 0x5e */
    u16 y2;   /* 0x60 */
    u8 dx2;   /* 0x62 */
    u8 dy2;   /* 0x63 */
} UnkSysInfo_020d9ce4;

s32 TP_CalcCalibrateParam(UnkStruct_020d9ce4 *p, u16 x1, u16 y1, u8 dx1, u8 dy1, u16 x2, u16 y2, u8 dx2, u8 dy2);

#pragma thumb on
BOOL TP_GetUserInfo(UnkStruct_020d9ce4 *p) {
    UnkSysInfo_020d9ce4 *info = (UnkSysInfo_020d9ce4 *)0x02fffc80;
    u16 x1 = info->x1;
    u16 y1 = info->y1;
    u8 dx1 = info->dx1;
    u8 dy1 = info->dy1;
    u16 x2 = info->x2;
    u16 y2 = info->y2;
    u8 dx2 = info->dx2;
    u8 dy2 = info->dy2;

    if ((x1 == 0 && x2 == 0 && y1 == 0 && y2 == 0) ||
        TP_CalcCalibrateParam(p, x1, y1, dx1, dy1, x2, y2, dx2, dy2) != 0) {
        p->a = 0;
        p->b = 0;
        p->c = 0;
        p->d = 0;
        return TRUE;
    }
    return TRUE;
}
#pragma thumb reset
