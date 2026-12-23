#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 val : 7;
    u8 flag : 1;
} UnkBits_0206fd50;

u8 DWCi_AC_CountDirectedAps(u8 *o) {
    u8 cnt = 0;
    s32 i;
    for (i = 0; i < o[0xd12]; i++) {
        if (o[i * 4 + 0x444] == 0 &&
            *(u16 *)(o + i * 0xc0 + 0x4a6) - 1 != ((UnkBits_0206fd50 *)(o + 0x447))[i * 4].val) {
            ((UnkBits_0206fd50 *)(o + 0x447))[i * 4].flag = 0;
            cnt++;
        } else {
            ((UnkBits_0206fd50 *)(o + 0x447))[i * 4].flag = 1;
        }
    }
    return cnt;
}

#pragma thumb reset
