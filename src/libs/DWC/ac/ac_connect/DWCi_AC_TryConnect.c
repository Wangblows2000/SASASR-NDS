#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 2;
    u8 mode : 2;
    u8 hi : 4;
} UnkBits_0206e9b8;

s32 WCM_GetPhase(void);
typedef struct { u8 b[0xc0]; } UnkEnt_0206e9b8;
u32 DWCi_AC_GetPowerModeOption(u8 *c);
u32 DWCi_AC_GetAuthModeOption(u8 *c);
s32 WCM_ConnectAsync(void *a, void *b, u32 flags);
u64 OS_GetTick(void);
void DWCi_AC_SetError(s32 a);

s32 DWCi_AC_TryConnect(u8 *c)
{
    s32 s = WCM_GetPhase();
    UnkEnt_0206e9b8 *e = (UnkEnt_0206e9b8 *)(c + 0x470) + c[0xd13];

    if (s == 3) {
        u32 m = DWCi_AC_GetPowerModeOption(c);

        u8 cnt;

        c[0xd15]++;
        cnt = *(volatile u8 *)(c + 0xd15);
        if (cnt > 3) {
            c[0xd15] = 0;
            (c + 0x444)[c[0xd13] * 4] = 1;
            return 9;
        }
        if (cnt != 1) {
            if (c[0xd14] == 1) {
                ((UnkBits_0206e9b8 *)(c + 0xd0b))->mode = 0;
            } else if (c[0xd14] == 2) {
                c[0xd15] = 0;
                (c + 0x444)[c[0xd13] * 4] = 3;
                return 9;
            } else if (c[0xd14] == 3) {
                c[0xd15] = 0;
                (c + 0x444)[c[0xd13] * 4] = 4;
                return 9;
            } else if (cnt == 3) {
                ((UnkBits_0206e9b8 *)(c + 0xd0b))->mode = 0;
            }
        }
        WCM_ConnectAsync(e, c + 0xcb8, DWCi_AC_GetAuthModeOption(c) | m);
    } else if (s == 9) {
        c[0xd15] = 0;
        *(u64 *)(c + 0xcb0) = OS_GetTick();
        return 10;
    } else if (s == 11) {
        DWCi_AC_SetError(0);
        return 0x11;
    } else if (s > 11) {
        DWCi_AC_SetError(4);
        return 0x11;
    }
    return 8;
}
