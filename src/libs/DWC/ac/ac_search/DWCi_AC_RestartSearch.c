#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} UnkBits_020703b8;

BOOL DWCi_AC_BuildSearchList(s32 mode);
s8 DWCi_AC_GetFirstChannel(s32 a);

u32 DWCi_AC_RestartSearch(u8 *o) {
    o[0xd15] = 0;
    ((UnkBits_020703b8 *)(o + 0xd0b))->hi++;
    DWCi_AC_BuildSearchList(0);
    o[0xd11] = DWCi_AC_GetFirstChannel(1);
    return 3;
}

#pragma thumb reset
